// @tranp.meta: {"version":"0.9.26","module":{"hash":"e385f6bbd65cd811140fd0db33e5061e","path":"FDev.Main.Core.Reflection.Entity.EntityScalar"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "Misc/TVariant.h"
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Core.h"
// #include "enum.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
// #include "compatible/lang/ood.h"
/**
 * スカラー値を管理する実体プロクシー
 */
class FDevEntityScalar {
	// enum Types
	public:
	/**
	 * 空の値
	 */
	class Empty {

	};
	public: using Value = TVariant<Empty, bool, int, float, FString>;
	public: Value value;
	public:
	/**
	 * インスタンスを生成
	 * @param value 値
	 */
	FDevEntityScalar(FDevEntityScalar::Value value) : value(value) {}
	public:
	/**
	 *
	 * @return シリアライズ表現
	 */
	FString ToString() {
		if (this->value.GetIndex() == 1) {
			return FString::Printf(TEXT("<EntityScalar[bool] %s>"), *FString(this->value.Get<bool>() ? "true" : "false"));
		} else if (this->value.GetIndex() == 2) {
			return FString::Printf(TEXT("<EntityScalar[int] %d>"), this->value.Get<int>());
		} else if (this->value.GetIndex() == 3) {
			return FString::Printf(TEXT("<EntityScalar[float] %f>"), this->value.Get<float>());
		} else if (this->value.GetIndex() == 4) {
			return FString::Printf(TEXT("<EntityScalar[str] \"%s\">"), *this->value.Get<FString>());
		} else {
			return "<EntityScalar[empty]>";
		}
	}
	// class_method p__make_value
	private:
	/**
	 *
	 * @param value_type 値の型, value: 値
	 * @return 値
	 */
	template<typename T>
	static FDevEntityScalar::Value p__make_value(T value) {
		FDevEntityScalar::Value value_{};
		value_.Set<T>(value);
		return value_;
	}
	public:
	/**
	 *
	 * @param value_type 値の型, value: 値
	 * @return インスタンス
	 */
	template<typename T>
	static FDevEntityScalar make(T value) {
		return FDevEntityScalar(FDevEntityScalar::p__make_value<T>(value));
	}
	public:
	/**
	 *
	 * @return インスタンス(空)
	 */
	static FDevEntityScalar make_empty() {
		return FDevEntityScalar(FDevEntityScalar::p__make_value<FDevEntityScalar::Empty>(FDevEntityScalar::Empty()));
	}
	public:
	/**
	 *
	 * @param json JSON
	 * @return インスタンス
	 * @throw IllegalSchema スカラー型以外のJSONを指定
	 */
	static FDevEntityScalar from_json(FFDevJson json) {
		if (json.is_bool()) {
			return FDevEntityScalar::make<bool>(json.as_bool());
		} else if (json.is_int()) {
			return FDevEntityScalar::make<int>(json.as_int());
		} else if (json.is_float()) {
			return FDevEntityScalar::make<float>(json.as_float());
		} else if (json.is_string()) {
			return FDevEntityScalar::make<FString>(json.as_string());
		}
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::IllegalSchema]: %s, %s"), TEXT("FDevEntityScalar::from_json"), *(json).ToString()));
	}
	public:
	/**
	 *
	 * @return 値型の種別
	 */
	EFDevScalars scalar() const {
		static TMap<int, EFDevScalars> scalars = {
			{0, EFDevScalars::NoScalar},
			{1, EFDevScalars::Boolean},
			{2, EFDevScalars::Integer},
			{3, EFDevScalars::Float},
			{4, EFDevScalars::String},
		};
		return scalars[this->value.GetIndex()];
	}
	public:
	/**
	 *
	 * @return 実体の先頭アドレス
	 * @throw NotAllowed Empty型で使用
	 */
	void* entity_at() {
		int index = this->value.GetIndex();
		if (index == 1) {
			return (&(this->value.Get<bool>()));
		} else if (index == 2) {
			return (&(this->value.Get<int>()));
		} else if (index == 3) {
			return (&(this->value.Get<float>()));
		} else if (index == 4) {
			return (&(this->value.Get<FString>()));
		}
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevEntityScalar::entity_at()"), *(*this).ToString()));
	}
};
