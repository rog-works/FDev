// @tranp.meta: {"version":"0.9.25","module":{"hash":"dd2cc8c60f0f3e7bf193c5b659d84ea4","path":"FDev.Editor.Asset.Impl.ParametersAssetMaker"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "AssetToolsModule.h"
#include "Misc/Guid.h"
#include "UObject/Object.h"
#include "UObject/ObjectMacros.h"
#include "Factories/MaterialParameterCollectionFactoryNew.h"
#include "Materials/MaterialParameterCollection.h"
#include "FDev/Editor/Asset/AssetMaker.h"
#include "FDev/Main/Core/Asset/AssetPaths.h"
#include "ParametersAssetMaker.generated.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/const/const_asset.h"
// #include "compatible/const/const_material.h"
/**
 * アセット生成モジュール(マテリアルパラメーターコレクション)
 */
UCLASS(BlueprintType)
class FDEVEDITOR_API UFDevParametersAssetMaker : public UFDevAssetMaker {
	GENERATED_BODY()
	private: inline static FString p__uid = "253A1231083D46B495AE4FBC8B46B7AF";
	public:
	/**
	 * アセットパスに変換
	 * @param src ソースパス
	 * @return アセットパス
	 */
	FString to_asset_path(const FString& src) override {
		return FDevAssetPaths::to_path("material/const", "parameters");
	}
	public:
	/**
	 *
	 * @return 全アセットのソースパスリスト
	 */
	TArray<FString> all_srcs() override {
		return {"parameters"};
	}
	public:
	/**
	 * アセットを解決
	 * @param asset_path アセットパス
	 * @return アセット
	 */
	UObject* resolve_asset(const FString& asset_path) override {
		return this->assets()->asset_of<UMaterialParameterCollection>(asset_path);
	}
	public:
	/**
	 * アセットの更新をスキップするか判定
	 * @param asset アセット
	 * @return True = スキップ
	 */
	bool skip_update(UObject* asset) override {
		return this->fetch_hash(asset) == "parameters";
	}
	public:
	/**
	 * アセットを生成(実装)
	 * @param package パッケージ
	 * @param asset_path アセットパス
	 * @return アセット
	 */
	UObject* new_asset_impl(UPackage* package, const FString& asset_path) override {
		FString name = FDevAssetPaths::pick_name(asset_path);
		UMaterialParameterCollectionFactoryNew* factory = NewObject<UMaterialParameterCollectionFactoryNew>(package);
		return FAssetToolsModule::GetModule().Get().CreateAsset(name, FDevAssetPaths::to_ue_save_dir(asset_path), UMaterialParameterCollection::StaticClass(), factory);
	}
	public:
	/**
	 * アセットをビルド(実装)
	 * @param asset アセット
	 */
	void build_asset_impl(UObject* asset) override {
		UMaterialParameterCollection* parameters = static_cast<UMaterialParameterCollection*>(asset);
		parameters->ScalarParameters.Empty();
		FCollectionScalarParameter param{};
		LexFromString(param.Id, (*UFDevParametersAssetMaker::p__uid));
		param.ParameterName = "DPIScale";
		param.DefaultValue = 0.6666f;
		parameters->ScalarParameters.Add(param);
		this->apply_hash(asset, "parameters");
	}
};
