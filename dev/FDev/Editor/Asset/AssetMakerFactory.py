from enum import Enum

from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.Object import UClass, UObject
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS, UFUNCTION, BlueprintCallable, DefaultToSelf

from FDev.Editor.Asset.AssetMaker import AssetMaker
from FDev.Editor.Asset.Impl.MFAssetMaker import MFAssetMaker
from FDev.Editor.Asset.Impl.MIAssetMaker import MIAssetMaker
from FDev.Editor.Asset.Impl.ParametersAssetMaker import ParametersAssetMaker
from FDev.Main.Core.Lang.DI.DIProvider import DIProvider
from FDev.Main.Core.Lang.DI.Locator import Locator


@Embed.python
class MakerTags(Enum):
	"""アセット生成モジュールタグ"""
	MFs = 'mfs'
	MIs = 'mis'
	Parameters = 'parameters'


@Embed.alias('U', prefix=True)
@UCLASS()
class AssetMakerFactory(UObject):
	"""アセット生成モジュールファクトリー"""

	@classmethod
	def create(cls, tag: str, locator: CP[Locator]) -> CP[AssetMaker]:
		"""アセット生成モジュールを生成

		Args:
			tag: モジュールタグ
			locator: ロケーター
		Returns:
			アセット生成モジュール
		"""
		return locator.on.factory(cls.to_uclass(tag)).as_a(AssetMaker)

	@classmethod
	@UFUNCTION(BlueprintCallable, meta=[DefaultToSelf('outer')])
	def from_class(cls, uclass: CP[UClass], outer: CP[UObject]) -> CP[AssetMaker]:
		"""アセット生成モジュールを生成

		Args:
			uclass: クラスの型情報
			outer: 管理オブジェクト
		Returns:
			アセット生成モジュール
		"""
		return cls.new_locator(outer).on.factory(uclass).as_a(AssetMaker)

	@classmethod
	def new_locator(cls, outer: CP[UObject]) -> CP[Locator]:
		"""Args: outer: 管理オブジェクト Returns: ロケーター"""
		return DIProvider.new_di_default(outer)

	@classmethod
	def to_uclass(cls, tag: str) -> CP[UClass]:
		"""モジュールタグからクラスの型情報を解決

		Args:
			tag: モジュールタグ
		Returns:
			クラスの型情報
		"""
		to_uclasses = Embed.static(cls.to_uclass).decl(lambda: {
			MakerTags.MFs.value: MFAssetMaker.StaticClass(),
			MakerTags.MIs.value: MIAssetMaker.StaticClass(),
			MakerTags.Parameters.value: ParametersAssetMaker.StaticClass(),
		})
		return to_uclasses[tag]
