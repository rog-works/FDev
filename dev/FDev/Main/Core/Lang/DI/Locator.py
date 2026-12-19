from typing import Protocol

from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.Object import UClass, UObject
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS, UFUNCTION, Abstract, BlueprintType

from compatible.lang.error import Errors


@Embed.python
class InjectionProtocol(Protocol):
	def injection(self, *args: CP[UObject]) -> None:
		"""依存を注入 @UFUNCTION

		Args:
			*args: 注入するインスタンス
		Note:
			```
			* 引数にはDIコンテナーにバインドしたシンボルを任意で組み合わせることが出来る
			* このメソッドを実装することでインスタンスに依存を注入することが出来る
			```
		Examples:
			```python
			class Injectable(UObject):
				depends1: CP[Module1] | None
				depends2: CP[Module2] | None

				UFUNCTION()
				def injection(self, depends1: CP[Module1], depends2: CP[Module2]) -> None:
					self.depends1 = depends1
					self.depends2 = depends2
			```
		"""
		...

	def unload(self) -> None:
		"""コンテナーアンロード時の処理 @UFUNCTION

		Note:
			```
			### 注意点
			* 2重解放を回避するためreleaseと実装を明確に分けること
			* DIによって直接生成されたインスタンスのみ実装すること
			```
		"""
		...


@Embed.alias('U', prefix=True)
@UCLASS(Abstract, BlueprintType)
class Locator(UObject):
	"""サービスロケーター"""

	@Embed.allow_override
	@UFUNCTION()
	def find_symbol(self, symbol_name: str) -> CP[UClass] | None:
		"""シンボルを検索

		Args:
			symbol_name: クラス名
		Returns:
			シンボル | None
		"""
		raise Errors.MustBeImplemented

	@Embed.allow_override
	@UFUNCTION()
	def can_resolve(self, symbol: CP[UClass]) -> bool:
		"""シンボル解決の可否を判定

		Args:
			symbol: クラスの型情報
		Returns:
			True = 出来る
		"""
		raise Errors.MustBeImplemented

	@Embed.allow_override
	@UFUNCTION()
	def resolve(self, symbol: CP[UClass]) -> CP[UObject]:
		"""シンボルに紐づくインスタンスを解決

		Args:
			symbol: クラスの型情報
		Returns:
			解決したインスタンス
		Raises:
			OutOfBounds: 未登録のシンボルを指定
		"""
		raise Errors.MustBeImplemented

	def resolve_of[T_Obj: UObject](self, symbol_type: type[T_Obj]) -> CP[T_Obj]:
		"""シンボルに紐づくインスタンスを解決

		Args:
			symbol_type: クラスの型
		Returns:
			解決したインスタンス
		Raises:
			OutOfBounds: 未登録のシンボルを指定
		"""
		return self.resolve(symbol_type.StaticClass()).down(symbol_type)

	@UFUNCTION()
	def inject(self, instance: CP[UObject]) -> None:
		"""注入メソッドを代替呼び出し

		Args:
			instance: インスタンス
		Raises:
			InvalidArguments: インスタンス以外を指定
		"""
		self.invoke(instance, InjectionProtocol.injection.__name__)

	@Embed.allow_override
	@UFUNCTION()
	def invoke(self, instance: CP[UObject], method_name: str) -> None:
		"""メソッドを代替呼び出し

		Args:
			instance: インスタンス
			method_name: メソッド名
		Raises:
			InvalidArguments: インスタンス以外を指定
		"""
		raise Errors.MustBeImplemented

	@Embed.allow_override
	@UFUNCTION()
	def factory(self, uclass: CP[UClass]) -> CP[UObject]:
		"""インスタンスを代替生成

		Args:
			uclass: クラスの型情報
		Returns:
			インスタンス
		Note:
			このメソッドで生成したインスタンスは都度生成される
		"""
		raise Errors.MustBeImplemented

	def factory_of[T_Obj: UObject](self, returned_type: type[T_Obj]) -> CP[T_Obj]:
		"""インスタンスを代替生成

		Args:
			returned_type: クラスの型
		Returns:
			インスタンス
		"""
		return self.factory(returned_type.StaticClass()).down(returned_type)
