from abc import ABCMeta, abstractmethod
from typing import Annotated, override

from tranp.app.compatible.cpp.classes import void
from tranp.app.compatible.cpp.cvar import CP, CSP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.Object import UObject
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS, Abstract

from compatible.lang.error import Errors
from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomInquiries, AtomTypes
from FDev.Main.Core.Reflection.Atom.IAtomTrait import IAtomTrait


class AtomTrait(IAtomTrait[Atom]):
	"""型情報トレイト(基底)"""

	# region 一般

	@abstractmethod
	def classification(self, atom: Annotated[Atom, Embed.immutable]) -> Classifications:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.roles_from_origin"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def scalar(self, atom: Annotated[Atom, Embed.immutable]) -> Scalars:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.roles_from_origin"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def type_name(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.type_name"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def dsn(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.dsn"""
		raise Errors.MustBeImplemented

	@override
	@Embed.allow_override
	def its(self, atom: Annotated[Atom, Embed.immutable], inquiry: AtomInquiries) -> bool:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.its"""
		return False

	@abstractmethod
	def is_same_strict(self, atom: Annotated[Atom, Embed.immutable], other: Annotated[Atom, Embed.immutable]) -> bool:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.is_same"""
		raise Errors.MustBeImplemented

	# endregion
	# region 一般(クラス/構造体)

	@override
	@Embed.allow_override
	def class_dsn(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.class_dsn"""
		raise Errors.NotAllowed(AtomTrait.class_dsn, atom)

	@override
	@Embed.allow_override
	def is_a(self, atom: Annotated[Atom, Embed.immutable], base: Annotated[Atom, Embed.immutable]) -> bool:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.is_a"""
		raise Errors.NotAllowed(AtomTrait.is_a, atom)

	# endregion
	# region スキーマ

	@override
	@Embed.allow_override
	def length(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json]) -> int:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.length"""
		raise Errors.NotAllowed(AtomTrait.length, atom)

	@override
	@Embed.allow_override
	def has_key(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], key: str) -> bool:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.has_key"""
		raise Errors.NotAllowed(AtomTrait.has_key, atom)

	@override
	@Embed.allow_override
	def key_at(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], index: int) -> str:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.key_at"""
		raise Errors.NotAllowed(AtomTrait.key_at, atom)

	@override
	@Embed.allow_override
	def under_at(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], index: int) -> Annotated[Atom, Embed.immutable]:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.under_at"""
		raise Errors.NotAllowed(AtomTrait.under_at, atom)

	@override
	@Embed.allow_override
	def under_of(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], name: str) -> Annotated[Atom, Embed.immutable]:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.under_of"""
		raise Errors.NotAllowed(AtomTrait.under_of, atom)

	# endregion
	# region メソッド

	@override
	@Embed.allow_override
	def has_method(self, atom: Annotated[Atom, Embed.immutable], method_name: str) -> bool:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.has_method"""
		raise Errors.NotAllowed(AtomTrait.has_method, atom)

	@override
	@Embed.allow_override
	def method_of(self, atom: Annotated[Atom, Embed.immutable], method_name: str) -> Annotated[Atom, Embed.immutable]:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.method_of"""
		raise Errors.NotAllowed(AtomTrait.method_of, atom)

	# endregion
	# region 属性参照・更新(親=クラス/構造体)

	@override
	@Embed.allow_override
	def attr_at(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], object_at: CP[void], traversable: bool = True) -> CP[void]:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.attr_at"""
		raise Errors.NotAllowed(AtomTrait.attr_at, atom)

	@override
	@Embed.allow_override
	def apply_to_attr(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], object_at: CP[void], value_at: CP[void]) -> None:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.apply_to_attr"""
		raise Errors.NotAllowed(AtomTrait.apply_to_attr, atom)

	# endregion
	# region 属性更新(親=スカラー)

	@override
	@Embed.allow_override
	def apply_entity(self, atom: Annotated[Atom, Embed.immutable], object_at: CP[void], value_at: CP[void]) -> None:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.apply_entity"""
		raise Errors.NotAllowed(AtomTrait.apply_entity, atom)

	# endregion
	# region 属性参照・更新(親=配列/連想配列)

	@override
	@Embed.allow_override
	def element_at(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int, traversable: bool = True) -> CP[void]:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.element_at"""
		raise Errors.NotAllowed(AtomTrait.element_at, atom)

	@override
	@Embed.allow_override
	def map_key_at(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int) -> CP[void]:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.map_key_at"""
		raise Errors.NotAllowed(AtomTrait.map_key_at, atom)

	@override
	@Embed.allow_override
	def apply_to_element(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int, value_at: CP[void]) -> None:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.apply_to_element"""
		raise Errors.NotAllowed(AtomTrait.apply_to_element, atom)

	# endregion
	# region 配列操作(自身=配列/連想配列)

	@override
	@Embed.allow_override
	def count_of_elements(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void]) -> int:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.count_of_elements"""
		raise Errors.NotAllowed(AtomTrait.count_of_elements, atom)

	@override
	@Embed.allow_override
	def add_element(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], add_explain: str) -> int:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.add_element"""
		raise Errors.NotAllowed(AtomTrait.add_element, atom)

	# @deprecated
	# @override
	# @Embed.allow_override
	# def remove_element_at(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int) -> None:
	# 	"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.remove_element_at"""
	# 	raise Errors.NotAllowed(AtomTrait.remove_element_at, atom)

	@override
	@Embed.allow_override
	def clear_elements(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void]) -> None:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.clear_elements"""
		raise Errors.NotAllowed(AtomTrait.clear_elements, atom)

	# endregion
	# region 関数コール(自身=関数)

	@override
	@Embed.allow_override
	def invoke(self, atom: Annotated[Atom, Embed.immutable], receiver: CP[UObject], calls_at: CP[void]) -> None:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.invoke"""
		raise Errors.NotAllowed(AtomTrait.invoke, atom)

	@override
	@Embed.allow_override
	def result(self, atom: Annotated[Atom, Embed.immutable]) -> Annotated[Atom, Embed.immutable]:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.result"""
		raise Errors.NotAllowed(AtomTrait.invoke, atom)

	# endregion


class IAtomTraitFactory(metaclass=ABCMeta):
	"""型情報トレイトファクトリー(インターフェイス)"""

	@abstractmethod
	def create(self, atom_type: AtomTypes) -> CSP[AtomTrait]:
		"""型情報トレイトを生成

		Args:
			atom_type: 型情報種別
		Returns:
			型情報トレイト
		"""
		...


@Embed.alias('U', prefix=True)
@UCLASS(Abstract)
class IAtomModuleFactory(UObject):
	"""型情報モジュールファクトリー(インターフェイス)"""

	@Embed.allow_override
	def factory(self) -> CSP[IAtomTraitFactory]:
		"""型情報トレイトファクトリーを生成

		Returns:
			型情報トレイトファクトリー
		"""
		raise Errors.MustBeImplemented
