// @tranp.meta: {"version":"0.9.26","module":{"hash":"69da65f0699ccf2ff8c67b96028e1c60","path":"FDev.Main.Core.Reflection.Reflection.Operation.ReflectionOperation"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/NameTypes.h"
#include "FDev/Main/Const/OpConst.h"
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/Atoms.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionArray.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionScalar.h"
#include "FDev/Main/Core/Reflection/Reflection/IReflection.h"
#include "FDev/Main/Core/Reflection/Reflection/Operation/IReflectionOperation.h"
#include "FDev/Main/Core/VM/Operation/CompareOperation.h"
#include "FDev/Main/Core/Core.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
/**
 * 演算モジュール(リフレクション)
 */
class FDevReflectionOperation : public FDevIReflectionOperation<FDevIReflection> {
	using FDevIReflectionOperation::FDevIReflectionOperation;
	public:
	/**
	 * 論理演算
	 * @param left 左オペランド
	 * @param op 論理演算子
	 * @param right 右オペランド
	 * @return True = 真
	 * @throw IncompatibleConvertion 互換性のない型同士を比較
	 */
	bool logic(FDevIReflection* left, FDevOpConst::Logic op, FDevIReflection* right) override {
		if (op == FDevOpConst::Logic::And) {
			return this->to_bool(left) && this->to_bool(right);
		} else {
			return this->to_bool(left) || this->to_bool(right);
		}
	}
	public:
	/**
	 * 論理演算(否定)
	 * @param operand オペランド
	 * @return True = 真
	 * @throw IncompatibleConvertion 互換性のない型同士を比較
	 */
	bool logic_not(FDevIReflection* operand) override {
		return !this->to_bool(operand);
	}
	public:
	/**
	 * 比較演算
	 * @param left 左オペランド
	 * @param op 比較演算子
	 * @param right 右オペランド
	 * @return True = 一致
	 * @throw IncompatibleConvertion 互換性のない型同士を比較
	 */
	bool compare(FDevIReflection* left, FDevOpConst::Compare op, FDevIReflection* right) override {
		if ((left->classification() == EFDevClassifications::Object && right->classification() == EFDevClassifications::Object) || (left->classification() == EFDevClassifications::TypeVar && right->classification() == EFDevClassifications::TypeVar)) {
			if (op == FDevOpConst::Compare::Equal) {
				return left->entity_at() == right->entity_at();
			} else if (op == FDevOpConst::Compare::NotEqual) {
				return left->entity_at() != right->entity_at();
			}
		} else if (left->scalar() == EFDevScalars::Boolean && right->scalar() != EFDevScalars::String) {
			return FDevCompareOperation::general(this->to_bool(left), op, this->to_bool(right));
		} else if (left->scalar() == EFDevScalars::Integer && right->scalar() != EFDevScalars::String) {
			return FDevCompareOperation::general(this->to_int(left), op, this->to_int(right));
		} else if (left->scalar() == EFDevScalars::Float && right->scalar() != EFDevScalars::String) {
			return FDevCompareOperation::general(this->to_float(left), op, this->to_float(right));
		} else if (left->scalar() == EFDevScalars::Double && right->scalar() != EFDevScalars::String) {
			return FDevCompareOperation::general(this->to_float(left), op, this->to_float(right));
		} else if (left->scalar() == EFDevScalars::String && right->scalar() == EFDevScalars::String) {
			return FDevCompareOperation::general(this->to_string(left), op, this->to_string(right));
		}
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::IncompatibleConvertion]: %s, %s, %d, %s"), TEXT("FDevReflectionOperation::compare"), *(*left).ToString(), op, *(*right).ToString()));
	}
	public:
	/**
	 * 算術演算(数字)
	 * @param left 左オペランド
	 * @param op 算術演算子
	 * @param right 右オペランド
	 * @return 演算結果
	 * @throw IncompatibleConvertion 互換性のない型同士を演算
	 * @note
	 * ```
	 * * 画一的に処理するため結果は全てfloatとする
	 * * 利用側で必要に応じてキャストすること
	 * ```
	 */
	float calc_number(FDevIReflection* left, FDevOpConst::Airthmetic op, FDevIReflection* right) override {
		if (op == FDevOpConst::Airthmetic::Div || (left->scalar() == EFDevScalars::Float || left->scalar() == EFDevScalars::Double) || (right->scalar() == EFDevScalars::Float || right->scalar() == EFDevScalars::Double)) {
			return this->p__calc_float(this->to_float(left), op, this->to_float(right));
		} else if (left->scalar() == EFDevScalars::Boolean || left->scalar() == EFDevScalars::Integer) {
			return this->p__calc_int(this->to_int(left), op, this->to_int(right));
		} else {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::IncompatibleConvertion]: %s, %s, %d, %s"), TEXT("FDevReflectionOperation::calc_number"), *(*left).ToString(), op, *(*right).ToString()));
		}
	}
	private:
	/**
	 * 算術演算(int)
	 * @param left 左オペランド
	 * @param op 算術演算子
	 * @param right 右オペランド
	 * @return 演算結果
	 */
	int p__calc_int(int left, FDevOpConst::Airthmetic op, int right) {
		if (op == FDevOpConst::Airthmetic::Add) {
			return left + right;
		} else if (op == FDevOpConst::Airthmetic::Sub) {
			return left - right;
		} else if (op == FDevOpConst::Airthmetic::Mul) {
			return left * right;
		} else if (op == FDevOpConst::Airthmetic::Div) {
			return (int(left / right));
		} else {
			return left % right;
		}
	}
	private:
	/**
	 * 算術演算(float)
	 * @param left 左オペランド
	 * @param op 算術演算子
	 * @param right 右オペランド
	 * @return 演算結果
	 */
	float p__calc_float(float left, FDevOpConst::Airthmetic op, float right) {
		if (op == FDevOpConst::Airthmetic::Add) {
			return left + right;
		} else if (op == FDevOpConst::Airthmetic::Sub) {
			return left - right;
		} else if (op == FDevOpConst::Airthmetic::Mul) {
			return left * right;
		} else if (op == FDevOpConst::Airthmetic::Div) {
			return left / right;
		} else {
			return fmod(left, right);
		}
	}
	public:
	/**
	 * 算術演算(文字列)
	 * @param left 左オペランド
	 * @param op 算術演算子
	 * @param right 右オペランド
	 * @return 演算結果
	 * @throw IncompatibleConvertion 互換性のない型同士を演算
	 * @note str同士の文字連結のみサポート
	 */
	FString calc_string(FDevIReflection* left, FDevOpConst::Airthmetic op, FDevIReflection* right) override {
		if (right->scalar() != EFDevScalars::String || op != FDevOpConst::Airthmetic::Add) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::IncompatibleConvertion]: %s, %s, %d, %s"), TEXT("FDevReflectionOperation::calc_string"), *(*left).ToString(), op, *(*right).ToString()));
		}
		return this->to_string(left) + this->to_string(right);
	}
	public:
	/**
	 *
	 * @param value 値
	 * @return 変換後の値
	 */
	bool to_bool(FDevIReflection* value) override {
		if (value->classification() == EFDevClassifications::Scalar) {
			FDevReflectionScalar* scalar_value = static_cast<FDevReflectionScalar*>(value);
			if (scalar_value->scalar() == EFDevScalars::Boolean) {
				return scalar_value->get_bool();
			} else if (scalar_value->scalar() == EFDevScalars::Integer) {
				return static_cast<bool>(scalar_value->get_int());
			} else if (scalar_value->scalar() == EFDevScalars::Float) {
				return (bool(scalar_value->get_float()));
			} else if (scalar_value->scalar() == EFDevScalars::Double) {
				return (bool(scalar_value->get_double()));
			} else if (scalar_value->scalar() == EFDevScalars::String) {
				return scalar_value->get_string().Len() > 0;
			}
		} else if (value->classification() == EFDevClassifications::Object) {
			return true;
		} else if (value->classification() == EFDevClassifications::TypeVar) {
			return true;
		} else if (value->classification() == EFDevClassifications::Array) {
			return static_cast<FDevReflectionArray*>(value)->length() > 0;
		} else if (value->classification() == EFDevClassifications::Map) {
			return static_cast<FDevReflectionArray*>(value)->length() > 0;
		} else if (value->classification() == EFDevClassifications::Struct && value->is_a(FDevAtoms::from_type(FFDevJson::StaticStruct()))) {
			// Jsonのみプロパティーの有無を元に真偽値を判定
			return value->length() > 0;
		}
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::IncompatibleConvertion]: %s, %s"), TEXT("FDevReflectionOperation::to_bool"), *(*value).ToString()));
	}
	public:
	/**
	 *
	 * @param value 値
	 * @return 変換後の値
	 */
	int to_int(FDevIReflection* value) override {
		FDevReflectionScalar* scalar_value = static_cast<FDevReflectionScalar*>(value);
		if (scalar_value->scalar() == EFDevScalars::Boolean) {
			return (int(scalar_value->get_bool()));
		} else if (scalar_value->scalar() == EFDevScalars::Integer) {
			return scalar_value->get_int();
		} else if (scalar_value->scalar() == EFDevScalars::Float) {
			return (int(scalar_value->get_float()));
		} else if (scalar_value->scalar() == EFDevScalars::Double) {
			return (int(scalar_value->get_double()));
		} else if (scalar_value->scalar() == EFDevScalars::String) {
			return FCString::Atoi(*scalar_value->get_string());
		} else {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::IncompatibleConvertion]: %s, %s"), TEXT("FDevReflectionOperation::to_int"), *(*value).ToString()));
		}
	}
	public:
	/**
	 *
	 * @param value 値
	 * @return 変換後の値
	 */
	float to_float(FDevIReflection* value) override {
		FDevReflectionScalar* scalar_value = static_cast<FDevReflectionScalar*>(value);
		if (scalar_value->scalar() == EFDevScalars::Boolean) {
			return scalar_value->get_bool() ? 1.0f : 0.0f;
		} else if (scalar_value->scalar() == EFDevScalars::Integer) {
			return (float(scalar_value->get_int()));
		} else if (scalar_value->scalar() == EFDevScalars::Float) {
			return scalar_value->get_float();
		} else if (scalar_value->scalar() == EFDevScalars::Double) {
			return scalar_value->get_double();
		} else if (scalar_value->scalar() == EFDevScalars::String) {
			return FCString::Atof(*scalar_value->get_string());
		} else {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::IncompatibleConvertion]: %s, %s"), TEXT("FDevReflectionOperation::to_float"), *(*value).ToString()));
		}
	}
	public:
	/**
	 *
	 * @param value 値
	 * @return 変換後の値
	 */
	FString to_string(FDevIReflection* value) override {
		FDevReflectionScalar* scalar_value = static_cast<FDevReflectionScalar*>(value);
		if (scalar_value->scalar() == EFDevScalars::Boolean) {
			return scalar_value->get_bool() ? "true" : "false";
		} else if (scalar_value->scalar() == EFDevScalars::Integer) {
			return LexToString(scalar_value->get_int());
		} else if (scalar_value->scalar() == EFDevScalars::Float) {
			return LexToString(scalar_value->get_float());
		} else if (scalar_value->scalar() == EFDevScalars::Double) {
			return LexToString(static_cast<float>(scalar_value->get_double()));
		} else if (scalar_value->scalar() == EFDevScalars::String) {
			return scalar_value->get_string();
		} else {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::IncompatibleConvertion]: %s, %s"), TEXT("FDevReflectionOperation::to_string"), *(*value).ToString()));
		}
	}
	public:
	/**
	 * 代入可否を判定
	 * @param receiver 代入先
	 * @param value 値
	 * @return True = 代入出来る
	 * @note
	 * ```
	 * ### 代入条件
	 * クラス: 同じか派生クラス
	 * スカラー: 数値型同士/文字列型同士
	 * タイプ変数: タイプ変数同士
	 * それ以外: 完全一致
	 * ```
	 */
	bool assignable(FDevIReflection* receiver, FDevIReflection* value) override {
		if (receiver->classification() != value->classification()) {
			return false;
		}
		if (receiver->classification() == EFDevClassifications::Object) {
			return value->is_a(receiver->atom());
		} else if (receiver->classification() == EFDevClassifications::TypeVar) {
			return true;
		} else if (receiver->classification() == EFDevClassifications::Array) {
			return this->p__assignable_for_collection(receiver, value);
		} else if (receiver->classification() == EFDevClassifications::Map) {
			return this->p__assignable_for_collection(receiver, value);
		} else if (receiver->classification() == EFDevClassifications::Scalar) {
			return this->p__assignable_for_scalar(receiver, value);
		} else {
			return receiver->is_same(value);
		}
	}
	private:
	/**
	 * 代入可否を判定(配列/連想配列)
	 * @param receiver 代入先
	 * @param value 値
	 * @return True = 代入出来る
	 * @note XXX AtomTraitへ移設を検討
	 */
	bool p__assignable_for_collection(FDevIReflection* receiver, FDevIReflection* value) {
		const FDevAtom& receiver_value_atom = receiver->atom().under_at(FDevAtom::Contexts::Unders, FDevAtom::Keys::ValueAt);
		const FDevAtom& value_value_atom = value->atom().under_at(FDevAtom::Contexts::Unders, FDevAtom::Keys::ValueAt);
		if (receiver_value_atom.classification() != value_value_atom.classification()) {
			return false;
		}
		// XXX 配列の共変性を考慮する場合、完全一致が期待値なのでは？
		if (receiver_value_atom.classification() == EFDevClassifications::Object) {
			return value_value_atom.is_a(receiver_value_atom);
		} else if (receiver_value_atom.classification() == EFDevClassifications::TypeVar) {
			return true;
		} else {
			return receiver->is_same(value);
		}
	}
	private:
	/**
	 * 代入可否を判定(スカラー)
	 * @param receiver 代入先
	 * @param value 値
	 * @return True = 代入出来る
	 */
	bool p__assignable_for_scalar(FDevIReflection* receiver, FDevIReflection* value) {
		static TArray<EFDevScalars> numerics = {
			{EFDevScalars::Boolean},
			{EFDevScalars::Byte},
			{EFDevScalars::Integer},
			{EFDevScalars::Int64},
			{EFDevScalars::Float},
			{EFDevScalars::Double},
		};
		static TArray<EFDevScalars> strings = {
			{EFDevScalars::String},
			{EFDevScalars::Name},
			{EFDevScalars::Text},
		};
		return (numerics.Contains(receiver->scalar()) && numerics.Contains(value->scalar())) || (strings.Contains(receiver->scalar()) && strings.Contains(value->scalar()));
	}
	public:
	/**
	 * 代入(スカラー)
	 * @param receiver 代入先
	 * @param value 値
	 * @throw IncompatibleConvertion 互換性のない代入
	 */
	void assign_for_scalar(FDevIReflection* receiver, FDevIReflection* value) override {
		if (receiver->scalar() == EFDevScalars::Boolean) {
			static_cast<FDevReflectionScalar*>(receiver)->set_bool(this->to_bool(value));
		} else if (receiver->scalar() == EFDevScalars::Byte) {
			static_cast<FDevReflectionScalar*>(receiver)->set_byte(uint8(this->to_int(value)));
		} else if (receiver->scalar() == EFDevScalars::Integer) {
			static_cast<FDevReflectionScalar*>(receiver)->set_int(this->to_int(value));
		} else if (receiver->scalar() == EFDevScalars::Int64) {
			static_cast<FDevReflectionScalar*>(receiver)->set_int64((int64(this->to_int(value))));
		} else if (receiver->scalar() == EFDevScalars::Float) {
			static_cast<FDevReflectionScalar*>(receiver)->set_float(this->to_float(value));
		} else if (receiver->scalar() == EFDevScalars::Double) {
			static_cast<FDevReflectionScalar*>(receiver)->set_double((double(this->to_float(value))));
		} else if (receiver->scalar() == EFDevScalars::String) {
			static_cast<FDevReflectionScalar*>(receiver)->set_string(this->to_string(value));
		} else if (receiver->scalar() == EFDevScalars::Name) {
			static_cast<FDevReflectionScalar*>(receiver)->set_name(FName(this->to_string(value)));
		} else if (receiver->scalar() == EFDevScalars::Text) {
			static_cast<FDevReflectionScalar*>(receiver)->set_text(FText::FromString(this->to_string(value)));
		} else {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::IncompatibleConvertion]: %s, %s, %s"), TEXT("FDevReflectionOperation::assign_for_scalar"), *(*receiver).ToString(), *(*value).ToString()));
		}
	}
};
