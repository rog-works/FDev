from typing import Annotated, override

from tranp.app.compatible.cpp.classes import void
from tranp.app.compatible.cpp.convertion import immutable_const_cast
from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from UE5.Core.UObject.NameTypes import Name
from UE5.CoreUObject.Templates.Casts import CastFieldChecked
from UE5.CoreUObject.UObject.Object import UClass
from UE5.CoreUObject.UObject.UnrealType import ObjectProperty

from compatible.lang.error import Errors
from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomInquiries, AtomTypes
from FDev.Main.Core.Reflection.Atom.Atoms import Atoms
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropBase import AtomTraitPropBase
from FDev.Main.Core.Reflection.ClassDSN import ClassDSN


class AtomTraitPropObject(AtomTraitPropBase):
	"""型情報トレイト(プロパティー/オブジェクト)"""

	__atom: CP[Atom] | None

	def __init__(self) -> None:
		"""インスタンスを生成"""
		super().__init__()
		self.__atom = None

	@property
	@override
	def atom_type(self) -> AtomTypes:
		return AtomTypes.PropObject

	# region 一般

	@override
	def classification(self, atom: Annotated[Atom, Embed.immutable]) -> Classifications:
		return Classifications.Object

	@override
	def scalar(self, atom: Annotated[Atom, Embed.immutable]) -> Scalars:
		return Scalars.NoScalar

	@override
	def type_name(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return self.__uclass(atom).on.GetName()

	@override
	def dsn(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return atom.origin_prop.on.GetPathName()

	@override
	def its(self, atom: Annotated[Atom, Embed.immutable], inquiry: AtomInquiries) -> bool:
		return self._its(atom, inquiry)

	@override
	def is_same_strict(self, atom: Annotated[Atom, Embed.immutable], other: Annotated[Atom, Embed.immutable]) -> bool:
		if other.trait.on.atom_type == AtomTypes.TypeObject:
			return self.__uclass(atom) == other.origin_utype
		else:
			return self.__uclass(atom) == self.__uclass(other)

	# endregion
	# region 一般(クラス/構造体)

	@override
	def class_dsn(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return ClassDSN.from_type(self.__uclass(atom)).dsn

	@override
	def is_a(self, atom: Annotated[Atom, Embed.immutable], base: Annotated[Atom, Embed.immutable]) -> bool:
		if base.trait.on.atom_type == AtomTypes.TypeObject:
			return self.__uclass(atom).on.IsChildOf(base.origin_utype.down(UClass))
		else:
			return self.__uclass(atom).on.IsChildOf(self.__uclass(base))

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
	# region メソッド

	@override
	def has_method(self, atom: Annotated[Atom, Embed.immutable], method_name: str) -> bool:
		return self.__uclass(atom).on.FindFunctionByName(Name(method_name)) is not None

	@override
	def method_of(self, atom: Annotated[Atom, Embed.immutable], method_name: str) -> Annotated[Atom, Embed.immutable]:
		ufunc = self.__uclass(atom).on.FindFunctionByName(Name(method_name))
		if not ufunc:
			raise Errors.OutOfBounds(AtomTraitPropObject.method_of, atom, method_name)

		return Atoms.from_type(ufunc)

	# endregion
	# region 属性参照・更新(親=クラス/構造体)

	@override
	def attr_at(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], object_at: CP[void], traversable: bool = True) -> CP[void]:
		if traversable:
			return self._attr_at_addr_traverse(atom, object_at)
		else:
			return self._attr_at(atom, object_at)

	@override
	def apply_to_attr(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], object_at: CP[void], value_at: CP[void]) -> None:
		self._apply_to_attr_addr(atom, object_at, value_at)

	# endregion
	# region 属性参照・更新(親=配列/連想配列)

	@override
	def element_at(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int, traversable: bool = True) -> CP[void]:
		if self._in_array(atom):
			if traversable:
				return self._element_at_in_array_addr_traverse(atom, collection_at, index)
			else:
				return self._element_at_in_array(atom, collection_at, index)
		else:
			if traversable:
				return self._element_at_in_map_addr_traverse(atom, collection_at, index)
			else:
				return self._element_at_in_map(atom, collection_at, index)

	@override
	def map_key_at(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int) -> CP[void]:
		return self._map_key_at_addr(atom, collection_at, index)

	@override
	def apply_to_element(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int, value_at: CP[void]) -> None:
		self._apply_to_element_addr(atom, collection_at, index, value_at)

	# endregion
	# region その他

	def __uclass(self, atom: Annotated[Atom, Embed.immutable]) -> CP[UClass]:
		"""Args: atom: 型情報 @immutable Returns: クラスの型情報"""
		return CastFieldChecked(ObjectProperty, atom.origin_prop).on.PropertyClass

	def __resolve(self, atom: Annotated[Atom, Embed.immutable]) -> Annotated[Atom, Embed.immutable]:
		"""Args: atom: 型情報 @immutable Returns: 型情報 @immutable"""
		if not self.__atom:
			self.__atom = CP(immutable_const_cast(Atom, Atoms.from_type(self.__uclass(atom))))

		return self.__atom.raw

	# endregion
