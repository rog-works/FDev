from typing import Annotated, override

from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from UE5.Core.UObject.NameTypes import Name
from UE5.CoreUObject.Templates.Casts import CastFieldChecked
from UE5.CoreUObject.UObject.Object import FunctionFlags_, UClass, UFunction
from UE5.CoreUObject.UObject.UnrealType import ObjectProperty

from compatible.lang.error import Errors
from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomTypes
from FDev.Main.Core.Reflection.Atom.Atoms import Atoms
from FDev.Main.Core.Reflection.Atom.AtomTrait import AtomTrait
from FDev.Main.Core.Reflection.ClassDSN import ClassDSN


class AtomTraitTypeTypeVar(AtomTrait):
	"""型情報トレイト(タイプ変数)"""

	__ufuncs: dict[str, CP[UFunction]]

	def __init__(self) -> None:
		"""インスタンスを生成"""
		super().__init__()
		self.__ufuncs = {}

	@property
	@override
	def atom_type(self) -> AtomTypes:
		return AtomTypes.TypeTypeVar

	# region 一般

	@override
	def classification(self, atom: Annotated[Atom, Embed.immutable]) -> Classifications:
		return Classifications.TypeVar

	@override
	def scalar(self, atom: Annotated[Atom, Embed.immutable]) -> Scalars:
		return Scalars.NoScalar

	@override
	def type_name(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return '{cls}<{type}>'.format(cls=UClass.StaticClass().on.GetName(), type=self.__uclass(atom).on.GetName())

	@override
	def dsn(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return self.__uclass(atom).on.GetPathName()

	@override
	def is_same_strict(self, atom: Annotated[Atom, Embed.immutable], other: Annotated[Atom, Embed.immutable]) -> bool:
		if other.trait.on.atom_type == AtomTypes.TypeTypeVar:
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
		# XXX baseはTypeObject以外ほぼあり得ないので限定的に判定
		return self.__uclass(atom).on.IsChildOf(self.__uclass(base))

	# endregion
	# region メソッド

	@override
	def has_method(self, atom: Annotated[Atom, Embed.immutable], method_name: str) -> bool:
		if method_name not in self.__ufuncs:
			ufunc = self.__uclass(atom).on.FindFunctionByName(Name(method_name))
			# スタティックメソッドのみ保持
			if ufunc and ufunc.on.HasAnyFunctionFlags(FunctionFlags_.FUNC_Static):
				self.__ufuncs[method_name] = ufunc

		return method_name in self.__ufuncs

	@override
	def method_of(self, atom: Annotated[Atom, Embed.immutable], method_name: str) -> Annotated[Atom, Embed.immutable]:
		if not self.has_method(atom, method_name):
			raise Errors.OutOfBounds(AtomTraitTypeTypeVar.method_of, atom, method_name)

		return Atoms.from_type(self.__ufuncs[method_name])

	# endregion
	# region その他

	def __uclass(self, atom: Annotated[Atom, Embed.immutable]) -> CP[UClass]:
		"""Args: atom: 型情報 Returns: 型情報"""
		return atom.origin_utype.as_a(UClass)

	# endregion
