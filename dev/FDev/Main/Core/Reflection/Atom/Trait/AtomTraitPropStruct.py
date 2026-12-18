from typing import Annotated, override

from tranp.app.compatible.cpp.classes import void
from tranp.app.compatible.cpp.convertion import immutable_const_cast
from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.Templates.Casts import CastFieldChecked
from UE5.CoreUObject.UObject.Object import UStruct
from UE5.CoreUObject.UObject.UnrealType import StructProperty

from compatible.lang.error import Errors
from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomInquiries, AtomTypes
from FDev.Main.Core.Reflection.Atom.Atoms import Atoms
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropBase import AtomTraitPropBase
from FDev.Main.Core.Reflection.ClassDSN import ClassDSN


class AtomTraitPropStruct(AtomTraitPropBase):
	"""型情報トレイト(プロパティー/構造体)"""

	__atom: CP[Atom] | None

	def __init__(self) -> None:
		"""インスタンスを生成"""
		super().__init__()
		self.__atom = None

	@property
	@override
	def atom_type(self) -> AtomTypes:
		return AtomTypes.PropStruct

	# region 一般

	@override
	def classification(self, atom: Annotated[Atom, Embed.immutable]) -> Classifications:
		return Classifications.Struct

	@override
	def scalar(self, atom: Annotated[Atom, Embed.immutable]) -> Scalars:
		return Scalars.NoScalar

	@override
	def type_name(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return self.__utype(atom).on.GetName()

	@override
	def dsn(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return atom.origin_prop.on.GetPathName()

	@override
	def its(self, atom: Annotated[Atom, Embed.immutable], inquiry: AtomInquiries) -> bool:
		return self._its(atom, inquiry)

	@override
	def is_same_strict(self, atom: Annotated[Atom, Embed.immutable], other: Annotated[Atom, Embed.immutable]) -> bool:
		if other.trait.on.atom_type == AtomTypes.TypeStruct:
			return self.__utype(atom) == other.origin_utype
		elif other.trait.on.atom_type == AtomTypes.PropStruct:
			return self.__utype(atom) == self.__utype(other)
		elif other.trait.on.atom_type == AtomTypes.Json:
			return self.__utype(atom) == Json.StaticStruct()

		# XXX その他は存在しない
		raise Errors.Never(atom, other)

	# endregion
	# region 一般(クラス/構造体)

	@override
	def class_dsn(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return ClassDSN.from_type(self.__utype(atom)).dsn

	@override
	def is_a(self, atom: Annotated[Atom, Embed.immutable], base: Annotated[Atom, Embed.immutable]) -> bool:
		# XXX baseはTypeStruct以外ほぼあり得ないので限定的に判定
		return self.__utype(atom) == base.origin_utype

	# endregion
	# region スキーマ

	@override
	def length(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json]) -> int:
		return self.__resolve(atom).length(context)

	@override
	def has_key(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], key: str) -> bool:
		return self.__resolve(atom).has_key(context, key)

	@override
	def key_at(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], index: int) -> str:
		return self.__resolve(atom).key_at(context, index)

	@override
	def under_at(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], index: int) -> Annotated[Atom, Embed.immutable]:
		return self.__resolve(atom).under_at(context, index)

	@override
	def under_of(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], name: str) -> Annotated[Atom, Embed.immutable]:
		return self.__resolve(atom).under_of(context, name)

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
	# region その他

	def __utype(self, atom: Annotated[Atom, Embed.immutable]) -> CP[UStruct]:
		"""Args: atom: 型情報 @immutable Returns: 構造体の型情報"""
		return CastFieldChecked(StructProperty, atom.origin_prop).on.Struct

	def __resolve(self, atom: Annotated[Atom, Embed.immutable]) -> Annotated[Atom, Embed.immutable]:
		"""Args: atom: 型情報 @immutable Returns: 型情報 @immutable"""
		if not self.__atom:
			self.__atom = CP(immutable_const_cast(Atom, Atoms.from_type(self.__utype(atom))))

		return self.__atom.raw

	# endregion
