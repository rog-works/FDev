from typing import ClassVar


class ProjectConst:
	"""プロジェクト定数

	Attributes:
		Name: プロジェクトモジュール名
		AppRoot: アプリケーションのルートモジュールパス
		AppMain: アプリケーションのメインモジュールパス
		BoundaryPackage: 境界パッケージパスリスト @see FDev.Main.Core.Reflection.TypeInspector.boundary_packages
	"""
	Name: ClassVar = 'FDev'
	AppRoot: ClassVar = 'FDev'
	AppMain: ClassVar = 'FDev.Main'
	BoundaryPackages: ClassVar = [
		'/Script/FDev',
	]
