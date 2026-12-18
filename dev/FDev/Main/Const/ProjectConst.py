from typing import ClassVar


class ProjectConst:
	"""プロジェクト定数

	Attributes:
		Name: プロジェクトモジュール名
		AppRoot: アプリケーションのルートモジュールパス
		AppMain: アプリケーションのメインモジュールパス
	"""
	Name: ClassVar = 'FDev'
	AppRoot: ClassVar = 'App'
	AppMain: ClassVar = 'App.Main'
