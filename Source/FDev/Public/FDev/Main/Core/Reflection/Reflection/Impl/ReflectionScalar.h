// @tranp.meta: {"version":"0.9.26","module":{"hash":"52c36ffc2ade766c3968f41a84459a4f","path":"FDev.Main.Core.Reflection.Reflection.Impl.ReflectionScalar"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/NameTypes.h"
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Lang/Json/JsonEntry.h"
#include "FDev/Main/Core/Reflection/CRCHash.h"
#include "FDev/Main/Core/Reflection/Reflection/Reflection.h"
#include "FDev/Main/Core/Core.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/convertion.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
/**
 * リフレクション(スカラー)
 */
class FDevReflectionScalar : public FDevReflection {
	using FDevReflection::FDevReflection;
	// region シリアライズ
	public:
	/**
	 * JSONシリアライズ
	 * @return JSONエントリー
	 */
	TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> to_json() override {
		TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> dump = FFDevJson::new_object();
		FFDevJson json{(dump).Get()};
		if (this->scalar() == EFDevScalars::Boolean) {
			json.set_value(this->get_bool());
		} else if (this->scalar() == EFDevScalars::Byte) {
			json.set_value(this->get_byte());
		} else if (this->scalar() == EFDevScalars::Integer) {
			json.set_value(this->get_int());
		} else if (this->scalar() == EFDevScalars::Int64) {
			json.set_value(static_cast<int>(this->get_int64()));
		} else if (this->scalar() == EFDevScalars::Float) {
			json.set_value(this->get_float());
		} else if (this->scalar() == EFDevScalars::Double) {
			json.set_value(static_cast<float>(this->get_double()));
		} else if (this->scalar() == EFDevScalars::String) {
			json.set_value(this->get_string());
		} else if (this->scalar() == EFDevScalars::Name) {
			json.set_value(this->get_name().ToString());
		} else if (this->scalar() == EFDevScalars::Text) {
			json.set_value(this->get_text().ToString());
		}
		return dump;
	}
	public:
	/**
	 * JSONデシリアライズ
	 * @param json JSON
	 */
	void from_json(FFDevJson json) override {
		if (this->scalar() == EFDevScalars::Boolean) {
			this->set_bool(json.as_bool());
		} else if (this->scalar() == EFDevScalars::Byte) {
			this->set_byte(uint8(json.as_int()));
		} else if (this->scalar() == EFDevScalars::Integer) {
			this->set_int(json.as_int());
		} else if (this->scalar() == EFDevScalars::Int64) {
			this->set_int64((int64(json.as_int())));
		} else if (this->scalar() == EFDevScalars::Float) {
			this->set_float(json.as_float());
		} else if (this->scalar() == EFDevScalars::Double) {
			this->set_double((double(json.as_float())));
		} else if (this->scalar() == EFDevScalars::String) {
			this->set_string(json.as_string());
		} else if (this->scalar() == EFDevScalars::Name) {
			this->set_name(FName(json.as_string()));
		} else if (this->scalar() == EFDevScalars::Text) {
			this->set_text(FText::FromString(json.as_string()));
		}
	}
	public:
	/**
	 *
	 * @return ハッシュ値(CRC32)
	 */
	int to_crc() override {
		FDevCRCHash writer{};
		if (this->scalar() == EFDevScalars::Boolean) {
			writer.add_bool(this->get_bool());
		} else if (this->scalar() == EFDevScalars::Byte) {
			writer.add_byte(uint8(this->get_byte()));
		} else if (this->scalar() == EFDevScalars::Integer) {
			writer.add_int(this->get_int());
		} else if (this->scalar() == EFDevScalars::Int64) {
			writer.add_int(this->get_int64());
		} else if (this->scalar() == EFDevScalars::Float) {
			writer.add_float(this->get_float());
		} else if (this->scalar() == EFDevScalars::Double) {
			writer.add_float(this->get_double());
		} else if (this->scalar() == EFDevScalars::String) {
			writer.add_string(this->get_string());
		} else if (this->scalar() == EFDevScalars::Name) {
			writer.add_string(this->get_name().ToString());
		} else if (this->scalar() == EFDevScalars::Text) {
			writer.add_string(this->get_text().ToString());
		}
		return writer.to_crc();
	}
	// endregion
	// region ゲッター
	public:
	/**
	 *
	 * @return 変換後の値
	 * @note 通常用途では厳密変換を推奨
	 */
	bool as_bool() {
		return this->operation().to_bool();
	}
	public:
	/**
	 *
	 * @return 変換後の値
	 * @note 通常用途では厳密変換を推奨
	 */
	int as_int() {
		return this->operation().to_int();
	}
	public:
	/**
	 *
	 * @return 変換後の値
	 * @note 通常用途では厳密変換を推奨
	 */
	float as_float() {
		return this->operation().to_float();
	}
	public:
	/**
	 *
	 * @return 変換後の値
	 * @note 通常用途では厳密変換を推奨
	 */
	FString as_string() {
		return this->operation().to_string();
	}
	public:
	/**
	 *
	 * @return 値
	 */
	bool get_bool() {
		if (this->scalar() != EFDevScalars::Boolean) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::get_bool"), *(*this).ToString()));
		}
		return (*(static_cast<bool*>(this->entity_at())));
	}
	public:
	/**
	 *
	 * @return 値
	 */
	int get_byte() {
		if (this->scalar() != EFDevScalars::Byte) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::get_byte"), *(*this).ToString()));
		}
		return (*(static_cast<uint8*>(this->entity_at())));
	}
	public:
	/**
	 *
	 * @return 値
	 */
	int get_int() {
		if (this->scalar() != EFDevScalars::Integer) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::get_int"), *(*this).ToString()));
		}
		return (*(static_cast<int*>(this->entity_at())));
	}
	public:
	/**
	 *
	 * @return 値
	 */
	int64 get_int64() {
		if (this->scalar() != EFDevScalars::Int64) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::get_int64"), *(*this).ToString()));
		}
		return (*(static_cast<int64*>(this->entity_at())));
	}
	public:
	/**
	 *
	 * @return 値
	 */
	float get_float() {
		if (this->scalar() != EFDevScalars::Float) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::get_float"), *(*this).ToString()));
		}
		return (*(static_cast<float*>(this->entity_at())));
	}
	public:
	/**
	 *
	 * @return 値
	 */
	double get_double() {
		if (this->scalar() != EFDevScalars::Double) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::get_double"), *(*this).ToString()));
		}
		return (*(static_cast<double*>(this->entity_at())));
	}
	public:
	/**
	 *
	 * @return 値 @immutable
	 */
	const FString& get_string() {
		if (this->scalar() != EFDevScalars::String) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::get_string"), *(*this).ToString()));
		}
		return (*(static_cast<FString*>(this->entity_at())));
	}
	public:
	/**
	 *
	 * @return 値 @immutable
	 */
	const FName& get_name() {
		if (this->scalar() != EFDevScalars::Name) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::get_name"), *(*this).ToString()));
		}
		return (*(static_cast<FName*>(this->entity_at())));
	}
	public:
	/**
	 *
	 * @return 値 @immutable
	 */
	const FText& get_text() {
		if (this->scalar() != EFDevScalars::Text) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::get_text"), *(*this).ToString()));
		}
		return (*(static_cast<FText*>(this->entity_at())));
	}
	// endregion
	// region セッター
	public:
	/**
	 *
	 * @param value 値
	 */
	void set_bool(bool value) {
		if (this->scalar() != EFDevScalars::Boolean) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::set_bool"), *(*this).ToString()));
		}
		this->p_assign_unsafe((&(value)));
	}
	public:
	/**
	 *
	 * @param value 値
	 */
	void set_byte(uint8 value) {
		if (this->scalar() != EFDevScalars::Byte) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::set_byte"), *(*this).ToString()));
		}
		this->p_assign_unsafe((&(value)));
	}
	public:
	/**
	 *
	 * @param value 値
	 */
	void set_int(int value) {
		if (this->scalar() != EFDevScalars::Integer) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::set_int"), *(*this).ToString()));
		}
		this->p_assign_unsafe((&(value)));
	}
	public:
	/**
	 *
	 * @param value 値
	 */
	void set_int64(int64 value) {
		if (this->scalar() != EFDevScalars::Int64) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::set_int64"), *(*this).ToString()));
		}
		this->p_assign_unsafe((&(value)));
	}
	public:
	/**
	 *
	 * @param value 値
	 */
	void set_float(float value) {
		if (this->scalar() != EFDevScalars::Float) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::set_float"), *(*this).ToString()));
		}
		this->p_assign_unsafe((&(value)));
	}
	public:
	/**
	 *
	 * @param value 値
	 */
	void set_double(double value) {
		if (this->scalar() != EFDevScalars::Double) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::set_double"), *(*this).ToString()));
		}
		this->p_assign_unsafe((&(value)));
	}
	public:
	/**
	 *
	 * @param value 値
	 */
	void set_string(const FString& value) {
		if (this->scalar() != EFDevScalars::String) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::set_string"), *(*this).ToString()));
		}
		this->p_assign_unsafe((&(const_cast<FString&>(value))));
	}
	public:
	/**
	 *
	 * @param value 値
	 */
	void set_name(FName value) {
		if (this->scalar() != EFDevScalars::Name) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::set_name"), *(*this).ToString()));
		}
		this->p_assign_unsafe((&(value)));
	}
	public:
	/**
	 *
	 * @param value 値
	 */
	void set_text(FText value) {
		if (this->scalar() != EFDevScalars::Text) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflectionScalar::set_text"), *(*this).ToString()));
		}
		this->p_assign_unsafe((&(value)));
	}
	//endregion
};
