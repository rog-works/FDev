from tranp.app.compatible.cpp.classes import int64, uint8, void
from tranp.app.compatible.cpp.convertion import immutable_const_cast
from tranp.app.compatible.cpp.cvar import CP
from UE5.Core.Misc.Crc import Crc
from UE5.Core.Serialization.BufferArchive import BufferArchive


class CRCHash:
	"""ハッシュ(CRC32)"""

	__buffer: BufferArchive

	def __init__(self) -> None:
		"""インスタンスを生成"""
		self.__buffer = BufferArchive()

	def add_bool(self, value: bool) -> None:
		"""書き込み(bool) Args: value: 値"""
		BufferArchive.write(self.__buffer, value)

	def add_byte(self, value: uint8) -> None:
		"""書き込み(byte) Args: value: 値"""
		BufferArchive.write(self.__buffer, value)

	def add_int(self, value: int) -> None:
		"""書き込み(int) Args: value: 値"""
		BufferArchive.write(self.__buffer, value)

	def add_int64(self, value: int64) -> None:
		"""書き込み(int64) Args: value: 値"""
		BufferArchive.write(self.__buffer, value)

	def add_float(self, value: float) -> None:
		"""書き込み(float) Args: value: 値"""
		BufferArchive.write(self.__buffer, value)

	def add_string(self, value: str) -> None:
		"""書き込み(str) Args: value: 値"""
		BufferArchive.write(self.__buffer, immutable_const_cast(str, value))

	def add_addr(self, value: CP[void]) -> None:
		"""書き込み(アドレス) Args: value: 値"""
		self.add_int64(int64(value.to_addr_id()))

	def to_crc(self) -> int:
		"""Returns: CRC32"""
		return Crc.MemCrc32(self.__buffer.GetData(), self.__buffer.Num())
