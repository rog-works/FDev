// @tranp.meta: {"version":"0.9.26","module":{"hash":"8ac6ab84c0b3c8d32d4ec0e771b430ea","path":"FDev.Main.Core.Reflection.Reflection.Impl.ReflectionTypeVar"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Lang/Json/JsonEntry.h"
#include "FDev/Main/Core/Reflection/ClassDSN.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionFunction.h"
#include "FDev/Main/Core/Reflection/Reflection/Reflection.h"
#include "FDev/Main/Core/Core.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "compatible/lang/error.h"
/**
 * リフレクション(タイプ変数)
 */
class FDevReflectionTypeVar : public FDevReflection {
	using FDevReflection::FDevReflection;
	// region 実体参照
	public:
	/**
	 *
	 * @return クラスの型情報
	 */
	UClass* uclass() {
		return static_cast<UClass*>(this->entity_at());
	}
	// endregion
	// region シリアライズ
	public:
	/**
	 * JSONシリアライズ
	 * @return JSONエントリー
	 */
	TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> to_json() override {
		return FFDevJson::new_string(FDevClassDSN::from_type(this->uclass()).dsn);
	}
	public:
	/**
	 * JSONデシリアライズ
	 * @param json JSON
	 */
	void from_json(FFDevJson json) override {
		UClass* uclass = FDevClassDSN::from_dsn(json.as_string()).resolve_class();
		this->p_assign_unsafe(uclass);
	}
	// endregion
	// region 関数コール
	public:
	/**
	 * メソッドのリフレクションを生成
	 * @param name メソッド名
	 * @return リフレクション(関数/スタティックメソッド)
	 * @throw NotAllowed ルート要素以外で使用 ※静的に取得する用途に限定
	 */
	TSharedPtr<FDevReflectionFunction, ESPMode::NotThreadSafe> invocation(const FString& name) {
		if (!this->is_root()) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s, %s"), TEXT("FDevReflectionTypeVar::invocation"), *(*this).ToString(), *name));
		}
		return StaticCastSharedPtr<FDevReflectionFunction>(FDevReflection::factory()->new_static_method(this->atom().method_of(name)));
	}
	// endregion
};
