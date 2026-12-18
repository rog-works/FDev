from typing import Annotated, override

from tranp.app.compatible.cpp.classes import void
from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.Templates.Casts import CastFieldChecked
from UE5.CoreUObject.UObject.Object import UClass, UFunction, UObject
from UE5.CoreUObject.UObject.UnrealType import ObjectProperty

from compatible.lang.error import Errors
from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomInquiries, AtomTypes
from FDev.Main.Core.Reflection.Atom.Atoms import Atoms
from FDev.Main.Core.Reflection.Atom.AtomTrait import AtomTrait
from FDev.Main.Core.Reflection.ClassDSN import ClassDSN
from FDev.Main.Core.Reflection.TypeInspector import TypeInspector


class AtomTraitTypeFunction(AtomTrait):
	"""型情報トレイト(関数)"""

	__params: list[tuple[str, Annotated[Atom, Embed.immutable]]]
	__returns: list[tuple[str, Annotated[Atom, Embed.immutable]]]
	__injectables: list[CP[UClass]]
	__lookuped: bool

	def __init__(self) -> None:
		"""インスタンスを生成"""
		super().__init__()
		self.__params = []
		self.__returns = []
		self.__injectables = []
		self.__lookuped = False

	@property
	@override
	def atom_type(self) -> AtomTypes:
		return AtomTypes.TypeFunction

	# region 一般

	@override
	def classification(self, atom: Annotated[Atom, Embed.immutable]) -> Classifications:
		return Classifications.Function

	@override
	def scalar(self, atom: Annotated[Atom, Embed.immutable]) -> Scalars:
		return Scalars.NoScalar

	@override
	def type_name(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return self.__ufunc(atom).on.GetName()

	@override
	def dsn(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return self.__ufunc(atom).on.GetPathName()

	@override
	def is_same_strict(self, atom: Annotated[Atom, Embed.immutable], other: Annotated[Atom, Embed.immutable]) -> bool:
		return self.__ufunc(atom) == self.__ufunc(other)

	# endregion
	# region 一般(クラス/構造体)

	@override
	def class_dsn(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return ClassDSN.from_type(self.__ufunc(atom)).dsn

	# endregion
	# region スキーマ

	@override
	def length(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json]) -> int:
		self.__lookup(atom)
		return len(self.__params)

	@override
	def has_key(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], key: str) -> bool:
		self.__lookup(atom)
		for in_key, in_atom in self.__params:
			if in_key == key:
				return True

		return False

	@override
	def key_at(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], index: int) -> str:
		self.__lookup(atom)
		return self.__params[index][0]

	@override
	def under_at(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], index: int) -> Annotated[Atom, Embed.immutable]:
		self.__lookup(atom)
		return self.__params[index][1]

	@override
	def under_of(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], name: str) -> Annotated[Atom, Embed.immutable]:
		self.__lookup(atom)
		for key, under in self.__params:
			if key == name:
				return under

		raise Errors.Never(AtomTraitTypeFunction.under_of, atom, name)

	# endregion
	# region 関数コール(自身=関数)

	@override
	def invoke(self, atom: Annotated[Atom, Embed.immutable], receiver: CP[UObject], calls_at: CP[void]) -> None:
		receiver.on.ProcessEvent(self.__ufunc(atom), calls_at)

	@override
	def result(self, atom: Annotated[Atom, Embed.immutable]) -> Annotated[Atom, Embed.immutable]:
		self.__lookup(atom)
		return self.__returns[0][1]

	# endregion
	# region 特化/関数シグネチャー

	def owner_uclass(self, atom: Annotated[Atom, Embed.immutable]) -> CP[UClass]:
		"""Args: atom: 型情報 @immutable Returns: メソッドを所有するクラスの型情報"""
		return self.__ufunc(atom).on.GetOuterUClass()

	def params(self, atom: Annotated[Atom, Embed.immutable]) -> Annotated[list[tuple[str, Annotated[Atom, Embed.immutable]]], Embed.immutable]:
		"""Args: atom: 型情報 @immutable Returns: 型情報リスト(引数) @immutable"""
		self.__lookup(atom)
		return self.__params

	def has_returns(self, atom: Annotated[Atom, Embed.immutable]) -> bool:
		"""Args: atom: 型情報 @immutable Returns: True = 戻り値が存在"""
		self.__lookup(atom)
		return len(self.__returns) > 0

	def length_of_returns(self, atom: Annotated[Atom, Embed.immutable]) -> int:
		"""Args: atom: 型情報 @immutable Returns: 戻り値の数"""
		self.__lookup(atom)
		return len(self.__returns)

	def return_at(self, atom: Annotated[Atom, Embed.immutable], index: int) -> Annotated[Atom, Embed.immutable]:
		"""Args: atom: 型情報 @immutable, index: インデックス Returns: 型情報(戻り値) @immutable"""
		self.__lookup(atom)
		return self.__returns[index][1]

	def returns(self, atom: Annotated[Atom, Embed.immutable]) -> Annotated[list[tuple[str, Annotated[Atom, Embed.immutable]]], Embed.immutable]:
		"""Args: atom: 型情報 @immutable Returns: 型情報リスト(戻り値) @immutable"""
		self.__lookup(atom)
		return self.__returns

	def injectable_params(self, atom: Annotated[Atom, Embed.immutable]) -> Annotated[list[CP[UClass]], Embed.immutable]:
		"""Args: atom: 型情報 @immutable Returns: 型情報リスト(引数/DI用) @immutable"""
		self.__lookup(atom)
		# XXX DI用のメソッドは少数ではあるが、実行効率を優先してキャッシュ
		if len(self.__injectables) != len(self.__params):
			self.__injectables = [CastFieldChecked(ObjectProperty, under.origin_prop).on.PropertyClass for _, under in self.__params]

		return self.__injectables

	# endregion
	# region その他

	def __ufunc(self, atom: Annotated[Atom, Embed.immutable]) -> CP[UFunction]:
		"""Args: atom: 型情報 @immutable Returns: 関数の型情報"""
		return atom.origin_utype.as_a(UFunction)

	def __lookup(self, atom: Annotated[Atom, Embed.immutable]) -> None:
		"""配下要素一覧を生成"""
		if self.__lookuped:
			return

		for name, prop in TypeInspector.props(self.__ufunc(atom)):
			under: Annotated[Atom, Embed.immutable] = Atoms.for_under_prop(prop)
			if under.its(AtomInquiries.Return):
				self.__returns.append((name, under))
			else:
				self.__params.append((name, under))

		self.__lookuped = True

	# endregion
