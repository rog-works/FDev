from typing import Annotated, override

from tranp.app.compatible.cpp.classes import void
from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.Templates.Casts import CastFieldChecked
from UE5.CoreUObject.UObject.UnrealType import ArrayProperty, ScriptArrayHelper

from compatible.lang.error import Errors
from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomInquiries, AtomTypes
from FDev.Main.Core.Reflection.Atom.Atoms import Atoms
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropBase import AtomTraitPropBase


class AtomTraitPropArray(AtomTraitPropBase):
	"""型情報トレイト(プロパティー/配列)"""

	@property
	@override
	def atom_type(self) -> AtomTypes:
		return AtomTypes.PropArray

	# region 一般

	@override
	def classification(self, atom: Annotated[Atom, Embed.immutable]) -> Classifications:
		return Classifications.Array

	@override
	def scalar(self, atom: Annotated[Atom, Embed.immutable]) -> Scalars:
		return Scalars.NoScalar

	@override
	def type_name(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return '{type}<{value}>'.format(type=str(list.__name__), value=self.under_at(atom, Atom.Contexts.Unders, Atom.Keys.ValueAt).type_name)

	@override
	def dsn(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return atom.origin_prop.on.GetPathName()

	@override
	def its(self, atom: Annotated[Atom, Embed.immutable], inquiry: AtomInquiries) -> bool:
		return self._its(atom, inquiry)

	@override
	def is_same_strict(self, atom: Annotated[Atom, Embed.immutable], other: Annotated[Atom, Embed.immutable]) -> bool:
		return self.under_at(atom, Atom.Contexts.Unders, Atom.Keys.ValueAt).is_same(other.under_at(Atom.Contexts.Unders, Atom.Keys.ValueAt))

	# endregion
	# region スキーマ

	@override
	def length(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json]) -> int:
		return 1

	@override
	def has_key(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], key: str) -> bool:
		return key == Atom.Keys.Value

	@override
	def key_at(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], index: int) -> str:
		if index != Atom.Keys.ValueAt:
			raise Errors.Never(AtomTraitPropArray.key_at, atom)

		return Atom.Keys.Value

	@override
	def under_at(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], index: int) -> Annotated[Atom, Embed.immutable]:
		if index != Atom.Keys.ValueAt:
			raise Errors.Never(AtomTraitPropArray.under_at, atom)

		return Atoms.for_under_prop(CastFieldChecked(ArrayProperty, atom.origin_prop).on.Inner)

	@override
	def under_of(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], name: str) -> Annotated[Atom, Embed.immutable]:
		if name != Atom.Keys.Value:
			raise Errors.Never(AtomTraitPropArray.under_of, atom)

		return Atoms.for_under_prop(CastFieldChecked(ArrayProperty, atom.origin_prop).on.Inner)

	# endregion
	# region 属性参照・更新(親=クラス/構造体)

	@override
	def attr_at(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], object_at: CP[void], traversable: bool = True) -> CP[void]:
		return self._attr_at(atom, object_at)

	@override
	def apply_to_attr(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], object_at: CP[void], value_at: CP[void]) -> None:
		self._apply_to_attr(atom, object_at, value_at)

	# endregion
	# region 属性参照・更新(親=配列/連想配列)

	@override
	def element_at(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int, traversable: bool = True) -> CP[void]:
		if self._in_array(atom):
			return self._element_at_in_array(atom, collection_at, index)
		else:
			return self._element_at_in_map(atom, collection_at, index)

	@override
	def map_key_at(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int) -> CP[void]:
		return self._map_key_at(atom, collection_at, index)

	@override
	def apply_to_element(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int, value_at: CP[void]) -> None:
		self._apply_to_element(atom, collection_at, index, value_at)

	# endregion
	# region 配列操作(自身=配列/連想配列)

	@override
	def count_of_elements(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void]) -> int:
		return ScriptArrayHelper(CastFieldChecked(ArrayProperty, atom.origin_prop), collection_at).Num()

	@override
	def add_element(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], add_explain: str) -> int:
		return ScriptArrayHelper(CastFieldChecked(ArrayProperty, atom.origin_prop), collection_at).AddValue()

	# @deprecated
	# @override
	# def remove_element_at(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int) -> None:
	# 	return ScriptArrayHelper(CastFieldChecked(ArrayProperty, atom.origin_prop), collection_at).RemoveValues(index)

	@override
	def clear_elements(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void]) -> None:
		ScriptArrayHelper(CastFieldChecked(ArrayProperty, atom.origin_prop), collection_at).EmptyValues()

	# endregion
