# @see Engine/Source/Runtime/Core/Public/HAL/UnrealMemory.h

from typing import Annotated

from tranp.app.compatible.cpp.classes import void
from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed


@Embed.alias('F', prefix=True)
class Memory:
	"""メモリー関連ユーティリティー"""

	@classmethod
	def Malloc(cls, size: int) -> CP[void]:
		"""メモリー領域を確保

		Args:
			size: 確保するサイズ
		Note:
			Pythonで使用することはないため、実装は不要
		"""
		raise NotImplementedError()

	@classmethod
	def Memzero(cls, entity_at: CP[void], size: int) -> None:
		"""メモリー領域をゼロ埋め

		Args:
			entity_at: メモリーの先頭アドレス
			size: 書き換えサイズ
		Note:
			Pythonで使用することはないため、実装は不要
		"""
		raise NotImplementedError()

	@classmethod
	def Memcpy(cls, dest_at: CP[void], src_at: Annotated[CP[void], Embed.immutable], size: int) -> None:
		"""メモリー領域をゼロ埋め

		Args:
			dest_at: メモリーの先頭アドレス(出力)
			src_at: メモリーの先頭アドレス(入力) @immutable
			size: 書き換えサイズ
		Note:
			Pythonでも使用するが実装は不要なので空で問題ない
		"""
		...

	@classmethod
	def Free(cls, entity_at: CP[void]) -> None:
		"""メモリー領域を開放

		Args:
			entity_at: メモリーの先頭アドレス
		Note:
			Pythonでも使用するが実装は不要なので空で問題ない
		"""
		...
