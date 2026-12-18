from typing import Annotated, override

from tranp.app.compatible.cpp.classes import double, int64, uint8
from tranp.app.compatible.cpp.convertion import immutable_const_cast
from tranp.app.compatible.cpp.cvar import CP, CSP
from tranp.app.compatible.python.embed import Embed
from UE5.Core.UObject.NameTypes import Name, Text

from compatible.lang.error import Errors
from FDev.Main.Const.TypeConst import Scalars
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Lang.Json.JsonEntry import JsonEntry
from FDev.Main.Core.Reflection.CRCHash import CRCHash
from FDev.Main.Core.Reflection.Reflection.Reflection import Reflection


class ReflectionScalar(Reflection):
	"""リフレクション(スカラー)"""

	# region シリアライズ

	@override
	def to_json(self) -> CSP[JsonEntry]:
		"""JSONシリアライズ

		Returns:
			JSONエントリー
		"""
		dump = Json.new_object()
		json = Json(dump.addr)
		if self.scalar == Scalars.Boolean:
			json.set_value(self.get_bool())
		elif self.scalar == Scalars.Byte:
			json.set_value(self.get_byte())
		elif self.scalar == Scalars.Integer:
			json.set_value(self.get_int())
		elif self.scalar == Scalars.Int64:
			json.set_value(int(self.get_int64()))
		elif self.scalar == Scalars.Float:
			json.set_value(self.get_float())
		elif self.scalar == Scalars.Double:
			json.set_value(float(self.get_double()))
		elif self.scalar == Scalars.String:
			json.set_value(self.get_string())
		elif self.scalar == Scalars.Name:
			json.set_value(self.get_name().ToString())
		elif self.scalar == Scalars.Text:
			json.set_value(self.get_text().ToString())

		return dump

	@override
	def from_json(self, json: Json) -> None:
		"""JSONデシリアライズ

		Args:
			json: JSON
		"""
		if self.scalar == Scalars.Boolean:
			self.set_bool(json.as_bool)
		elif self.scalar == Scalars.Byte:
			self.set_byte(uint8(json.as_int))
		elif self.scalar == Scalars.Integer:
			self.set_int(json.as_int)
		elif self.scalar == Scalars.Int64:
			self.set_int64(int64(json.as_int))
		elif self.scalar == Scalars.Float:
			self.set_float(json.as_float)
		elif self.scalar == Scalars.Double:
			self.set_double(double(json.as_float))
		elif self.scalar == Scalars.String:
			self.set_string(json.as_string)
		elif self.scalar == Scalars.Name:
			self.set_name(Name(json.as_string))
		elif self.scalar == Scalars.Text:
			self.set_text(Text.FromString(json.as_string))

	@override
	def to_crc(self) -> int:
		"""Returns: ハッシュ値(CRC32)"""
		writer = CRCHash()
		if self.scalar == Scalars.Boolean:
			writer.add_bool(self.get_bool())
		elif self.scalar == Scalars.Byte:
			writer.add_byte(uint8(self.get_byte()))
		elif self.scalar == Scalars.Integer:
			writer.add_int(self.get_int())
		elif self.scalar == Scalars.Int64:
			writer.add_int(self.get_int64())
		elif self.scalar == Scalars.Float:
			writer.add_float(self.get_float())
		elif self.scalar == Scalars.Double:
			writer.add_float(self.get_double())
		elif self.scalar == Scalars.String:
			writer.add_string(self.get_string())
		elif self.scalar == Scalars.Name:
			writer.add_string(self.get_name().ToString())
		elif self.scalar == Scalars.Text:
			writer.add_string(self.get_text().ToString())

		return writer.to_crc()

	# endregion
	# region ゲッター

	@property
	def as_bool(self) -> bool:
		"""Returns: 変換後の値 Note: 通常用途では厳密変換を推奨"""
		return self.operation.to_bool

	@property
	def as_int(self) -> int:
		"""Returns: 変換後の値 Note: 通常用途では厳密変換を推奨"""
		return self.operation.to_int

	@property
	def as_float(self) -> float:
		"""Returns: 変換後の値 Note: 通常用途では厳密変換を推奨"""
		return self.operation.to_float

	@property
	def as_string(self) -> str:
		"""Returns: 変換後の値 Note: 通常用途では厳密変換を推奨"""
		return self.operation.to_string

	def get_bool(self) -> bool:
		"""Returns: 値"""
		if self.scalar != Scalars.Boolean:
			raise Errors.NotAllowed(ReflectionScalar.get_bool, self)

		return self.entity_at.down(bool).raw

	def get_byte(self) -> int:
		"""Returns: 値"""
		if self.scalar != Scalars.Byte:
			raise Errors.NotAllowed(ReflectionScalar.get_byte, self)

		return self.entity_at.down(uint8).raw

	def get_int(self) -> int:
		"""Returns: 値"""
		if self.scalar != Scalars.Integer:
			raise Errors.NotAllowed(ReflectionScalar.get_int, self)

		return self.entity_at.down(int).raw

	def get_int64(self) -> int64:
		"""Returns: 値"""
		if self.scalar != Scalars.Int64:
			raise Errors.NotAllowed(ReflectionScalar.get_int64, self)

		return self.entity_at.down(int64).raw

	def get_float(self) -> float:
		"""Returns: 値"""
		if self.scalar != Scalars.Float:
			raise Errors.NotAllowed(ReflectionScalar.get_float, self)

		return self.entity_at.down(float).raw

	def get_double(self) -> double:
		"""Returns: 値"""
		if self.scalar != Scalars.Double:
			raise Errors.NotAllowed(ReflectionScalar.get_double, self)

		return self.entity_at.down(double).raw

	def get_string(self) -> Annotated[str, Embed.immutable]:
		"""Returns: 値 @immutable"""
		if self.scalar != Scalars.String:
			raise Errors.NotAllowed(ReflectionScalar.get_string, self)

		return self.entity_at.down(str).raw

	def get_name(self) -> Annotated[Name, Embed.immutable]:
		"""Returns: 値 @immutable"""
		if self.scalar != Scalars.Name:
			raise Errors.NotAllowed(ReflectionScalar.get_name, self)

		return self.entity_at.down(Name).raw

	def get_text(self) -> Annotated[Text, Embed.immutable]:
		"""Returns: 値 @immutable"""
		if self.scalar != Scalars.Text:
			raise Errors.NotAllowed(ReflectionScalar.get_text, self)

		return self.entity_at.down(Text).raw

	# endregion
	# region セッター

	def set_bool(self, value: bool) -> None:
		"""Args: value: 値"""
		if self.scalar != Scalars.Boolean:
			raise Errors.NotAllowed(ReflectionScalar.set_bool, self)

		self._assign_unsafe(CP(value))

	def set_byte(self, value: uint8) -> None:
		"""Args: value: 値"""
		if self.scalar != Scalars.Byte:
			raise Errors.NotAllowed(ReflectionScalar.set_byte, self)

		self._assign_unsafe(CP(value))

	def set_int(self, value: int) -> None:
		"""Args: value: 値"""
		if self.scalar != Scalars.Integer:
			raise Errors.NotAllowed(ReflectionScalar.set_int, self)

		self._assign_unsafe(CP(value))

	def set_int64(self, value: int64) -> None:
		"""Args: value: 値"""
		if self.scalar != Scalars.Int64:
			raise Errors.NotAllowed(ReflectionScalar.set_int64, self)

		self._assign_unsafe(CP(value))

	def set_float(self, value: float) -> None:
		"""Args: value: 値"""
		if self.scalar != Scalars.Float:
			raise Errors.NotAllowed(ReflectionScalar.set_float, self)

		self._assign_unsafe(CP(value))

	def set_double(self, value: double) -> None:
		"""Args: value: 値"""
		if self.scalar != Scalars.Double:
			raise Errors.NotAllowed(ReflectionScalar.set_double, self)

		self._assign_unsafe(CP(value))

	def set_string(self, value: str) -> None:
		"""Args: value: 値"""
		if self.scalar != Scalars.String:
			raise Errors.NotAllowed(ReflectionScalar.set_string, self)

		self._assign_unsafe(CP(immutable_const_cast(str, value)))

	def set_name(self, value: Name) -> None:
		"""Args: value: 値"""
		if self.scalar != Scalars.Name:
			raise Errors.NotAllowed(ReflectionScalar.set_name, self)

		self._assign_unsafe(CP(value))

	def set_text(self, value: Text) -> None:
		"""Args: value: 値"""
		if self.scalar != Scalars.Text:
			raise Errors.NotAllowed(ReflectionScalar.set_text, self)

		self._assign_unsafe(CP(value))

	#endregion
