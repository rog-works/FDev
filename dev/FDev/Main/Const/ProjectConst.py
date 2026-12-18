from typing import ClassVar


class ProjectConst:
	"""アプリケーション定数

	Attributes:
		Name: プロジェクト名
		BoundaryPackage: 境界パッケージパスリスト @see FDev.Main.Core.Reflection.TypeInspector.boundary_packages
	"""
	Name: ClassVar = 'FDev'
	BoundaryPackages: ClassVar = [
		'/Script/FDev',
	]


class PackageConst:
	"""パッケージ定数

	Attributes:
		Script: C++パッケージの接頭辞
		Game: アセットパッケージの接頭辞
		App: アプリケーションのルートモジュールパス
		AppMain: アプリケーションのGameモジュールパス
	"""
	Script: ClassVar = '/Script'
	Game: ClassVar = '/Game'
	App: ClassVar = 'FDev'
	AppMain: ClassVar = 'FDev.Main'
