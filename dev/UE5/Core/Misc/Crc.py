# @see Engine/Source/Runtime/Core/Public/Misc/Crc.h

from binascii import crc32
from typing import Annotated, Any

from tranp.app.compatible.cpp.classes import uint32
from tranp.app.compatible.python.embed import Embed


@Embed.alias('F', prefix=True)
class Crc:
	"""CRCモジュール"""

	@classmethod
	def MemCrc32(cls, buff: Annotated[list[Any], Embed.immutable], size: int, seed: int = 0) -> uint32:
		"""ハッシュ値(CRC32)を算出

		Args:
			buff: バイト配列 @immutable ※C++ではCPConst[void]
			size: サイズ
			seed: シード値 (default = 0)
		Returns:
			ハッシュ値(CRC32)
		Note:
			```
			### 注意点
			* 高速比較が可能である反面、競合耐性が低い点に注意
			### バイト配列の変換に関して
			* 文字列からバイト配列に生成する方法は汎用性が高い反面、非常に変換効率が悪いため非推奨
			* なるべくバイト配列から生成する方法を推奨 @see #Examples
			```
		Examples:
			```python
			# Bad
			json_str = Json.parse('[1, 2]').on.ToString()
			Crc.MemCrc32(cast(CP[uint8], json_str.encode()), len(json_str))
			# Good
			writer = BufferArchive()
			BufferArchive.writer(writer, 1)
			BufferArchive.writer(writer, 2)
			Crc.MemCrc32(writer.GetData(), writer.Num())
			```
		"""
		value = crc32(''.join([str(row) for row in buff]).encode(), seed)
		return uint32(value & 0xffffffff)
