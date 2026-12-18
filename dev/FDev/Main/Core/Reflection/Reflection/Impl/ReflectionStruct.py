from typing import Annotated, override

from tranp.app.compatible.cpp.convertion import immutable_const_cast
from tranp.app.compatible.cpp.cvar import CP, CSP
from tranp.app.compatible.python.embed import Embed

from compatible.lang.error import Errors
from FDev.Main.Const.TypeConst import Classifications
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Lang.Json.JsonEntry import JsonEntry
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomInquiries, AtomTypes
from FDev.Main.Core.Reflection.Atom.Atoms import Atoms
from FDev.Main.Core.Reflection.Reflection.IReflection import IReflection
from FDev.Main.Core.Reflection.Reflection.Reflection import Reflection


class ReflectionStruct(Reflection):
	"""リフレクション(構造体)"""

	__concrete_atom: CP[Atom] | None

	def __init__(self) -> None:
		"""インスタンスを初期化"""
		super().__init__()
		self.__concrete_atom = None

	# region 型情報

	@property
	@override
	def _concrete_atom(self) -> Annotated[Atom, Embed.immutable]:
		"""Returns: 型情報 @immutable Raises: IncompatibleConvertion: JSONの型の不一致"""
		if self.__concrete_atom:
			return self.__concrete_atom.raw
		elif self.is_root:
			# ルート要素
			self.__concrete_atom = CP(immutable_const_cast(Atom, self.atom))
			return self.__concrete_atom.raw
		elif self.atom.trait.on.atom_type == AtomTypes.Json:
			# JSON
			self.__concrete_atom = CP(immutable_const_cast(Atom, self.atom))
			return self.__concrete_atom.raw
		elif self.atom.its(AtomInquiries.Param):
			# 引数
			self.__concrete_atom = CP(immutable_const_cast(Atom, self.atom))
			return self.__concrete_atom.raw
		elif not self.atom.is_same(Atoms.from_type(Json.StaticStruct())):
			# メンバー変数/JSON以外
			self.__concrete_atom = CP(immutable_const_cast(Atom, self.atom))
			return self.__concrete_atom.raw
		else:
			# メンバー変数/JSON
			self.__concrete_atom = CP(immutable_const_cast(Atom, Atoms.from_json(self.entity_at.down(Json).raw)))
			# XXX 公称型が構造体のため、Array/Object型以外は不許可
			if self.__concrete_atom.on.classification != Classifications.Struct:
				raise Errors.IncompatibleConvertion(ReflectionStruct._concrete_atom, self._concrete_atom, self.__concrete_atom)

			return self.__concrete_atom.raw

	# endregion
	# region 属性参照

	@property
	@override
	def length(self) -> int:
		"""Returns: 配下要素の数"""
		if self._concrete_atom.trait.on.atom_type == AtomTypes.Json:
			return self._concrete_atom.length(self.entity_at.down(Json))
		else:
			return self._concrete_atom.length(Atom.Contexts.Unders)

	@override
	def has_key(self, name: str) -> bool:
		"""指定のシンボル名が存在するか判定

		Args:
			name: シンボル名
		Returns:
			True = 存在
		"""
		if self._concrete_atom.trait.on.atom_type == AtomTypes.Json:
			return self._concrete_atom.has_key(self.entity_at.down(Json), name)
		else:
			return self._concrete_atom.has_key(Atom.Contexts.Unders, name)

	@override
	def key_at(self, index: int) -> str:
		"""配下要素のシンボル名を取得

		Args:
			index: インデックス
		Returns:
			シンボル名
		"""
		if self._concrete_atom.trait.on.atom_type == AtomTypes.Json:
			return self._concrete_atom.key_at(self.entity_at.down(Json), index)
		else:
			return self._concrete_atom.key_at(Atom.Contexts.Unders, index)

	@override
	def under_of(self, name: str) -> CSP[IReflection]:
		"""配下要素のリフレクションを生成

		Args:
			name: シンボル名
		Returns:
			リフレクション
		"""
		if self._concrete_atom.trait.on.atom_type == AtomTypes.Json:
			json_at = self.entity_at.down(Json)
			return Reflection.factory().on.new_json_attr(CP(self), self._concrete_atom.under_of(json_at, name), json_at.on.by(name))
		else:
			return Reflection.factory().on.new_attr(CP(self), self._concrete_atom.under_of(Atom.Contexts.Unders, name))

	@override
	def under_at(self, index: int) -> CSP[IReflection]:
		"""指定位置の配下要素のリフレクションを生成

		Args:
			index: インデックス
		Returns:
			リフレクション
		"""
		if self._concrete_atom.trait.on.atom_type == AtomTypes.Json:
			json_at = self.entity_at.down(Json)
			return Reflection.factory().on.new_json_attr(CP(self), self._concrete_atom.under_at(json_at, index), json_at.on.at(index))
		else:
			return Reflection.factory().on.new_attr(CP(self), self._concrete_atom.under_at(Atom.Contexts.Unders, index))

	@override
	def unders(self) -> list[CSP[IReflection]]:
		"""全ての配下要素のリフレクションを生成

		Args:
			name: シンボル名
		Returns:
			リフレクション
		"""
		return [self.under_at(i) for i in range(self.length)]

	# endregion
	# region 実体操作

	def assign_json(self, json: Json) -> None:
		"""代入(JSON)

		Args:
			json: JSON
		Raises:
			IncompatibleConvertion: JSON以外に対して実行
		"""
		if not self.is_a(Atoms.from_type(Json.StaticStruct())):
			raise Errors.IncompatibleConvertion(ReflectionStruct.assign_json, json)

		self._assign_unsafe(CP(json))

	# endregion
	# region シリアライズ

	@override
	def to_json(self) -> CSP[JsonEntry]:
		"""JSONシリアライズ

		Returns:
			JSONエントリー
		"""
		if self.is_a(Atoms.from_type(Json.StaticStruct())):
			return self.entity_at.down(Json).on.to_json()
		else:
			return super().to_json()

	@override
	def from_json(self, json: Json) -> None:
		"""JSONデシリアライズ

		Args:
			json: JSON
		"""
		if self.is_a(Atoms.from_type(Json.StaticStruct())):
			self.entity_at.down(Json).on.from_json(json)
		else:
			super().from_json(json)

	#endregion
