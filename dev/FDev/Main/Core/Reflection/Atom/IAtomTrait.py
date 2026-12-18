from abc import abstractmethod
from typing import Annotated

from tranp.app.compatible.cpp.classes import void
from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.Object import UObject

from compatible.lang.error import Errors
from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomInquiries, AtomTypes


class IAtomTrait[T_Atom]:
	"""型情報トレイト(インターフェイス)"""

	@Embed.allow_override
	def __py_destroy__(self) -> None:
		"""インスタンスを破棄"""
		...

	@property
	@abstractmethod
	def atom_type(self) -> AtomTypes:
		"""Returns: 型情報種別 Note: なるべく使用しないことを推奨"""
		raise Errors.MustBeImplemented

	# region 一般

	@abstractmethod
	def classification(self, atom: Annotated[T_Atom, Embed.immutable]) -> Classifications:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.classification"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def scalar(self, atom: Annotated[T_Atom, Embed.immutable]) -> Scalars:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.scalar"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def type_name(self, atom: Annotated[T_Atom, Embed.immutable]) -> str:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.type_name"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def dsn(self, atom: Annotated[T_Atom, Embed.immutable]) -> str:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.dsn"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def its(self, atom: Annotated[T_Atom, Embed.immutable], inquiry: AtomInquiries) -> bool:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.its"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def is_same_strict(self, atom: Annotated[T_Atom, Embed.immutable], other: Annotated[T_Atom, Embed.immutable]) -> bool:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.is_same"""
		raise Errors.MustBeImplemented

	# endregion
	# region 一般(クラス/構造体)

	@abstractmethod
	def class_dsn(self, atom: Annotated[T_Atom, Embed.immutable]) -> str:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.class_dsn"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def is_a(self, atom: Annotated[T_Atom, Embed.immutable], base: Annotated[T_Atom, Embed.immutable]) -> bool:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.is_a"""
		raise Errors.MustBeImplemented

	# endregion
	# region スキーマ

	@abstractmethod
	def length(self, atom: Annotated[T_Atom, Embed.immutable], context: CP[Json]) -> int:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.length"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def has_key(self, atom: Annotated[T_Atom, Embed.immutable], context: CP[Json], key: str) -> bool:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.has_key"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def key_at(self, atom: Annotated[T_Atom, Embed.immutable], context: CP[Json], index: int) -> str:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.key_at"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def under_at(self, atom: Annotated[T_Atom, Embed.immutable], context: CP[Json], index: int) -> Annotated[T_Atom, Embed.immutable]:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.under_at"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def under_of(self, atom: Annotated[T_Atom, Embed.immutable], context: CP[Json], name: str) -> Annotated[T_Atom, Embed.immutable]:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.under_of"""
		raise Errors.MustBeImplemented

	# endregion
	# region メソッド

	@abstractmethod
	def has_method(self, atom: Annotated[T_Atom, Embed.immutable], method_name: str) -> bool:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.has_method"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def method_of(self, atom: Annotated[T_Atom, Embed.immutable], method_name: str) -> Annotated[T_Atom, Embed.immutable]:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.method_of"""
		raise Errors.MustBeImplemented

	# endregion
	# region 属性参照・更新(親=クラス/構造体)

	@abstractmethod
	def attr_at(self, atom: Annotated[T_Atom, Embed.immutable], context: CP[Json], object_at: CP[void], traversable: bool = True) -> CP[void]:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.attr_at"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def apply_to_attr(self, atom: Annotated[T_Atom, Embed.immutable], context: CP[Json], object_at: CP[void], value_at: CP[void]) -> None:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.apply_to_attr"""
		raise Errors.MustBeImplemented

	# endregion
	# region 属性更新(親=スカラー)

	@abstractmethod
	def apply_entity(self, atom: Annotated[T_Atom, Embed.immutable], object_at: CP[void], value_at: CP[void]) -> None:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.apply_entity"""
		raise Errors.MustBeImplemented

	# endregion
	# region 属性参照・更新(親=配列/連想配列)

	@abstractmethod
	def element_at(self, atom: Annotated[T_Atom, Embed.immutable], collection_at: CP[void], index: int, traversable: bool = True) -> CP[void]:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.element_at"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def map_key_at(self, atom: Annotated[T_Atom, Embed.immutable], collection_at: CP[void], index: int) -> CP[void]:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.map_key_at"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def apply_to_element(self, atom: Annotated[T_Atom, Embed.immutable], collection_at: CP[void], index: int, value_at: CP[void]) -> None:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.apply_to_element"""
		raise Errors.MustBeImplemented

	# endregion
	# region 配列操作(自身=配列/連想配列)

	@abstractmethod
	def count_of_elements(self, atom: Annotated[T_Atom, Embed.immutable], collection_at: CP[void]) -> int:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.count_of_elements"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def add_element(self, atom: Annotated[T_Atom, Embed.immutable], collection_at: CP[void], add_explain: str) -> int:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.add_element"""
		raise Errors.MustBeImplemented

	# @deprecated
	# @abstractmethod
	# def remove_element_at(self, atom: Annotated[T_Atom, Embed.immutable], collection_at: CP[void], index: int) -> None:
	# 	"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.remove_element_at"""
	# 	raise Errors.MustBeImplemented

	@abstractmethod
	def clear_elements(self, atom: Annotated[T_Atom, Embed.immutable], collection_at: CP[void]) -> None:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.clear_elements"""
		raise Errors.MustBeImplemented

	# endregion
	# region 関数コール(自身=関数)

	@abstractmethod
	def invoke(self, atom: Annotated[T_Atom, Embed.immutable], receiver: CP[UObject], calls_at: CP[void]) -> None:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.invoke"""
		raise Errors.MustBeImplemented

	@abstractmethod
	def result(self, atom: Annotated[T_Atom, Embed.immutable]) -> Annotated[T_Atom, Embed.immutable]:
		"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.result"""
		raise Errors.MustBeImplemented

	# endregion
