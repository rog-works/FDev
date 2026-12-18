from typing import Annotated, override

from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomInquiries, AtomTypes
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropBase import AtomTraitPropBase
from FDev.Main.Core.Reflection.TypeInspector import TypeInspector
from tranp.app.compatible.cpp.classes import void
from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.Templates.Casts import CastField
from UE5.CoreUObject.UObject.UnrealType import EnumProperty


class AtomTraitPropScalar(AtomTraitPropBase):
	"""型情報トレイト(プロパティー/スカラー)"""

	@property
	@override
	def atom_type(self) -> AtomTypes:
		return AtomTypes.PropScalar

	# region 一般

	@override
	def classification(self, atom: Annotated[Atom, Embed.immutable]) -> Classifications:
		return Classifications.Scalar

	@override
	def scalar(self, atom: Annotated[Atom, Embed.immutable]) -> Scalars:
		return TypeInspector.prop_to_scalar(atom.origin_prop)

	@override
	def type_name(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		if CastField(EnumProperty, atom.origin_prop):
			return atom.origin_prop.down(EnumProperty).on.GetEnum().on.GetName()
		else:
			return TypeInspector.to_scalar_name(atom.scalar)

	@override
	def dsn(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return atom.origin_prop.on.GetPathName()

	@override
	def its(self, atom: Annotated[Atom, Embed.immutable], inquiry: AtomInquiries) -> bool:
		return self._its(atom, inquiry)

	@override
	def is_same_strict(self, atom: Annotated[Atom, Embed.immutable], other: Annotated[Atom, Embed.immutable]) -> bool:
		return atom.scalar == other.scalar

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
