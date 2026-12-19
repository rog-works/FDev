from typing import ClassVar, override

from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from UE5.AssetTools.AssetToolsModule import AssetToolsModule
from UE5.Core.Misc.Guid import LexFromString
from UE5.CoreUObject.UObject.Object import NewObject, Package, UObject
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS, BlueprintType
from UE5.Editor.UnrealEd.Factories.MaterialParameterCollectionFactoryNew import MaterialParameterCollectionFactoryNew
from UE5.Engine.Materials.MaterialParameterCollection import CollectionScalarParameter, MaterialParameterCollection

from compatible.const.const_asset import AssetDomains, AssetNames
from compatible.const.const_material import ParametersValues
from FDev.Editor.Asset.AssetMaker import AssetMaker
from FDev.Main.Core.Asset.AssetPaths import AssetPaths


@Embed.alias('U', prefix=True)
@UCLASS(BlueprintType)
class ParametersAssetMaker(AssetMaker):
	"""アセット生成モジュール(マテリアルパラメーターコレクション)

	Attributes:
		__uid: DPIScale用のGuid ※値自体に意味はない
	"""

	__uid: ClassVar = '253A1231083D46B495AE4FBC8B46B7AF'

	@override
	def to_asset_path(self, src: str) -> str:
		"""アセットパスに変換

		Args:
			src: ソースパス
		Returns:
			アセットパス
		"""
		return AssetPaths.to_path(AssetDomains.MaterialConst.value, AssetNames.Parameters.value)

	@override
	def all_srcs(self) -> list[str]:
		"""Returns: 全アセットのソースパスリスト"""
		return [AssetNames.Parameters.value]

	@override
	def resolve_asset(self, asset_path: str) -> CP[UObject]:
		"""アセットを解決

		Args:
			asset_path: アセットパス
		Returns:
			アセット
		"""
		return self.assets.on.asset_of(MaterialParameterCollection, asset_path)

	@override
	def skip_update(self, asset: CP[UObject]) -> bool:
		"""アセットの更新をスキップするか判定

		Args:
			asset: アセット
		Returns:
			True = スキップ
		"""
		return self.fetch_hash(asset) == AssetNames.Parameters.value

	@override
	def new_asset_impl(self, package: CP[Package], asset_path: str) -> CP[UObject]:
		"""アセットを生成(実装)

		Args:
			package: パッケージ
			asset_path: アセットパス
		Returns:
			アセット
		"""
		name = AssetPaths.pick_name(asset_path)
		factory = NewObject(MaterialParameterCollectionFactoryNew, package)
		return AssetToolsModule.GetModule().on.Get().on.CreateAsset(name, AssetPaths.to_ue_save_dir(asset_path), MaterialParameterCollection.StaticClass(), factory)

	@override
	def build_asset_impl(self, asset: CP[UObject]) -> None:
		"""アセットをビルド(実装)

		Args:
			asset: アセット
		"""
		parameters = asset.down(MaterialParameterCollection)
		parameters.on.ScalarParameters.clear()
		param = CollectionScalarParameter()
		LexFromString(param.Id, ParametersAssetMaker.__uid.encode())
		param.ParameterName = ParametersValues.DPIScale.name
		param.DefaultValue = ParametersValues.DPIScale.value
		parameters.on.ScalarParameters.append(param)
		self.apply_hash(asset, AssetNames.Parameters.value)
