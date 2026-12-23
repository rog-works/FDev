
from typing import ClassVar


class FDevConst:
	"""FDev用定数

	Attributes:
		FDevRoot: FDevのルートモジュールパス
		FDevMain: FDevのメインモジュールパス
		FDevScript: FDevのC++アセットパッケージパス
	"""
	FDevRoot: ClassVar = 'FDev'
	FDevMain: ClassVar = 'FDev.Main'
	FDevScript: ClassVar = '/Script/FDev'
