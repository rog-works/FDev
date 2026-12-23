// @tranp.meta: {"version":"0.9.26","module":{"hash":"8639162e33bd14555e2aa9ef651401fb","path":"FDev.Main.Core.Reflection.Reflection.Impl.ReflectionMap"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Lang/Json/JsonEntry.h"
#include "FDev/Main/Core/Lang/String.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionScalar.h"
#include "FDev/Main/Core/Reflection/Reflection/IReflection.h"
#include "FDev/Main/Core/Reflection/Reflection/Reflection.h"
#include "FDev/Main/Core/Core.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "compatible/lang/error.h"
/**
 * リフレクション(連想配列)
 */
class FDevReflectionMap : public FDevReflection {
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
	 * @note
	 * ```
	 * String型のキー: シンボル名/インデックス ※留意事項
	 * それ以外: インデックス
	 * ### 留意事項
	 * * FIXME String型のキーの場合に数字を指定した場合、期待した結果にならない。しかし、それは数値型のキーにすれば良い。と言う仕切りで一旦不安全性は許容
	 * ```
	 */
	bool has_key(const FString& name) override {
		if (this->atom().under_at(FDevAtom::Contexts::Unders, FDevAtom::Keys::KeyAt).scalar() != EFDevScalars::String) {
			int index = FCString::Atoi(*name);
			return index >= 0 && index < this->length();
		}
		if (String::is_number(name)) {
			int index = FCString::Atoi(*name);
			return index >= 0 && index < this->length();
		}
		for (auto i = 0; i < this->length(); i += 1) {
			if (this->key_at(i) == name) {
				return true;
			}
		}
		return false;
	}
	public:
	/**
	 * 配下要素のシンボル名を取得
	 * @param index インデックス
	 * @return シンボル名
	 */
	FString key_at(int index) override {
		if (this->atom().under_at(FDevAtom::Contexts::Unders, FDevAtom::Keys::KeyAt).scalar() == EFDevScalars::String) {
			return StaticCastSharedPtr<FDevReflectionScalar>(this->under_key_at(index))->get_string();
		} else {
			return LexToString(index);
		}
	}
	public:
	/**
	 * 配下要素のリフレクションを生成
	 * @param name シンボル名
	 * @return リフレクション
	 * @note @see has_key
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under_of(const FString& name) override {
		if (this->atom().under_at(FDevAtom::Contexts::Unders, FDevAtom::Keys::KeyAt).scalar() != EFDevScalars::String) {
			return this->under_at(FCString::Atoi(*name));
		}
		if (String::is_number(name)) {
			return this->under_at(FCString::Atoi(*name));
		}
		for (auto i = 0; i < this->length(); i += 1) {
			if (this->key_at(i) == name) {
				return this->under_at(i);
			}
		}
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::Never]: %s, %s, %s"), TEXT("FDevReflectionMap::under_of"), *(*this).ToString(), *name));
	}
	public:
	/**
	 * 指定位置の配下要素のリフレクションを生成
	 * @param index インデックス
	 * @return リフレクション
	 * @note
	 * ```
	 * * FIXME TMapの仕様上、キーの並びは不定。故に期待する並びと異なる可能性がある
	 * * FIXME インデックス指定の場合、対応するキーが何であるかは、呼び出し側で考慮する必要がある点に注意
	 * ```
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under_at(int index) override {
		return FDevReflection::factory()->new_element((this), this->atom().under_at(FDevAtom::Contexts::Unders, FDevAtom::Keys::ValueAt), index);
	}
	public:
	/**
	 * 全ての配下要素のリフレクションを生成
	 * @param name シンボル名
	 * @return リフレクションリスト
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
	// region 属性参照/キー・エントリー
	public:
	/**
	 * キーのリフレクションを生成
	 * @param index インデックス
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under_key_at(int index) {
		return FDevReflection::factory()->new_key((this), this->atom().under_at(FDevAtom::Contexts::Unders, FDevAtom::Keys::KeyAt), index);
	}
	public:
	/**
	 * 全てのキーのリフレクションを生成
	 * @return リフレクション
	 */
	TArray<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> under_keys() {
		return [&]() -> TArray<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> {
			TArray<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> l_ret;
			for (auto i = 0; i < this->length(); i++) {
				l_ret.Add(this->under_key_at(i));
			}
			return l_ret;
		}();
	}
	public:
	/**
	 * 全てのエントリーのリフレクションを生成
	 * @return リフレクション
	 */
	TMap<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>, TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> under_entries() {
		return [&]() -> TMap<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>, TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> {
			TMap<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>, TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> l_ret;
			for (auto i = 0; i < this->length(); i++) {
				l_ret.Add(this->under_key_at(i), this->under_at(i));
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
	 * @note XXX String型のキーを必須要件とする。それ以外の型も対応出来なくはないが、出力形式が一般的なJSONの書式から外れ、必要以上に複雑になるため
	 */
	TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> to_json() override {
		if (this->atom().under_at(FDevAtom::Contexts::Unders, FDevAtom::Keys::KeyAt).scalar() != EFDevScalars::String) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionMap::to_json"), *(*this).ToString()));
		}
		TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> dump = FFDevJson::new_object();
		FFDevJson json{(dump).Get()};
		for (auto i = 0; i < this->length(); i += 1) {
			TSharedPtr<FDevReflectionScalar, ESPMode::NotThreadSafe> key = StaticCastSharedPtr<FDevReflectionScalar>(this->under_key_at(i));
			TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> value = this->under_at(i);
			json.apply_of(key->get_string(), value->to_json());
		}
		return dump;
	}
	public:
	/**
	 * JSONデシリアライズ
	 * @param json JSON
	 * @note XXX @see _to_json_impl
	 */
	void from_json(FFDevJson json) override {
		if (this->atom().under_at(FDevAtom::Contexts::Unders, FDevAtom::Keys::KeyAt).scalar() != EFDevScalars::String) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionMap::from_json"), *(*this).ToString()));
		}
		this->atom().clear_elements(this->entity_at());
		for (auto index = 0; index < json.length(); index += 1) {
			// XXX Mapのtype_explainはキー名の補完に利用
			int add_index = this->atom().add_element(this->entity_at(), json.key_at(index));
			TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> value = this->under_at(add_index);
			value->from_json(json.at(index));
		}
	}
	//endregion
};
