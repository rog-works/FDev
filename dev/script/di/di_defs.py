from types import MethodType
from typing import Any, TypeAlias

from UE5.CoreUObject.UObject.Object import UObject

from compatible.test.mock.assets import MockAssets
from FDev.Main.Core.Asset.Assets import Assets
from FDev.Main.Core.Asset.AssetStorage import IAssetStorage, IMasterStorage
from FDev.Main.Core.Asset.AssetStorageImpl import AssetStorageImpl, MasterStorageImpl
from FDev.Main.Core.Reflection.ClassDSN import ClassDSN

Symbol = type[UObject]
Injector = type[UObject] | MethodType
SymbolMap: TypeAlias = dict[Symbol, Injector]


def to_dsns(symbol: Symbol, injector: Injector) -> tuple[str, str]:
	"""DSNに変換

	Args:
		symbol: シンボル
		injector: 注入元(クラス/関数)
	Returns:
		(DSN(シンボル), DSN(注入元))
	"""
	symbol_dsn = ClassDSN.type_of(symbol).dsn
	if isinstance(injector, type):
		injector_dsn = ClassDSN.type_of(injector).dsn
		return symbol_dsn, injector_dsn
	else:
		assert isinstance(injector.__self__, type) and issubclass(injector.__self__, UObject)
		injector_dsn = ClassDSN.method_of(injector.__self__, injector).dsn
		return symbol_dsn, injector_dsn


def export() -> list[dict[str, Any]]:
	definitions: tuple[SymbolMap, SymbolMap, SymbolMap, SymbolMap] = (
		# Game
		{
			## Asset
			Assets: Assets,
			IAssetStorage: AssetStorageImpl,
			IMasterStorage: MasterStorageImpl,
		},
		# World
		{
		},
		# Player
		{
		},
		# Frontend
		{
		},
	)
	symbols_app: SymbolMap = {
		**definitions[0],
		**definitions[1],
		**definitions[2],
		**definitions[3],
	}
	symbols_test: SymbolMap = {
		**symbols_app,
		# Game/Asset
		Assets: MockAssets,
	}
	symbols = list(symbols_app.keys())
	stack_in_symbol_indexs = [
		[symbols.index(symbol) for symbol in definitions[0].keys()],
		[symbols.index(symbol) for symbol in definitions[1].keys()],
		[symbols.index(symbol) for symbol in definitions[2].keys()],
		[symbols.index(symbol) for symbol in definitions[3].keys()],
	]
	return [
		{
			'tag': 'app',
			'symbols': [to_dsns(symbol, injector) for symbol, injector in symbols_app.items()],
			'stack': stack_in_symbol_indexs,
		},
		{
			'tag': 'test',
			'symbols': [to_dsns(symbol, injector) for symbol, injector in symbols_test.items()],
			'stack': stack_in_symbol_indexs,
		},
	]
