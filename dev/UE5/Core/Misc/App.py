# @see Engine/Source/Runtime/Core/Public/Misc/App.h

from FDev.Main.Const.ProjectConst import ProjectConst
from tranp.app.compatible.python.embed import Embed


@Embed.alias('F', prefix=True)
class App:
	"""アプリケーション"""

	@classmethod
	def GetProjectName(cls) -> str:
		"""プロジェクト名を取得

		Returns:
			プロジェクト名 ※1
		Note:
			```
			* XXX クラスロードで使用されるため使用頻度が高く、ディレクトリーの探索コストが割に合わないので直入力とする
			* ※1: 実際の返却型はTCHAR*であり、そのままFStringとしては扱えない点に注意
		"""
		return ProjectConst.Name
