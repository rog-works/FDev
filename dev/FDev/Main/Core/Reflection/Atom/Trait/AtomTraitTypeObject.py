from typing import Annotated, override

from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from UE5.Core.UObject.NameTypes import Name
from UE5.CoreUObject.Templates.Casts import CastFieldChecked
from UE5.CoreUObject.UObject.Object import UClass, UFunction
from UE5.CoreUObject.UObject.UnrealType import ObjectProperty

from compatible.lang.error import Errors
from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomTypes
from FDev.Main.Core.Reflection.Atom.Atoms import Atoms
from FDev.Main.Core.Reflection.Atom.AtomTrait import AtomTrait
from FDev.Main.Core.Reflection.ClassDSN import ClassDSN
from FDev.Main.Core.Reflection.TypeInspector import TypeInspector


class AtomTraitTypeObject(AtomTrait):
	"""型情報トレイト(オブジェクト)"""

	__unders: list[tuple[str, Annotated[Atom, Embed.immutable]]]
	__ufuncs: dict[str, CP[UFunction] | None]

	def __init__(self) -> None:
		"""インスタンスを生成"""
		super().__init__()
		self.__unders = []
		self.__ufuncs = {}

	@property
	@override
	def atom_type(self) -> AtomTypes:
		return AtomTypes.TypeObject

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
		return self.__uclass(atom).on.GetPathName()

	@override
	def is_same_strict(self, atom: Annotated[Atom, Embed.immutable], other: Annotated[Atom, Embed.immutable]) -> bool:
		if other.trait.on.atom_type == AtomTypes.TypeObject:
			return self.__uclass(atom) == self.__uclass(other)
		else:
			return self.__uclass(atom) == CastFieldChecked(ObjectProperty, other.origin_prop).on.PropertyClass

	# endregion
	# region 一般(クラス/構造体)

	@override
	def class_dsn(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return ClassDSN.from_type(self.__uclass(atom)).dsn

	@override
	def is_a(self, atom: Annotated[Atom, Embed.immutable], base: Annotated[Atom, Embed.immutable]) -> bool:
		if base.trait.on.atom_type == AtomTypes.TypeObject:
			return self.__uclass(atom).on.IsChildOf(self.__uclass(base))
		else:
			return self.__uclass(atom).on.IsChildOf(CastFieldChecked(ObjectProperty, base.origin_prop).on.PropertyClass)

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

		raise Errors.Never(AtomTraitTypeObject.under_of, atom, name)

	# endregion
	# region メソッド

	@override
	def has_method(self, atom: Annotated[Atom, Embed.immutable], method_name: str) -> bool:
		if method_name not in self.__ufuncs:
			self.__ufuncs[method_name] = self.__uclass(atom).on.FindFunctionByName(Name(method_name))

		return self.__ufuncs[method_name] is not None

	@override
	def method_of(self, atom: Annotated[Atom, Embed.immutable], method_name: str) -> Annotated[Atom, Embed.immutable]:
		if method_name not in self.__ufuncs:
			self.__ufuncs[method_name] = self.__uclass(atom).on.FindFunctionByName(Name(method_name))

		ufunc = self.__ufuncs[method_name]
		if not ufunc:
			raise Errors.OutOfBounds(AtomTraitTypeObject.method_of, atom, method_name)

		return Atoms.from_type(ufunc)

	# endregion
	# region 特化/メソッド

	def method_names(self, atom: Annotated[Atom, Embed.immutable]) -> list[str]:
		"""Args: atom: 型情報 Returns: メソッド名リスト Note: デバッグ用"""
		return TypeInspector.method_names(self.__uclass(atom))

	# endregion
	# region その他

	def __uclass(self, atom: Annotated[Atom, Embed.immutable]) -> CP[UClass]:
		"""Args: atom: 型情報 Returns: 型情報"""
		return atom.origin_utype.as_a(UClass)

	def __lookup(self, atom: Annotated[Atom, Embed.immutable]) -> None:
		"""配下要素一覧を生成 Args: atom: 型情報"""
		if len(self.__unders) == 0:
			for name, prop in TypeInspector.props(self.__uclass(atom)):
				self.__unders.append((name, Atoms.for_under_prop(prop)))

	# endregion
