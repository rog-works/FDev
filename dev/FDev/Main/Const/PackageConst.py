from typing import ClassVar


class PackageConst:
	"""パッケージ定数

	Attributes:
		Script: C++アセットパッケージの接頭辞
		Game: アセットパッケージの接頭辞
	"""
	Script: ClassVar = '/Script'
	Game: ClassVar = '/Game'
