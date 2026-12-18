from typing import Annotated, override

from tranp.app.compatible.cpp.convertion import immutable_const_cast
from tranp.app.compatible.cpp.cvar import CP, CSP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.Object import NewObject, UObject

from compatible.lang.error import Errors
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Lang.Json.JsonEntry import JsonEntry
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.Atoms import Atoms
from FDev.Main.Core.Reflection.ClassDSN import ClassDSN
from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionFunction import ReflectionFunction
from FDev.Main.Core.Reflection.Reflection.IReflection import IReflection, SerializationProtocol
from FDev.Main.Core.Reflection.Reflection.Reflection import Reflection


class ReflectionObject(Reflection):
	"""リフレクション(オブジェクト)"""

	__concrete_atom: CP[Atom] | None

	def __init__(self) -> None:
		"""インスタンスを初期化"""
		super().__init__()
		self.__concrete_atom = None

	# region 型情報

	@property
	@override
	def _concrete_atom(self) -> Annotated[Atom, Embed.immutable]:
		"""Returns: 型情報 @immutable"""
		if self.__concrete_atom:
			return self.__concrete_atom.raw
		elif self.is_root:
			self.__concrete_atom = CP(immutable_const_cast(Atom, self.atom))
			return self.__concrete_atom.raw

		self.__concrete_atom = CP(immutable_const_cast(Atom, self.atom))
		candidate_atom: Annotated[Atom, Embed.immutable] = Atoms.from_type(self.instance.on.GetClass())
		if not self.atom.is_same(candidate_atom):
			self.__concrete_atom = CP(immutable_const_cast(Atom, candidate_atom))

		return self.__concrete_atom.raw

	# endregion
	# region 属性参照

	@property
	@override
	def length(self) -> int:
		"""Returns: 配下要素の数"""
		return self._concrete_atom.length(Atom.Contexts.Unders)

	@override
	def has_key(self, name: str) -> bool:
		"""指定のシンボル名が存在するか判定

		Args:
			name: シンボル名
		Returns:
			True = 存在
		"""
		return self._concrete_atom.has_key(Atom.Contexts.Unders, name)

	@override
	def key_at(self, index: int) -> str:
		"""配下要素のシンボル名を取得

		Args:
			index: インデックス
		Returns:
			シンボル名
		"""
		return self._concrete_atom.key_at(Atom.Contexts.Unders, index)

	@override
	def under_of(self, name: str) -> CSP[IReflection]:
		"""配下要素のリフレクションを生成

		Args:
			name: シンボル名
		Returns:
			リフレクション
		"""
		return Reflection.factory().on.new_attr(CP(self), self._concrete_atom.under_of(Atom.Contexts.Unders, name))

	@override
	def under_at(self, index: int) -> CSP[IReflection]:
		"""指定位置の配下要素のリフレクションを生成

		Args:
			index: インデックス
		Returns:
			リフレクション
		"""
		return Reflection.factory().on.new_attr(CP(self), self._concrete_atom.under_at(Atom.Contexts.Unders, index))

	@override
	def unders(self) -> list[CSP[IReflection]]:
		"""全ての配下要素のリフレクションを生成

		Args:
			name: シンボル名
		Returns:
			リフレクションリスト
		"""
		return [self.under_at(i) for i in range(self._concrete_atom.length(Atom.Contexts.Unders))]

	def has_method(self, name: str) -> bool:
		"""メソッドが存在するか判定

		Args:
			name: メソッド名
		Returns:
			True = 存在
		"""
		return self._concrete_atom.has_method(name)

	# endregion
	# region 実体参照

	@property
	def instance(self) -> CP[UObject]:
		"""Returns: インスタンス"""
		return self.entity_at.down(UObject)

	# endregion
	# region シリアライズ

	@override
	def to_json(self) -> CSP[JsonEntry]:
		"""JSONシリアライズ

		Returns:
			JSONエントリー
		"""
		if self.has_method(SerializationProtocol.to_json.__name__):
			calls = self.invocation(SerializationProtocol.to_json.__name__)
			dump = Json.new_object()
			arg_ref = Reflection.factory().on.from_json(Json(dump.addr))
			calls.on.under_at(0).on.assign(arg_ref.addr)
			calls.on.invoke()
			Json(dump.addr).apply_of('__class__', self._concrete_atom.class_dsn)
			return dump
		else:
			dump = super().to_json()
			Json(dump.addr).apply_of('__class__', self._concrete_atom.class_dsn)
			return dump

	@override
	def from_json(self, json: Json) -> None:
		"""JSONデシリアライズ

		Args:
			json: JSON
		Raises:
			IncompatibleConvertion: 復元するクラスの型が不一致
			IncompatibleConvertion: 復元メソッドの引数の型が不一致
		Note:
			```
			* 復元用のキーに保存されたクラスDSNからインスタンスを復元 @see to_json
			* 復元用のキーが存在しない場合は、インスタンスは事前の初期化処理によって生成済みと言う前提で扱う
			```
		"""
		if not self.is_root and json.has_key('__class__'):
			uclass = ClassDSN.from_dsn(json['__class__'].as_string).resolve_class()
			if not Atoms.from_type(uclass).is_a(self.atom):
				raise Errors.IncompatibleConvertion(ReflectionObject.from_json, self, uclass.on.GetName())

			new_entity = NewObject(UObject, self._outer_of_root, uclass)
			self._assign_unsafe(new_entity)

		if not self.has_method(SerializationProtocol.from_json.__name__):
			super().from_json(json)
			return

		calls = self.invocation(SerializationProtocol.from_json.__name__)
		arg_ref = Reflection.factory().on.from_json(json)
		calls.on.under_at(0).on.assign(arg_ref.addr)
		calls.on.invoke()

	# endregion
	# region 関数コール

	def invocation(self, name: str) -> CSP[ReflectionFunction]:
		"""メソッドのリフレクションを生成

		Args:
			name: メソッド名
		Returns:
			リフレクション(関数)
		"""
		return Reflection.factory().on.new_method(CP(self), self._concrete_atom.method_of(name)).down(ReflectionFunction)

	# endregion
