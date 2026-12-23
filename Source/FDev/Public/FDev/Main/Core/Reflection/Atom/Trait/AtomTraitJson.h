// @tranp.meta: {"version":"0.9.26","module":{"hash":"7a31a90e9548a9079f28ebf6e53e72bb","path":"FDev.Main.Core.Reflection.Atom.Trait.AtomTraitJson"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Lang/Json/JsonParser.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/AtomConst.h"
#include "FDev/Main/Core/Reflection/Atom/Atoms.h"
#include "FDev/Main/Core/Reflection/Atom/AtomTrait.h"
#include "FDev/Main/Core/Reflection/ClassDSN.h"
#include "FDev/Main/Core/Core.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
/**
 * 型情報トレイト(JSON)
 */
class FDevAtomTraitJson : public FDevAtomTrait {
	using FDevAtomTrait::FDevAtomTrait;
	public:
	/** atom_type */
	FDevAtomTypes atom_type() override {
		return FDevAtomTypes::Json;
	}
	// region 一般
	public:
	/** classification */
	EFDevClassifications classification(const FDevAtom& atom) override {
		return FFDevJson::to_classification(atom.origin_json_type());
	}
	public:
	/** scalar */
	EFDevScalars scalar(const FDevAtom& atom) override {
		return FFDevJson::to_scalar(atom.origin_json_type());
	}
	public:
	/** type_name */
	FString type_name(const FDevAtom& atom) override {
		return FFDevJson::to_type_name(atom.origin_json_type());
	}
	public:
	/** dsn */
	FString dsn(const FDevAtom& atom) override {
		return "";
	}
	public:
	/** its */
	bool its(const FDevAtom& atom, FDevAtomInquiries inquiry) override {
		// XXX 静的/一時データとして扱い、Reflection上のシリアライズは非推奨とする
		if (inquiry == FDevAtomInquiries::Replicable) {
			return false;
		} else {
			return FDevAtomTrait::its(atom, inquiry);
		}
	}
	public:
	/** is_same_strict */
	bool is_same_strict(const FDevAtom& atom, const FDevAtom& other) override {
		if (other.classification() == EFDevClassifications::Scalar) {
			// スカラー: 同型
			return atom.scalar() == other.scalar();
		} else if (other.trait()->atom_type() == FDevAtomTypes::TypeStruct) {
			// 対型情報: JSONのみ XXX このケースでは、必ずis_same経由になるため、代入される可能性は無視して良い
			return other.origin_utype() == FFDevJson::StaticStruct();
		}
		// 対JSON
		// XXX Array/Objectは比較コストが高い割に、大抵一致しないため比較しない
		// XXX assign/is_sameどちらの場合でも不許可とする
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::IncompatibleConvertion]: %s, %s, %s"), TEXT("FDevAtomTraitJson::is_same_strict"), *(atom).ToString(), *(other).ToString()));
	}
	// endregion
	// region 一般(クラス/構造体)
	public:
	/** class_dsn */
	FString class_dsn(const FDevAtom& atom) override {
		if (atom.origin_json_type() != FDevJsonEntryTypes::Object) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTraitJson::class_dsn"), *(atom).ToString()));
		}
		return FDevClassDSN::from_type(FFDevJson::StaticStruct()).dsn;
	}
	public:
	/** is_a */
	bool is_a(const FDevAtom& atom, const FDevAtom& base) override {
		if (atom.origin_json_type() != FDevJsonEntryTypes::Array && atom.origin_json_type() != FDevJsonEntryTypes::Object) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTraitJson::class_dsn"), *(atom).ToString()));
		}
		// XXX baseはTypeStruct以外ほぼあり得ないので限定的に判定
		// XXX あくまでも構造体として型を比較するため、シグネチャーは考慮しない
		return base.origin_utype() == FFDevJson::StaticStruct();
	}
	// endregion
	// region スキーマ
	public:
	/** length */
	int length(const FDevAtom& atom, FFDevJson* context) override {
		if (atom.origin_json_type() != FDevJsonEntryTypes::Array && atom.origin_json_type() != FDevJsonEntryTypes::Object) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTraitJson::length"), *(atom).ToString()));
		}
		return context->length();
	}
	public:
	/** key_at */
	FString key_at(const FDevAtom& atom, FFDevJson* context, int index) override {
		if (atom.origin_json_type() != FDevJsonEntryTypes::Array && atom.origin_json_type() != FDevJsonEntryTypes::Object) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTraitJson::key_at"), *(atom).ToString()));
		}
		return context->key_at(index);
	}
	public:
	/** has_key */
	bool has_key(const FDevAtom& atom, FFDevJson* context, const FString& key) override {
		if (atom.origin_json_type() != FDevJsonEntryTypes::Array && atom.origin_json_type() != FDevJsonEntryTypes::Object) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTraitJson::has_key"), *(atom).ToString()));
		}
		return context->has_key(key);
	}
	public:
	/** under_at */
	const FDevAtom& under_at(const FDevAtom& atom, FFDevJson* context, int index) override {
		if (atom.origin_json_type() != FDevJsonEntryTypes::Array && atom.origin_json_type() != FDevJsonEntryTypes::Object) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTraitJson::under_at"), *(atom).ToString()));
		}
		return FDevAtoms::from_json(context->at(index));
	}
	public:
	/** under_of */
	const FDevAtom& under_of(const FDevAtom& atom, FFDevJson* context, const FString& name) override {
		if (atom.origin_json_type() != FDevJsonEntryTypes::Array && atom.origin_json_type() != FDevJsonEntryTypes::Object) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTraitJson::under_of"), *(atom).ToString()));
		}
		return FDevAtoms::from_json(context->by(name));
	}
	// endregion
	// region 属性参照・更新(親=クラス/構造体)
	public:
	/** attr_at */
	void* attr_at(const FDevAtom& atom, FFDevJson* context, void* object_at, bool traversable = true) override {
		return context->entity_at();
	}
	public:
	/** apply_to_attr */
	void apply_to_attr(const FDevAtom& atom, FFDevJson* context, void* object_at, void* value_at) override {
		if (context->is_bool()) {
			context->set_value((*(static_cast<bool*>(value_at))));
		} else if (context->is_int()) {
			context->set_value((*(static_cast<int*>(value_at))));
		} else if (context->is_float()) {
			context->set_value((*(static_cast<float*>(value_at))));
		} else if (context->is_string()) {
			context->set_value((*(static_cast<FString*>(value_at))));
		} else {
			// FIXME value_atの型が特定出来ない以上、Jsonと断定することも出来ず、結果何も出来ない
			// FIXME 対応するにはvoid*をラップした型安全なアドレス型を実装するより他ない
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTraitJson::apply_to_attr"), *(atom).ToString()));
		}
	}
	// endregion
};
