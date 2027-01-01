import os
from collections.abc import Callable
from typing import override

from tranp.app.compatible.cpp.cvar import CP
from UE5.Core.Misc.Paths import Paths
from UE5.Core.UObject.NameTypes import Name
from UE5.CoreUObject.UObject.Object import NewObject, Package, UObject
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS

from compatible.lang.error import Errors
from FDev.Main.Const.PackageConst import PackageConst
from FDev.Main.Core.Asset.AssetPaths import AssetPaths
from FDev.Main.Core.Asset.Assets import Assets
from FDev.Main.Core.Lang.Json.Json import Json


@UCLASS()
class MockAssets(Assets):
	aborted_not_found: bool
	__content_dir: str
	__factories: dict[type[UObject], Callable[[str], CP[UObject]]]

	def __init__(self) -> None:
		super().__init__()
		self.aborted_not_found = True
		self.__content_dir = Paths.ProjectContentDir()
		self.__factories = {}

	@override
	def asset_of[T_Obj: UObject](self, asset_type: type[T_Obj], path: str, cache: bool = True) -> CP[T_Obj]:
		if self.aborted_not_found:
			self.assert_exists(path)

		if asset_type in self.__factories:
			return self.__factories[asset_type](path).down(asset_type)

		return self.default_factory(asset_type, path)

	@override
	def master_of(self, path: str, cache: bool = True) -> Json:
		return super().master_of(path, cache)

	def assert_exists(self, path: str) -> None:
		# CI環境で外部リソースの存在を確認する方法が無いため、検証は行わない方針とする
		if path.startswith('/') and not path.startswith(PackageConst.Game):
			return

		filepath = os.path.join(self.__content_dir, f'{path}.uasset')
		if not os.path.exists(filepath):
			raise Errors.NotFound(path, filepath)

	def default_factory[T_Obj: UObject](self, asset_type: type[T_Obj], path: str) -> CP[T_Obj]:
		return NewObject(asset_type, Package.from_asset_path(path), asset_type.StaticClass(), Name(AssetPaths.pick_name(path)))

	def make_factory(self, asset_type: type[UObject]) -> Callable[[str], CP[UObject]]:
		return lambda path: self.default_factory(asset_type, path)

	def bind_factory(self, asset_type: type[UObject], factory: Callable[[str], CP[UObject]]) -> None:
		self.__factories[asset_type] = factory
