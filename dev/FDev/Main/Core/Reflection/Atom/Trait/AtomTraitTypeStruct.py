from typing import Annotated, override

from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.Templates.Casts import CastFieldChecked
from UE5.CoreUObject.UObject.Object import UStruct
from UE5.CoreUObject.UObject.UnrealType import StructProperty

from compatible.lang.error import Errors
from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomTypes
from FDev.Main.Core.Reflection.Atom.Atoms import Atoms
from FDev.Main.Core.Reflection.Atom.AtomTrait import AtomTrait
from FDev.Main.Core.Reflection.ClassDSN import ClassDSN
from FDev.Main.Core.Reflection.TypeInspector import TypeInspector


class AtomTraitTypeStruct(AtomTrait):
	"""型情報トレイト(構造体)"""

	__unders: list[tuple[str, Annotated[Atom, Embed.immutable]]]

	def __init__(self) -> None:
		"""インスタンスを生成"""
		super().__init__()
		self.__unders = []

	@property
	@override
	def atom_type(self) -> AtomTypes:
		return AtomTypes.TypeStruct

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
		return self.__utype(atom).on.GetPathName()

	@override
	def is_same_strict(self, atom: Annotated[Atom, Embed.immutable], other: Annotated[Atom, Embed.immutable]) -> bool:
		if other.trait.on.atom_type == AtomTypes.TypeStruct:
			return self.__utype(atom) == self.__utype(other)
		elif other.trait.on.atom_type == AtomTypes.PropStruct:
			return self.__utype(atom) == CastFieldChecked(StructProperty, other.origin_prop).on.Struct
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
		return self.__utype(atom) == self.__utype(base)

	# endregion
	# region スキーマ

	@override
	def length(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json]) -> int:
		self.__lookup(atom)
		return len(self.__unders)

	@override
	def has_key(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], key: str) -> bool:
		self.__lookup(atom)
		for in_key, in_atom in self.__unders:
			if in_key == key:
				return True

		return False

	@override
	def key_at(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], index: int) -> str:
		self.__lookup(atom)
		return self.__unders[index][0]

	@override
	def under_at(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], index: int) -> Annotated[Atom, Embed.immutable]:
		self.__lookup(atom)
		return self.__unders[index][1]

	@override
	def under_of(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], name: str) -> Annotated[Atom, Embed.immutable]:
		self.__lookup(atom)
		for key, under in self.__unders:
			if key == name:
				return under

		raise Errors.Never(AtomTraitTypeStruct.under_of, atom, name)

	# endregion
	# region その他

	def __utype(self, atom: Annotated[Atom, Embed.immutable]) -> CP[UStruct]:
		"""Args: atom: 型情報 Returns: 型情報"""
		return atom.origin_utype

	def __lookup(self, atom: Annotated[Atom, Embed.immutable]) -> None:
		"""配下要素一覧を生成 Args: atom: 型情報"""
		if len(self.__unders) == 0:
			for name, prop in TypeInspector.props(self.__utype(atom)):
				self.__unders.append((TypeInspector.to_definition_name_for_struct_prop(name), Atoms.for_under_prop(prop)))

	# endregion
