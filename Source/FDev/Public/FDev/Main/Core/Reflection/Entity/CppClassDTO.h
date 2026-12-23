// @tranp.meta: {"version":"0.9.26","module":{"hash":"47ddd49c2f8510a1ac4e482523393039","path":"FDev.Main.Core.Reflection.Entity.CppClassDTO"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "UObject/ObjectMacros.h"
#include "FDev/Main/Core/Lang/Convertion.h"
#include "FDev/Main/Core/Reflection/Entity/ICppClass.h"
#include "CppClassDTO.generated.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/ood.h"
/**
 * C++クラスDTO
 * @note
 * ```
 * ### 留意事項
 * * データ転送が主目的。主にリフレクションの引数としての利用を想定
 * * インスタンスを保持したり、実体以外の情報を得ようとすることは禁止
 * ```
 */
USTRUCT()
struct FDEV_API FFDevCppClassDTO {
	GENERATED_BODY()
	private: TWeakPtr<FDevICppClass, ESPMode::NotThreadSafe> p__weak_entity;
	public:
	/**
	 * インスタンスを生成
	 */
	FFDevCppClassDTO() : p__weak_entity() {
		// XXX TWeakPtrはnullptrと比較できないため、Unbound初期化で代用
	}
	public:
	/**
	 *
	 * @return シリアライズ表現
	 */
	FString ToString() const {
		return FString::Printf(TEXT("<CppClassDTO: %s>"), *FDevsafe_shared((this->p__weak_entity).Pin())->ToString());
	}
	public:
	/**
	 * インスタンスを生成
	 * @param entity 実体
	 */
	static FFDevCppClassDTO wrap(TSharedPtr<FDevICppClass, ESPMode::NotThreadSafe> entity) {
		FFDevCppClassDTO instance{};
		instance.p__weak_entity = entity;
		return instance;
	}
	public:
	/**
	 *
	 * @return True = 有効
	 */
	bool available() const {
		return this->p__weak_entity.IsValid();
	}
	public:
	/**
	 *
	 * @return 有効なアドレス
	 */
	FDevICppClass* safe_addr() const {
		return (FDevsafe_shared((this->p__weak_entity).Pin())).Get();
	}
	public:
	/**
	 *
	 * @return 強参照
	 */
	template<typename T>
	TSharedPtr<T, ESPMode::NotThreadSafe> strong_of() const {
		return StaticCastSharedPtr<T>(FDevsafe_shared((this->p__weak_entity).Pin()));
	}
};
