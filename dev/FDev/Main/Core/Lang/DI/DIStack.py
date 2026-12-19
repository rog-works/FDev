from typing import Annotated, override

from tranp.app.compatible.cpp.cvar import CP, CW
from tranp.app.compatible.python.embed import Embed
from tranp.app.lang.annotation import duck_typed
from UE5.CoreUObject.UObject.Object import NewObject, UClass, UObject
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS, UPROPERTY

from compatible.lang.error import Errors
from compatible.lang.ood import OOD
from FDev.Main.Core.Lang.Convertion import safe_addr, safe_obj
from FDev.Main.Core.Lang.DI.DI import DI
from FDev.Main.Core.Lang.DI.Locator import Locator
from FDev.Main.Core.Lang.Json.Json import Json


@Embed.alias('U', prefix=True)
@UCLASS()
class DIStack(Locator):
	"""DIスタック"""

	definitions: Json
	__parent: 'CW[DIStack] | None'
	__di: Annotated[CP[DI] | None, UPROPERTY()]
	depth: int

	def __init__(self) -> None:
		"""インスタンスを生成"""
		super().__init__()
		self.definitions = Json()
		self.__parent = None
		self.__di = None
		self.depth = 0

	@Embed.alias(OOD.ToString.__name__)
	def __repr__(self) -> str:
		"""Returns: シリアライズ表現"""
		return '<DIStack: #{depth} {dsn} @ {addr}>'.format(depth=self.depth, dsn=self.GetPathName(), addr=CP(self))

	@duck_typed(OOD.release)
	def release(self) -> None:
		"""インスタンスを解放"""
		self.di.on.release()

	@classmethod
	def from_definitions(cls, definitions: Json, outer: CP[UObject]) -> 'CP[DIStack]':
		"""インスタンスを生成

		Args:
			definitions: DI定義
			outer: 管理オブジェクト
		Returns:
			インスタンス
		"""
		instance = NewObject(cls, outer)
		instance.on.definitions = definitions
		instance.on.__parent = None
		instance.on.__di = DI.from_symbols(instance.on.symbols_at(0), outer)
		instance.on.__di.on.bind_resolver(instance)
		instance.on.__di.on.bind(Locator.StaticClass(), instance)
		instance.on.depth = 0
		return instance

	def stack(self, new_depth: int, outer: CP[UObject]) -> 'CP[DIStack]':
		"""スタックを追加

		Args:
			new_depth: スタック深度
			outer: 管理オブジェクト
		Returns:
			インスタンス
		Raises:
			NotAllowed: 不正なスタック深度を指定
		"""
		if self.depth + 1 != new_depth:
			raise Errors.NotAllowed(DIStack.stack, self, new_depth)

		instance = NewObject(DIStack, outer)
		instance.on.definitions = self.definitions
		instance.on.__parent = CW(CP(self))
		instance.on.__di = DI.from_symbols(self.symbols_at(new_depth), outer)
		instance.on.__di.on.bind_resolver(instance)
		instance.on.__di.on.bind(Locator.StaticClass(), instance)
		instance.on.depth = new_depth
		return instance

	@property
	def is_root(self) -> bool:
		"""Returns: True = ルート要素"""
		return self.__parent is None

	@property
	def parent(self) -> 'CP[DIStack]':
		"""Returns: 親"""
		return safe_obj(self.__parent)

	@property
	def di(self) -> CP[DI]:
		"""Returns: DI"""
		return safe_addr(self.__di)

	def symbols_at(self, depth: int) -> DI.SymbolMap:
		"""深度に応じたシンボルマップを生成

		Args:
			depth: スタック深度
		Returns:
			シンボルマップ
		"""
		stack_index = min(depth, self.definitions['stack'].length - 1)
		stack_defs = self.definitions['stack'].at(stack_index)
		symbol_indexs = [stack_def.as_int for stack_def in stack_defs.entries]
		entries = [self.definitions['symbols'].at(index) for index in symbol_indexs]
		return [(entry.at(0).as_string, entry.at(1).as_string) for entry in entries]

	@override
	def find_symbol(self, symbol_name: str) -> CP[UClass] | None:
		"""シンボルを検索

		Args:
			symbol_name: クラス名
		Returns:
			シンボル | None
		"""
		symbol = self.di.on.find_symbol(symbol_name)
		if symbol:
			return symbol

		symbol = self.parent.on.find_symbol(symbol_name) if not self.is_root else None
		if symbol:
			return symbol

		return None

	@override
	def can_resolve(self, symbol: CP[UClass]) -> bool:
		"""シンボル解決の可否を判定

		Args:
			symbol: クラスの型情報
		Returns:
			True = 出来る
		"""
		if self.di.on.can_resolve(symbol):
			return True
		elif not self.is_root:
			return self.parent.on.can_resolve(symbol)
		else:
			return False

	@override
	def resolve(self, symbol: CP[UClass]) -> CP[UObject]:
		"""シンボルに紐づくインスタンスを解決

		Args:
			symbol: クラスの型情報
		Returns:
			解決したインスタンス
		Raises:
			OutOfBounds: 未登録のシンボルを指定
		"""
		if self.di.on.can_resolve(symbol):
			return self.di.on.resolve(symbol)
		elif not self.is_root:
			return self.parent.on.resolve(symbol)
		else:
			raise Errors.OutOfBounds(DIStack.resolve, symbol.on.GetName())

	@override
	def invoke(self, instance: CP[UObject], method_name: str) -> None:
		"""メソッドを代替呼び出し

		Args:
			instance: インスタンス
			method_name: メソッド名
		Raises:
			InvalidArguments: インスタンス以外を指定
		"""
		self.di.on.invoke(instance, method_name)

	@override
	def factory(self, uclass: CP[UClass]) -> CP[UObject]:
		"""インスタンスを代替生成

		Args:
			uclass: クラスの型情報
		Returns:
			インスタンス
		Note:
			このメソッドで生成したインスタンスは都度生成される
		"""
		return self.di.on.factory(uclass)

	@duck_typed(DI.bind)
	def bind_proxy(self, symbol: CP[UClass], injector: CP[UObject]) -> None:
		"""シンボルを登録

		Args:
			symbol: シンボル
			injector: クラス/関数の型情報/インスタンス
		Raises:
			Conflict: 登録済みのシンボルを指定
			InvalidArguments: クラス/関数/インスタンス以外を指定
		"""
		self.di.on.bind(symbol, injector)
