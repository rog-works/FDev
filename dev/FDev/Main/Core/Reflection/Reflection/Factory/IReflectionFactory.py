from abc import ABCMeta, abstractmethod
from typing import Annotated

from tranp.app.compatible.cpp.cvar import CP, CSP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.Object import UClass, UObject
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS, Abstract

from compatible.lang.error import Errors
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Lang.Json.JsonEntry import JsonEntry
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Entity.EntityScalar import EntityScalar
from FDev.Main.Core.Reflection.Entity.ICppClass import ICppClass
from FDev.Main.Core.Reflection.Reflection.IReflection import IReflection
from FDev.Main.Core.Reflection.Reflection.Operation.IReflectionOperation import IReflectionOperation


class IReflectionFactory(metaclass=ABCMeta):
	"""リフレクションファクトリー"""

	@abstractmethod
	def from_object(self, obj: CP[UObject]) -> CSP[IReflection]:
		"""オブジェクトからリフレクションを生成

		Args:
			obj: オブジェクト
		Returns:
			リフレクション
		"""
		...

	@abstractmethod
	def from_uclass(self, uclass: CP[UClass]) -> CSP[IReflection]:
		"""クラスの型情報からリフレクションを生成

		Args:
			uclass: クラスの型情報
		Returns:
			リフレクション
		"""
		...

	@abstractmethod
	def from_json(self, json: Json) -> CSP[IReflection]:
		"""JSONからリフレクションを生成

		Args:
			json: JSON
		Returns:
			リフレクション
		Raises:
			IncompatibleConvertion: スカラー型を指定
		"""
		...

	@abstractmethod
	def from_json_entity(self, entity: CSP[JsonEntry]) -> CSP[IReflection]:
		"""JSONからリフレクションを生成

		Args:
			entity: JSONエントリー
		Returns:
			リフレクション
		Raises:
			IncompatibleConvertion: スカラー型を指定
		"""
		...

	@abstractmethod
	def from_scalar(self, entity: Annotated[EntityScalar, Embed.immutable]) -> CSP[IReflection]:
		"""スカラー(実体)からリフレクションを生成

		Args:
			entity: スカラー(実体) @immutable
		Returns:
			リフレクション
		"""
		...

	@abstractmethod
	def from_cpp_class(self, entity: CSP[ICppClass]) -> CSP[IReflection]:
		"""C++クラスからリフレクションを生成

		Args:
			entity: C++クラス
		Returns:
			リフレクション
		"""
		...

	@abstractmethod
	def restore(self, json: Json, outer: CP[UObject] | None = None) -> CP[UObject]:
		"""JSONからインスタンスを復元

		Args:
			json: JSON
			outer: 管理オブジェクト (default = None)
		Returns:
			オブジェクト
		Raises:
			InvalidArguments: 不正なJSONを指定
		Note:
			復元用のキーに保存されたクラスDSNからインスタンスを復元 @see FDev.Main.Core.Reflection.Reflection.Impl.ReflectionObject.to_json
		"""
		...

	@abstractmethod
	def new_attr(self, parent: CP[IReflection], atom: Annotated[Atom, Embed.immutable]) -> CSP[IReflection]:
		"""リフレクションを生成(クラス/構造体の属性)

		Args:
			parent: 親のインスタンス
			atom: 型情報(配下要素) @immutable
		Returns:
			リフレクション
		"""
		...

	@abstractmethod
	def new_json_attr(self, parent: CP[IReflection], atom: Annotated[Atom, Embed.immutable], json: Json) -> CSP[IReflection]:
		"""リフレクションを生成(JSONの属性)

		Args:
			parent: 親のインスタンス
			atom: 型情報(配下要素) @immutable
			json: JSON
		Returns:
			リフレクション
		"""
		...

	@abstractmethod
	def new_element(self, parent: CP[IReflection], atom: Annotated[Atom, Embed.immutable], index: int) -> CSP[IReflection]:
		"""リフレクションを生成(リスト/連想配列の値)

		Args:
			parent: 親のインスタンス
			atom: 型情報(値の配下要素) @immutable
			index: インデックス
		Returns:
			リフレクション
		"""
		...

	@abstractmethod
	def new_key(self, parent: CP[IReflection], atom: Annotated[Atom, Embed.immutable], index: int) -> CSP[IReflection]:
		"""リフレクションを生成(連想配列のキー)

		Args:
			parent: 親のインスタンス
			atom: 型情報(キーの配下要素) @immutable
			index: インデックス
		Returns:
			リフレクション
		"""
		...

	@abstractmethod
	def new_method(self, parent: CP[IReflection], atom: Annotated[Atom, Embed.immutable]) -> CSP[IReflection]:
		"""リフレクションを生成(メソッド)

		Args:
			parent: 親のインスタンス
			atom: 型情報(関数) @immutable
		Returns:
			リフレクション
		"""
		...

	@abstractmethod
	def new_static_method(self, atom: Annotated[Atom, Embed.immutable]) -> CSP[IReflection]:
		"""リフレクションを生成(スタティックメソッド)

		Args:
			atom: 型情報(関数) @immutable
		Returns:
			リフレクション
		"""
		...

	@abstractmethod
	def new_result(self, parent: CP[IReflection], atom: Annotated[Atom, Embed.immutable]) -> CSP[IReflection]:
		"""リフレクションを生成(関数の戻り値)

		Args:
			parent: 親のインスタンス(関数)
			atom: 型情報(配下要素) @immutable
		Returns:
			リフレクション
		"""
		...


@Embed.alias('U', prefix=True)
@UCLASS(Abstract)
class IReflectionModuleFactory(UObject):
	"""リフレクションモジュールファクトリー(インターフェイス)"""

	@Embed.allow_override
	def factory(self) -> CSP[IReflectionFactory]:
		"""Returns: リフレクションファクトリー"""
		raise Errors.MustBeImplemented

	@Embed.allow_override
	def operation(self) -> CSP[IReflectionOperation[IReflection]]:
		"""Returns: 演算モジュール(リフレクション)"""
		raise Errors.MustBeImplemented
