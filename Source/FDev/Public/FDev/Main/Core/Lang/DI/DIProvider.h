// @tranp.meta: {"version":"0.9.25","module":{"hash":"a9b9c121e96e1b52bb074ea0ecbe8e8d","path":"FDev.Main.Core.Lang.DI.DIProvider"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "FDev/Main/Core/Asset/AssetPaths.h"
#include "FDev/Main/Core/Lang/DI/DI.h"
#include "FDev/Main/Core/Lang/DI/DIStack.h"
#include "FDev/Main/Core/Lang/IO/Files.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Lang/Json/JsonEntry.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "compatible/const/const_asset.h"
/**
 * DIプロバイダー
 */
class FDevDIProvider {
	public:
	/**
	 * DIを生成
	 * @param outer 管理オブジェクト
	 * @return DI
	 */
	static UFDevDI* new_di_default(UObject* outer) {
		TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> entry = FDevDIProvider::load_definitions("di");
		return FDevDIProvider::new_di(FFDevJson((entry).Get()), outer);
	}
	public:
	/**
	 * DIを生成
	 * @param definitions DI定義
	 * @param outer 管理オブジェクト
	 * @return DI
	 */
	static UFDevDI* new_di(FFDevJson definitions, UObject* outer) {
		return UFDevDI::from_symbols([&]() -> TArray<TTuple<FString, FString>> {
			TArray<TTuple<FString, FString>> l_ret;
			for (auto& entry : definitions["symbols"].entries()) {
				l_ret.Add({entry.at(0).as_string(), entry.at(1).as_string()});
			}
			return l_ret;
		}(), outer);
	}
	public:
	/**
	 * DIスタックを生成
	 * @param definitions DI定義
	 * @param outer 管理オブジェクト
	 * @return DIスタック
	 */
	static UFDevDIStack* new_di_stack(FFDevJson definitions, UObject* outer) {
		return UFDevDIStack::from_definitions(definitions, outer);
	}
	public:
	/**
	 * DI定義をロード
	 * @param src アセットソースパス(ドメイン相対/マスター)
	 * @return DI定義
	 */
	static TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> load_definitions(const FString& src) {
		FString content = FDevFiles::load(FDevAssetPaths::to_master_filepath(FDevAssetPaths::to_path("master/app", src)));
		return FFDevJson::parse(content);
	}
};
