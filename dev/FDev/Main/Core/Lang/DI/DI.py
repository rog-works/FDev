from typing import Annotated, TypeAlias, override

from tranp.app.compatible.cpp.cvar import CP, CSP, CW
from tranp.app.compatible.python.embed import Embed
from tranp.app.lang.annotation import duck_typed
from UE5.CoreUObject.Templates.Casts import Cast
from UE5.CoreUObject.UObject.Object import NewObject, UClass, UFunction, UObject, UStruct
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS, UFUNCTION, UPROPERTY

from compatible.lang.error import Errors
from compatible.lang.ood import OOD
from FDev.Main.Core.Lang.DI.Locator import InjectionProtocol, Locator
from FDev.Main.Core.Logs import Logs
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.Atoms import Atoms
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitTypeFunction import AtomTraitTypeFunction
from FDev.Main.Core.Reflection.ClassDSN import ClassDSN
from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionFunction import ReflectionFunction
from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionObject import ReflectionObject
from FDev.Main.Core.Reflection.Reflection.Reflections import Reflections


@Embed.alias('U', prefix=True)
@UCLASS()
class DI(Locator):
	"""DIコンテナー"""

	SymbolMap: TypeAlias = list[tuple[str, str]]

	__injectors: Annotated[dict[CP[UClass], CP[UObject]], UPROPERTY()]
	__instances: Annotated[dict[CP[UClass], CP[UObject]], UPROPERTY()]
	__resolver: CW[Locator]

	def __init__(self) -> None:
		"""インスタンスを生成"""
		super().__init__()
		self.__injectors = {}
		self.__instances = {}
		self.__resolver = CW(CP(self))

	@duck_typed(OOD.release)
	def release(self) -> None:
		"""インスタンスを解放"""
		Logs.lifecycle(DI.release)
		for instance in self.__instances.values():
			self.__try_unload(instance)

	@classmethod
	def from_symbols(cls, symbols: Annotated[SymbolMap, Embed.immutable], outer: CP[UObject]) -> 'CP[DI]':
		"""DIを生成

		Args:
			symbols: シンボルマップ @immutable
			outer: 管理オブジェクト
		Returns:
			DI
		Note:
			@see FDev.Main.Core.Reflection.ClassDSN.ClassDSN
		Examples:
			```python
			[
				('module.path.to.A#A', 'module.path.to.B#B'),
				('module.path.to.C#C', 'module.path.to.D#D.factory'),
			]
			```
		"""
		instance = NewObject(DI, outer)
		for symbol_dsn, injector_dsn in symbols:
			symbol = ClassDSN.from_dsn(symbol_dsn).resolve_type()
			injector = ClassDSN.from_dsn(injector_dsn).resolve_type()
			instance.on.bind(symbol.as_a(UClass), injector)

		return instance

	# region シンボル解決

	@override
	def find_symbol(self, symbol_name: str) -> CP[UClass] | None:
		"""シンボルを検索

		Args:
			symbol_name: クラス名
		Returns:
			シンボル | None
		"""
		for symbol in self.__injectors.keys():
			if symbol.on.GetName() == symbol_name:
				return symbol

		return None

	@override
	def can_resolve(self, symbol: CP[UClass]) -> bool:
		"""シンボル解決の可否を判定

		Args:
			symbol: シンボル
		Returns:
			True = 出来る
		"""
		return symbol in self.__injectors

	@override
	def resolve(self, symbol: CP[UClass]) -> CP[UObject]:
		"""シンボルに紐づくインスタンスを解決

		Args:
			symbol: シンボル
		Returns:
			解決したインスタンス
		Raises:
			OutOfBounds: 未登録のシンボルを指定
			IllegalSchema: 解決したインスタンスとシンボルの型が不一致
		"""
		if not self.can_resolve(symbol):
			raise Errors.OutOfBounds(DI.resolve, symbol.on.GetName())

		if symbol not in self.__instances:
			instance = self.__resolve_internal(self.__injectors[symbol])
			if not instance.on.IsA(symbol):
				raise Errors.IllegalSchema(DI.resolve, symbol.on.GetName(), instance.on.GetPathName())

			self.__instances[symbol] = instance

			Logs.locator(DI.resolve, 'symbol: {symbol}, instance: {instance} @ {addr}'.format(symbol=symbol.on.GetName(), instance=instance.on.GetPathName(), addr=instance))

		return self.__instances[symbol]

	# endregion
	# region インスタンス生成

	def __resolve_internal(self, injector: CP[UObject]) -> CP[UObject]:
		"""インスタンスを解決

		Args:
			injector: クラス/関数の型情報/インスタンス
		Returns:
			インスタンス
		"""
		if Cast(UFunction, injector):
			return self.__resolve_via_ufunc(injector.down(UFunction))
		elif Cast(UClass, injector):
			return self.__resolve_via_uclass(injector.down(UClass))
		else:
			return injector

	def __resolve_via_ufunc(self, ufunc: CP[UFunction]) -> CP[UObject]:
		"""インスタンスを解決

		Args:
			ufunc: 関数の型情報
		Returns:
			インスタンス
		"""
		calls = Reflections.for_static_method(Atoms.from_type(ufunc))
		self.__ready_inject_args(calls.on.atom)
		self.__proxy_invoke(calls)
		return calls.on.result().down(ReflectionObject).on.instance

	def __resolve_via_uclass(self, uclass: CP[UClass]) -> CP[UObject]:
		"""インスタンスを解決

		Args:
			uclass: クラスの型情報
		Returns:
			インスタンス
		"""
		atom: Annotated[Atom, Embed.immutable] = Atoms.from_type(uclass)
		if not atom.has_method(InjectionProtocol.injection.__name__):
			return NewObject(UObject, CP(self), uclass)

		self.__ready_inject_args(atom.method_of(InjectionProtocol.injection.__name__))
		instance = NewObject(UObject, CP(self), uclass)
		invoker = Reflections.for_method(instance, InjectionProtocol.injection.__name__)
		self.__proxy_invoke(invoker)
		return instance

	# endregion
	# region 引数解決・関数コール

	def __ready_inject_args(self, calls_atom: Annotated[Atom, Embed.immutable]) -> None:
		"""注入メソッドの引数を事前に解決

		Args:
			calls_atom: 型情報(関数) @immutable
		"""
		for arg_uclass in calls_atom.trait.down(AtomTraitTypeFunction).on.injectable_params(calls_atom):
			self.__resolver.on.resolve(arg_uclass)

	def __proxy_invoke(self, calls: CSP[ReflectionFunction]) -> None:
		"""注入メソッドの代替呼び出し

		Args:
			calls: リフレクション(関数)
		"""
		for index, arg_uclass in enumerate(calls.on.atom.trait.down(AtomTraitTypeFunction).on.injectable_params(calls.on.atom)):
			arg = calls.on.under_at(index)
			value = self.__resolver.on.resolve(arg_uclass)
			arg.on.assign_object(value)

		calls.on.invoke()

	@override
	def invoke(self, instance: CP[UObject], method_name: str) -> None:
		"""メソッドを代替呼び出し

		Args:
			instance: インスタンス
			method_name: メソッド名
		Raises:
			InvalidArguments: インスタンス以外を指定
		"""
		if Cast(UStruct, instance):
			raise Errors.InvalidArguments(DI.invoke, instance.on.GetPathName(), method_name)

		self.__ready_inject_args(Atoms.from_type(instance.on.GetClass()).method_of(method_name))
		invoker = Reflections.for_method(instance, method_name)
		self.__proxy_invoke(invoker)

	@override
	def factory(self, uclass: CP[UClass]) -> CP[UObject]:
		"""インスタンスを代替生成

		Args:
			uclass: クラスの型情報
		Returns:
			インスタンス
		"""
		return self.__resolve_via_uclass(uclass)

	# endregion
	# region シンボル登録・解除

	@UFUNCTION()
	def bind(self, symbol: CP[UClass], injector: CP[UObject]) -> None:
		"""シンボルを登録

		Args:
			symbol: シンボル
			injector: クラス/関数の型情報/インスタンス
		Raises:
			Conflict: 登録済みのシンボルを指定
			InvalidArguments: クラス/関数/インスタンス以外を指定
		"""
		if self.can_resolve(symbol):
			raise Errors.Conflict(DI.bind, symbol.on.GetName())
		elif not (Cast(UClass, injector) or Cast(UFunction, injector) or not Cast(UStruct, injector)):
			raise Errors.InvalidArguments(DI.bind, symbol.on.GetName(), injector.on.GetPathName())

		self.__injectors[symbol] = injector

		Logs.locator(DI.bind, 'symbol: {symbol}, injector: {injector}'.format(symbol=symbol.on.GetName(), injector=injector.on.GetPathName()))

	@UFUNCTION()
	def unbind(self, symbol: CP[UClass]) -> None:
		"""シンボルを解除

		Args:
			symbol: シンボル
		"""
		if symbol in self.__instances:
			self.__try_unload(self.__instances[symbol])
			del self.__instances[symbol]

		if symbol in self.__injectors:
			del self.__injectors[symbol]

		Logs.locator(DI.unbind, 'symbol: {symbol}'.format(symbol=symbol.on.GetName()))

	@UFUNCTION()
	def rebind(self, symbol: CP[UClass], injector: CP[UObject]) -> None:
		"""シンボルを再登録

		Args:
			symbol: シンボル
			injector: クラス/関数の型情報/インスタンス
		"""
		self.unbind(symbol)
		self.bind(symbol, injector)

	@UFUNCTION()
	def clear(self) -> None:
		"""登録情報を全て削除"""
		symbols = list(self.__injectors.keys())
		for i in range(len(symbols)):
			index = len(symbols) - i - 1
			self.unbind(symbols[index])

	def __try_unload(self, instance: CP[UObject]) -> None:
		"""インスタンスのアンロードを試行

		Args:
			instance: インスタンス
		"""
		if Atoms.from_type(instance.on.GetClass()).has_method(InjectionProtocol.unload.__name__):
			unload = Reflections.for_method(instance, InjectionProtocol.unload.__name__)
			unload.on.invoke()

	# endregion
	# region DIスタック

	def bind_resolver(self, resolver: CP[Locator]) -> None:
		"""解決用ロケーターを紐付け

		Args:
			resolver: 解決用ロケーター
		"""
		self.__resolver = CW(resolver)

	# endregion
