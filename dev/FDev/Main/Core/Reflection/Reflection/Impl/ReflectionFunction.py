from typing import override

from tranp.app.compatible.cpp.cvar import CP, CSP
from UE5.CoreUObject.UObject.Object import UObject

from compatible.lang.error import Errors
from FDev.Main.Core.Lang.Convertion import safe_weak
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitTypeFunction import AtomTraitTypeFunction
from FDev.Main.Core.Reflection.Reflection.IReflection import IReflection
from FDev.Main.Core.Reflection.Reflection.Reflection import Reflection
from FDev.Main.Core.Reflection.Reflection.ReflectionContext import ReflectionContext


class ReflectionFunction(Reflection):
	"""リフレクション(関数)

	Note:
		```
		### 引数
		* 公開属性として通常通り扱う
		### 戻り値
		* 隠し属性として存在し、固有メソッドを介して扱う
		* 戻り値を単一のものとして扱う限り、通常名前を意識する必要は無い
		### 引数/戻り値のGC保護に関して
		* 関数のリフレクションは使い捨て前提であり、故に内部データのGC保護はしない
		* 引数のGC保護は常に非推奨。戻り値のGC保護に関しては利用側の責務とする
		### 留意事項
		* リフレクションで唯一内部に状態を持つが、特に保護などは行わない
		* リフレクションは基本的にステートレスであるべきなので、このインスタンスを保持してはならない
		```
	"""

	__args: list[CSP[IReflection]]
	__returns: list[CSP[IReflection]]

	def __init__(self) -> None:
		"""インスタンスを生成"""
		super().__init__()
		self.__args = []
		self.__returns = []

	# region 初期化

	@override
	def _init_spec(self) -> None:
		"""インスタンスを初期化(派生クラス用)"""
		factory = Reflection.factory()
		atom_trait = self.atom.trait.down(AtomTraitTypeFunction)
		for key, attr in atom_trait.on.params(self.atom):
			self.__args.append(factory.on.new_attr(CP(self), attr))

		for key, attr in atom_trait.on.returns(self.atom):
			self.__returns.append(factory.on.new_result(CP(self), attr))

	# endregion
	# region 属性参照

	@property
	@override
	def length(self) -> int:
		"""Returns: 配下要素の数"""
		return len(self.__args)

	@override
	def has_key(self, name: str) -> bool:
		"""指定のシンボル名が存在するか判定

		Args:
			name: シンボル名
		Returns:
			True = 存在
		"""
		return self.atom.has_key(Atom.Contexts.Params, name)

	@override
	def key_at(self, index: int) -> str:
		"""配下要素のシンボル名を取得

		Args:
			index: インデックス
		Returns:
			シンボル名
		"""
		return self.atom.key_at(Atom.Contexts.Params, index)

	@override
	def under_of(self, name: str) -> CSP[IReflection]:
		"""配下要素のリフレクションを生成

		Args:
			name: 名前
		Returns:
			リフレクション
		"""
		for index in range(self.length):
			if name == self.atom.key_at(Atom.Contexts.Params, index):
				return self.__args[index]

		raise Errors.Never(ReflectionFunction.under_of, self, name)

	@override
	def under_at(self, index: int) -> CSP[IReflection]:
		"""指定位置の配下要素のリフレクションを生成

		Args:
			index: インデックス
		Returns:
			リフレクション
		"""
		return self.__args[index]

	@override
	def unders(self) -> list[CSP[IReflection]]:
		"""全ての配下要素のリフレクションを生成

		Returns:
			リフレクションリスト
		"""
		return self.__args

	# endregion
	# region 属性参照/戻り値

	@property
	def has_returns(self) -> bool:
		"""Returns: True = 戻り値が存在"""
		return self.length_of_returns > 0

	@property
	def length_of_returns(self) -> int:
		"""Returns: 戻り値の数"""
		return len(self.__returns)

	def return_at(self, index: int) -> CSP[IReflection]:
		"""Args: index: インデックス Returns: リフレクション(戻り値)"""
		return self.__returns[index]

	def result(self) -> CSP[IReflection]:
		"""Returns: リフレクション(戻り値/プライマリー) Note: C++: 0=`ReturnValue`"""
		return self.__returns[0]

	# endregion
	# region 実体参照

	@property
	def receiver(self) -> CP[UObject]:
		"""Returns: メソッドレシーバー(UObject/UClass)"""
		return safe_weak(self._self_context.on.value.Get(ReflectionContext.Method).receiver)

	# endregion
	# region 実体操作

	def restore_result(self, json: Json) -> None:
		"""戻り値を復元

		Args:
			json: JSON
		Note:
			```
			以降、引数/戻り値の書き換えを防止
			@see FDev.Main.Core.Net.Servant.ServantServer.invoke_in_client
			```
		"""
		self.result().on.from_json(json)
		self._self_context.on.value.Get(ReflectionContext.Method).entity.on.read_only = True

	# endregion
	# region 関数コール

	def invoke(self) -> None:
		"""関数コールプロクシー Note: 以降、引数/戻り値の書き換えを防止"""
		self.atom.invoke(self.receiver, self.entity_at)
		self._self_context.on.value.Get(ReflectionContext.Method).entity.on.read_only = True

	#endregion
