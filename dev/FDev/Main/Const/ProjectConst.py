from typing import ClassVar


class ProjectConst:
	"""プロジェクト定数

	Attributes:
		AppRoot: アプリケーションのルートモジュールパス
		AppMain: アプリケーションのメインモジュールパス
	"""
	AppRoot: ClassVar = 'App'
	AppMain: ClassVar = 'App.Main'
