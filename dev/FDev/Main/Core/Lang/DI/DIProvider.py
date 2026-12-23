from tranp.app.compatible.cpp.cvar import CP, CSP
from UE5.CoreUObject.UObject.Object import UObject

from compatible.const.const_asset import AssetDomains, AssetNames
from FDev.Main.Core.Asset.AssetPaths import AssetPaths
from FDev.Main.Core.Lang.DI.DI import DI
from FDev.Main.Core.Lang.DI.DIStack import DIStack
from FDev.Main.Core.Lang.IO.Files import Files
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Lang.Json.JsonEntry import JsonEntry


class DIProvider:
	"""DIプロバイダー"""

	@classmethod
	def new_di_default(cls, outer: CP[UObject]) -> CP[DI]:
		"""DIを生成

		Args:
			outer: 管理オブジェクト
		Returns:
			DI
		"""
		entry = cls.load_definitions(AssetNames.DI.value)
		return cls.new_di(Json(entry.addr), outer)

	@classmethod
	def new_di(cls, definitions: Json, outer: CP[UObject]) -> CP[DI]:
		"""DIを生成

		Args:
			definitions: DI定義
			outer: 管理オブジェクト
		Returns:
			DI
		"""
		return DI.from_symbols([(entry.at(0).as_string, entry.at(1).as_string) for entry in definitions['symbols'].entries], outer)

	@classmethod
	def new_di_stack(cls, definitions: Json, outer: CP[UObject]) -> CP[DIStack]:
		"""DIスタックを生成

		Args:
			definitions: DI定義
			outer: 管理オブジェクト
		Returns:
			DIスタック
		"""
		return DIStack.from_definitions(definitions, outer)

	@classmethod
	def load_definitions(cls, src: str) -> CSP[JsonEntry]:
		"""DI定義をロード

		Args:
			src: アセットソースパス(ドメイン相対/マスター)
		Returns:
			DI定義
		"""
		content = Files.load(AssetPaths.to_master_filepath(AssetPaths.to_path(AssetDomains.MasterApp.value, src)))
		return Json.parse(content)
