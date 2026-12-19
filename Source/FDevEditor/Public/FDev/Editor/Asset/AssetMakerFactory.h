// @tranp.meta: {"version":"0.9.25","module":{"hash":"cc119060e910415bbcdad48dcb426b3e","path":"FDev.Editor.Asset.AssetMakerFactory"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "UObject/ObjectMacros.h"
#include "FDev/Editor/Asset/AssetMaker.h"
#include "FDev/Editor/Asset/Impl/MFAssetMaker.h"
#include "FDev/Editor/Asset/Impl/MIAssetMaker.h"
#include "FDev/Editor/Asset/Impl/ParametersAssetMaker.h"
#include "FDev/Main/Core/Lang/DI/DIProvider.h"
#include "FDev/Main/Core/Lang/DI/Locator.h"
#include "AssetMakerFactory.generated.h"
// #include "enum.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// enum FDevMakerTags
/**
 * アセット生成モジュールファクトリー
 */
UCLASS()
class FDEVEDITOR_API UFDevAssetMakerFactory : public UObject {
	GENERATED_BODY()
	public:
	/**
	 * アセット生成モジュールを生成
	 * @param tag モジュールタグ
	 * @param locator ロケーター
	 * @return アセット生成モジュール
	 */
	static UFDevAssetMaker* create(const FString& tag, UFDevLocator* locator) {
		return CastChecked<UFDevAssetMaker>(locator->factory(UFDevAssetMakerFactory::to_uclass(tag)));
	}
	public:
	/**
	 * アセット生成モジュールを生成
	 * @param uclass クラスの型情報
	 * @param outer 管理オブジェクト
	 * @return アセット生成モジュール
	 */
	UFUNCTION(BlueprintCallable, meta=(DefaultToSelf="outer"))
	static UFDevAssetMaker* from_class(UClass* uclass, UObject* outer) {
		return CastChecked<UFDevAssetMaker>(UFDevAssetMakerFactory::new_locator(outer)->factory(uclass));
	}
	public:
	/**
	 *
	 * @param outer 管理オブジェクト
	 * @return ロケーター
	 */
	static UFDevLocator* new_locator(UObject* outer) {
		return FDevDIProvider::new_di_default(outer);
	}
	public:
	/**
	 * モジュールタグからクラスの型情報を解決
	 * @param tag モジュールタグ
	 * @return クラスの型情報
	 */
	static UClass* to_uclass(const FString& tag) {
		static TMap<FString, UClass*> to_uclasses = {
			{"mfs", UFDevMFAssetMaker::StaticClass()},
			{"mis", UFDevMIAssetMaker::StaticClass()},
			{"parameters", UFDevParametersAssetMaker::StaticClass()},
		};
		return to_uclasses[tag];
	}
};
