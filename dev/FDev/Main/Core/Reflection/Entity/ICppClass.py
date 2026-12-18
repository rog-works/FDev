from abc import abstractmethod

from tranp.app.compatible.python.embed import Embed
from tranp.app.lang.annotation import duck_typed

from compatible.lang.ood import OOD


class ICppClass:
	"""C++クラス(インターフェイス)"""

	@Embed.allow_override
	def __py_destroy__(self) -> None:
		"""インスタンスを破棄"""
		...

	@abstractmethod
	@Embed.pure
	@duck_typed(OOD.ToString)
	def ToString(self) -> str:
		"""Returns: 文字列表現"""
		...
