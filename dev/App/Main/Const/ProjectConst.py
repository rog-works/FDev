from typing import ClassVar


class ProjectConst:
	"""アプリケーション定数

	Attributes:
		Name: プロジェクト名
		BoundaryPackage: 境界パッケージパスリスト @see App.Main.Core.Reflection.TypeInspector.boundary_packages
	"""
	Name: ClassVar = 'FDev'
	BoundaryPackages: ClassVar = [
		'/Script/FDev',
	]


class PackageConst:
	"""パッケージ定数

	Attributes:
		Script: C++パッケージの先頭パス
		Game: アセットパッケージの先頭パス
		App: アプリケーションのルートモジュールパス
		AppMain: アプリケーションのGameモジュールパス
	"""
	Script: ClassVar = '/Script'
	Game: ClassVar = '/Game'
	App: ClassVar = 'App'
	AppMain: ClassVar = 'App.Main'
