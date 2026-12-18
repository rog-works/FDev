from enum import Enum
from typing import TypeAlias

from tranp.app.compatible.cpp.classes import void
from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from UE5.Core.Misc.TVariant import TVariant

from compatible.lang.error import Errors
from compatible.lang.ood import OOD
from FDev.Main.Const.TypeConst import Scalars
from FDev.Main.Core.Lang.Json.Json import Json


class EntityScalar:
	"""スカラー値を管理する実体プロクシー"""

	@Embed.python
	class Types(Enum):
		"""値の種別"""
		Empty = 0
		Boolean = 1
		Integer = 2
		Float = 3
		String = 4

	class Empty:
		"""空の値"""
		...

	Value: TypeAlias = TVariant[Empty, bool, int, float, str]
	value: Value

	def __init__(self, value: 'EntityScalar.Value') -> None:
		"""インスタンスを生成 Args: value: 値"""
		self.value = value

	@Embed.alias(OOD.ToString.__name__)
	def __repr__(self) -> str:
		"""Returns: シリアライズ表現"""
		if self.value.GetIndex() == EntityScalar.Types.Boolean.value:
			return '<EntityScalar[bool] {value}>'.format(value=str('true' if self.value.Get(bool) else 'false'))
		elif self.value.GetIndex() == EntityScalar.Types.Integer.value:
			return '<EntityScalar[int] {value}>'.format(value=self.value.Get(int))
		elif self.value.GetIndex() == EntityScalar.Types.Float.value:
			return '<EntityScalar[float] {value}>'.format(value=self.value.Get(float))
		elif self.value.GetIndex() == EntityScalar.Types.String.value:
			return '<EntityScalar[str] \"{value}\">'.format(value=self.value.Get(str))
		else:
			return '<EntityScalar[empty]>'

	@classmethod
	@Embed.python
	def __make_value[T: (Empty, bool, int, float, str)](cls, value_type: type[T], value: T) -> 'EntityScalar.Value':
		"""Args: value_type: 値の型, value: 値 Returns: 値 @python"""
		value_ = EntityScalar.Value(EntityScalar.Empty, bool, int, float, str)
		value_.Set(value_type, value)
		return value_

	@classmethod
	@Embed.alias(__make_value.__name__)
	def __make_value_cpp[T: (Empty, bool, int, float, str)](cls, value_type: type[T], value: T) -> 'EntityScalar.Value':
		"""Args: value_type: 値の型, value: 値 Returns: 値"""
		value_ = EntityScalar.Value()
		value_.Set(value_type, value)
		return value_

	@classmethod
	def make[T: (bool, int, float, str)](cls, value_type: type[T], value: T) -> 'EntityScalar':
		"""Args: value_type: 値の型, value: 値 Returns: インスタンス"""
		return cls(cls.__make_value(value_type, value))

	@classmethod
	def make_empty(cls) -> 'EntityScalar':
		"""Returns: インスタンス(空)"""
		return cls(cls.__make_value(EntityScalar.Empty, EntityScalar.Empty()))

	@classmethod
	def from_json(cls, json: Json) -> 'EntityScalar':
		""" Args: json: JSON Returns: インスタンス Raises: IllegalSchema: スカラー型以外のJSONを指定"""
		if json.is_bool:
			return cls.make(bool, json.as_bool)
		elif json.is_int:
			return cls.make(int, json.as_int)
		elif json.is_float:
			return cls.make(float, json.as_float)
		elif json.is_string:
			return cls.make(str, json.as_string)

		raise Errors.IllegalSchema(cls.from_json, json)

	@property
	@Embed.pure
	def scalar(self) -> Scalars:
		"""Returns: 値型の種別"""
		scalars = Embed.static(EntityScalar.scalar).decl(lambda: {
			EntityScalar.Types.Empty.value: Scalars.NoScalar,
			EntityScalar.Types.Boolean.value: Scalars.Boolean,
			EntityScalar.Types.Integer.value: Scalars.Integer,
			EntityScalar.Types.Float.value: Scalars.Float,
			EntityScalar.Types.String.value: Scalars.String,
		})
		return scalars[self.value.GetIndex()]

	@property
	def entity_at(self) -> CP[void]:
		"""Returns: 実体の先頭アドレス Raises: NotAllowed: Empty型で使用"""
		index = self.value.GetIndex()
		if index == EntityScalar.Types.Boolean.value:
			return CP(self.value.Get(bool))
		elif index == EntityScalar.Types.Integer.value:
			return CP(self.value.Get(int))
		elif index == EntityScalar.Types.Float.value:
			return CP(self.value.Get(float))
		elif index == EntityScalar.Types.String.value:
			return CP(self.value.Get(str))

		raise Errors.NotAllowed(EntityScalar.entity_at, self)
