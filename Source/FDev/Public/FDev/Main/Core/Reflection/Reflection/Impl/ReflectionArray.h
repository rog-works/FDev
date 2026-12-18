// @tranp.meta: {"version":"0.9.25","module":{"hash":"b97baa29f03c63a5d07b73cdbc083213","path":"FDev.Main.Core.Reflection.Reflection.Impl.ReflectionArray"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Lang/Json/JsonEntry.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Reflection/IReflection.h"
#include "FDev/Main/Core/Reflection/Reflection/Reflection.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
/**
 * リフレクション(リスト)
 */
class FDevReflectionArray : public FDevReflection {
	using FDevReflection::FDevReflection;
	// region 属性参照
	public:
	/**
	 *
	 * @return 配下要素の数
	 */
	int length() override {
		return this->atom().count_of_elements(this->entity_at());
	}
	public:
	/**
	 * 指定のシンボル名が存在するか判定
	 * @param name シンボル名
	 * @return True = 存在
	 */
	bool has_key(const FString& name) override {
		int index = FCString::Atoi(*name);
		return index >= 0 && index < this->length();
	}
	public:
	/**
	 * 配下要素のシンボル名を取得
	 * @param index インデックス
	 * @return シンボル名
	 */
	FString key_at(int index) override {
		return LexToString(index);
	}
	public:
	/**
	 * 配下要素のリフレクションを生成
	 * @param name シンボル名
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under_of(const FString& name) override {
		return FDevReflection::factory()->new_element((this), this->atom().under_at(FDevAtom::Contexts::Unders, FDevAtom::Keys::ValueAt), FCString::Atoi(*name));
	}
	public:
	/**
	 * 指定位置の配下要素のリフレクションを生成
	 * @param index インデックス
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under_at(int index) override {
		return FDevReflection::factory()->new_element((this), this->atom().under_at(FDevAtom::Contexts::Unders, FDevAtom::Keys::ValueAt), index);
	}
	public:
	/**
	 * 全ての配下要素のリフレクションを生成
	 * @param name シンボル名
	 * @return リフレクション
	 */
	TArray<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> unders() override {
		return [&]() -> TArray<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> {
			TArray<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> l_ret;
			for (auto i = 0; i < this->length(); i++) {
				l_ret.Add(this->under_at(i));
			}
			return l_ret;
		}();
	}
	// endregion
	// region シリアライズ
	public:
	/**
	 * JSONシリアライズ
	 * @return JSONエントリー
	 */
	TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> to_json() override {
		TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> dump = FFDevJson::new_array();
		FFDevJson json{(dump).Get()};
		for (auto index = 0; index < this->length(); index += 1) {
			json.apply_at(index, this->under_at(index)->to_json());
		}
		return dump;
	}
	public:
	/**
	 * JSONデシリアライズ
	 * @param json JSON
	 */
	void from_json(FFDevJson json) override {
		this->atom().clear_elements(this->entity_at());
		for (auto& json_under : json.entries()) {
			// XXX Arrayのadd_explainは現状利用目的が無いため空文字を指定
			int add_index = this->atom().add_element(this->entity_at(), "");
			this->under_at(add_index)->from_json(json_under);
		}
	}
	//endregion
};
