from typing import Annotated, override

from tranp.app.compatible.cpp.cvar import CP, CSP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.Object import GetTransientPackage, NewObject, UClass, UObject

from compatible.lang.error import Errors
from FDev.Main.Const.TypeConst import Classifications
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Lang.Json.JsonEntry import JsonEntry
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.Atoms import Atoms
from FDev.Main.Core.Reflection.ClassDSN import ClassDSN
from FDev.Main.Core.Reflection.Entity.CppClassDTO import CppClassDTO
from FDev.Main.Core.Reflection.Entity.EntityScalar import EntityScalar
from FDev.Main.Core.Reflection.Entity.ICppClass import ICppClass
from FDev.Main.Core.Reflection.Reflection.Factory.IReflectionFactory import IReflectionFactory
from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionArray import ReflectionArray
from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionFunction import ReflectionFunction
from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionMap import ReflectionMap
from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionObject import ReflectionObject
from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionScalar import ReflectionScalar
from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionStruct import ReflectionStruct
from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionTypeVar import ReflectionTypeVar
from FDev.Main.Core.Reflection.Reflection.IReflection import IReflection
from FDev.Main.Core.Reflection.Reflection.Reflection import Reflection


class ReflectionFactory(IReflectionFactory):
	"""リフレクションファクトリー"""

	@override
	def from_object(self, obj: CP[UObject]) -> CSP[IReflection]:
		"""オブジェクトからリフレクションを生成

		Args:
			obj: オブジェクト
		Returns:
			リフレクション
		"""
		atom: Annotated[Atom, Embed.immutable] = Atoms.from_type(obj.on.GetClass())
		reflection = self.__new(atom.classification)
		reflection.on.init_root(atom, obj)
		return reflection

	@override
	def from_uclass(self, uclass: CP[UClass]) -> CSP[IReflection]:
		"""クラスの型情報からリフレクションを生成

		Args:
			uclass: クラスの型情報
		Returns:
			リフレクション
		"""
		atom: Annotated[Atom, Embed.immutable] = Atoms.from_type_var(uclass)
		reflection = self.__new(atom.classification)
		reflection.on.init_root(atom, uclass)
		return reflection

	@override
	def from_json(self, json: Json) -> CSP[IReflection]:
		"""JSONからリフレクションを生成

		Args:
			json: JSON
		Returns:
			リフレクション
		Raises:
			IncompatibleConvertion: スカラー型を指定
		"""
		if json.is_scalar:
			raise Errors.IncompatibleConvertion(json)

		atom: Annotated[Atom, Embed.immutable] = Atoms.from_json(json)
		reflection = self.__new(atom.classification)
		reflection.on.init_json_root(atom, json)
		return reflection

	@override
	def from_json_entity(self, entity: CSP[JsonEntry]) -> CSP[IReflection]:
		"""JSONからリフレクションを生成

		Args:
			entity: JSONエントリー
		Returns:
			リフレクション
		Raises:
			IncompatibleConvertion: スカラー型を指定
		"""
		json = Json(entity.addr)
		if json.is_scalar:
			raise Errors.IncompatibleConvertion(json)

		atom: Annotated[Atom, Embed.immutable] = Atoms.from_json(json)
		reflection = self.__new(atom.classification)
		reflection.on.init_json_entity(atom, entity)
		return reflection

	@override
	def from_scalar(self, entity: Annotated[EntityScalar, Embed.immutable]) -> CSP[IReflection]:
		"""スカラー(実体)からリフレクションを生成

		Args:
			entity: スカラー(実体) @immutable
		Returns:
			リフレクション
		"""
		atom: Annotated[Atom, Embed.immutable] = Atoms.from_scalar(entity.scalar)
		reflection = self.__new(atom.classification)
		reflection.on.init_scalar(atom, entity)
		return reflection

	@override
	def from_cpp_class(self, entity: CSP[ICppClass]) -> CSP[IReflection]:
		"""C++クラスからリフレクションを生成

		Args:
			entity: C++クラス
		Returns:
			リフレクション
		"""
		atom: Annotated[Atom, Embed.immutable] = Atoms.from_type(CppClassDTO.StaticStruct())
		reflection = self.__new(atom.classification)
		reflection.on.init_dto(atom, entity)
		return reflection

	@override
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
		if not json.has_key('__class__'):
			raise Errors.InvalidArguments(ReflectionFactory.restore, json)

		outer_: CP[UObject] = outer if outer else GetTransientPackage()
		uclass = ClassDSN.from_dsn(json['__class__'].as_string).resolve_class()
		obj = NewObject(UObject, outer_, uclass)
		obj_ref = self.from_object(obj)
		obj_ref.on.from_json(json)
		return obj

	@override
	def new_attr(self, parent: CP[IReflection], atom: Annotated[Atom, Embed.immutable]) -> CSP[IReflection]:
		"""リフレクションを生成(クラス/構造体の属性)

		Args:
			parent: 親のインスタンス
			atom: 型情報(配下要素) @immutable
		Returns:
			リフレクション
		"""
		reflection = self.__new(atom.classification)
		reflection.on.init_attr(atom, parent.down(Reflection))
		return reflection

	@override
	def new_json_attr(self, parent: CP[IReflection], atom: Annotated[Atom, Embed.immutable], json: Json) -> CSP[IReflection]:
		"""リフレクションを生成(JSONの属性)

		Args:
			parent: 親のインスタンス
			atom: 型情報(配下要素) @immutable
			json: JSON
		Returns:
			リフレクション
		"""
		reflection = self.__new(atom.classification)
		reflection.on.init_json_attr(atom, parent.down(Reflection), json)
		return reflection

	@override
	def new_element(self, parent: CP[IReflection], atom: Annotated[Atom, Embed.immutable], index: int) -> CSP[IReflection]:
		"""リフレクションを生成(リスト/連想配列の値)

		Args:
			parent: 親のインスタンス
			atom: 型情報(値の配下要素) @immutable
			index: インデックス
		Returns:
			リフレクション
		"""
		reflection = self.__new(atom.classification)
		reflection.on.init_element(atom, parent.down(Reflection), index)
		return reflection

	@override
	def new_key(self, parent: CP[IReflection], atom: Annotated[Atom, Embed.immutable], index: int) -> CSP[IReflection]:
		"""リフレクションを生成(連想配列のキー)

		Args:
			parent: 親のインスタンス
			atom: 型情報(キーの配下要素) @immutable
			index: インデックス
		Returns:
			リフレクション
		"""
		reflection = self.__new(atom.classification)
		reflection.on.init_key(atom, parent.down(Reflection), index)
		return reflection

	@override
	def new_method(self, parent: CP[IReflection], atom: Annotated[Atom, Embed.immutable]) -> CSP[IReflection]:
		"""リフレクションを生成(メソッド)

		Args:
			parent: 親のインスタンス
			atom: 型情報(関数) @immutable
		Returns:
			リフレクション
		"""
		reflection = self.__new(atom.classification)
		reflection.on.init_method(atom, parent.down(Reflection))
		return reflection

	@override
	def new_static_method(self, atom: Annotated[Atom, Embed.immutable]) -> CSP[IReflection]:
		"""リフレクションを生成(スタティックメソッド)

		Args:
			atom: 型情報(関数) @immutable
		Returns:
			リフレクション
		"""
		reflection = self.__new(atom.classification)
		reflection.on.init_static_method(atom)
		return reflection

	@override
	def new_result(self, parent: CP[IReflection], atom: Annotated[Atom, Embed.immutable]) -> CSP[IReflection]:
		"""リフレクションを生成(関数の戻り値)

		Args:
			parent: 親のインスタンス(関数)
			atom: 型情報(配下要素) @immutable
		Returns:
			リフレクション
		"""
		reflection = self.__new(atom.classification)
		reflection.on.init_result(atom, parent.down(Reflection))
		return reflection

	def __new(self, classification: Classifications) -> CSP[Reflection]:
		"""リフレクションを生成

		Args:
			classification: 型の種別
			outer: 管理オブジェクト
		Returns:
			リフレクション
		"""
		if classification == Classifications.Scalar:
			return CSP.new(ReflectionScalar())
		elif classification == Classifications.Array:
			return CSP.new(ReflectionArray())
		elif classification == Classifications.Map:
			return CSP.new(ReflectionMap())
		elif classification == Classifications.Struct:
			return CSP.new(ReflectionStruct())
		elif classification == Classifications.Object:
			return CSP.new(ReflectionObject())
		elif classification == Classifications.Function:
			return CSP.new(ReflectionFunction())
		elif classification == Classifications.TypeVar:
			return CSP.new(ReflectionTypeVar())

		raise Errors.Never(ReflectionFactory.__new, classification)
