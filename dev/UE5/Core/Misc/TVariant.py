# @see Engine/Source/Runtime/Core/Public/Misc/TVariant.h

from typing import Annotated, Any, Generic, TypeVarTuple

from tranp.app.compatible.python.embed import Embed

from compatible.lang.error import Errors

Ts = TypeVarTuple('Ts')


class TVariant(Generic[*Ts]):
	"""バリアント型

	Note:
		```
		* C++のstd::variantの代替型。std::variantはunion型の近代化改修版
		* union型はユーザー定義型の受け入れが厳しく、非常に扱いにくいため、特別な理由が無ければこちらを推奨
		```
	"""

	__value_types: list[type[Any]]
	__value_type_at: int
	__value: Any

	def __init__(self, *value_types: type[Any]) -> None:
		"""インスタンスを生成

		Args:
			*value_types: 値の型リスト ※1
		Note:
			```
			* ※1: XXX Python: 指定必須
			* ※1: XXX C++: TypeAliasにより補完されるため指定するとコンパイルエラー
			```
		"""
		# @python
		self.__value_types = list(value_types)
		self.__value_type_at = -1
		self.__value = None

	@Embed.pure
	def GetIndex(self) -> int:
		"""Returns: 現在の型のインデックス"""
		return self.__value_type_at

	def Set[T](self, value_type: type[T], value: Annotated[T, Embed.immutable]) -> None:
		"""値を設定

		Args:
			value_type: 値の型
			value: 値 @immutable
		"""
		self.__value_type_at = self.__value_types.index(value_type)
		self.__value = value

	def Get[T](self, value_type: type[T]) -> Annotated[T, Embed.immutable]:
		"""値を取得

		Args:
			value_type: 値の型
		Returns:
			値 @immutable
		Raises:
			IncompatibleConvertion: 取得する型と実体の型が不一致
		"""
		if self.__value is None or self.__value_types[self.__value_type_at] != value_type:
			raise Errors.IncompatibleConvertion(self.__value_types[self.__value_type_at], value_type)

		return self.__value
