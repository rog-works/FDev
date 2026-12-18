# @see Engine/Source/Runtime/Core/Public/Misc/App.h

from os import path as os_path
from typing import ClassVar

from tranp.app.compatible.python.embed import Embed

from compatible.helper.env.directories import project_dir


@Embed.alias('F', prefix=True)
class App:
	"""アプリケーション"""

	__ProjectName: ClassVar = ''

	@classmethod
	def GetProjectName(cls) -> str:
		"""プロジェクト名を取得

		Returns:
			プロジェクト名 ※実際の返却型はTCHAR*であり、そのままFStringとしては扱えない点に注意
		"""
		if len(cls.__ProjectName) == 0:
			cls.__ProjectName = os_path.basename(project_dir())

		return cls.__ProjectName
