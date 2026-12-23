// @tranp.meta: {"version":"0.9.26","module":{"hash":"2f69cdd4f907259d9885b98f4ce80fac","path":"FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropMap"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "Templates/Casts.h"
#include "UObject/UnrealType.h"
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/AtomConst.h"
#include "FDev/Main/Core/Reflection/Atom/Atoms.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitPropBase.h"
#include "FDev/Main/Core/Core.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
/**
 * 型情報トレイト(プロパティー/連想配列)
 */
class FDevAtomTraitPropMap : public FDevAtomTraitPropBase {
	using FDevAtomTraitPropBase::FDevAtomTraitPropBase;
	public:
	/** atom_type */
	FDevAtomTypes atom_type() override {
		return FDevAtomTypes::PropMap;
	}
	// region 一般
	public:
	/** classification */
	EFDevClassifications classification(const FDevAtom& atom) override {
		return EFDevClassifications::Map;
	}
	public:
	/** scalar */
	EFDevScalars scalar(const FDevAtom& atom) override {
		return EFDevScalars::NoScalar;
	}
	public:
	/** type_name */
	FString type_name(const FDevAtom& atom) override {
		return FString::Printf(TEXT("%s<%s, %s>"), *FString("Map"), *this->under_at(atom, FDevAtom::Contexts::Unders, FDevAtom::Keys::KeyAt).type_name(), *this->under_at(atom, FDevAtom::Contexts::Unders, FDevAtom::Keys::ValueAt).type_name());
	}
	public:
	/** dsn */
	FString dsn(const FDevAtom& atom) override {
		return atom.origin_prop()->GetPathName();
	}
	public:
	/** its */
	bool its(const FDevAtom& atom, FDevAtomInquiries inquiry) override {
		return this->p_its(atom, inquiry);
	}
	public:
	/** is_same_strict */
	bool is_same_strict(const FDevAtom& atom, const FDevAtom& other) override {
		return this->under_at(atom, FDevAtom::Contexts::Unders, FDevAtom::Keys::ValueAt).is_same(other.under_at(FDevAtom::Contexts::Unders, FDevAtom::Keys::ValueAt)) && this->under_at(atom, FDevAtom::Contexts::Unders, FDevAtom::Keys::KeyAt).is_same(other.under_at(FDevAtom::Contexts::Unders, FDevAtom::Keys::KeyAt));
	}
	// endregion
	// region スキーマ
	public:
	/** length */
	int length(const FDevAtom& atom, FFDevJson* context) override {
		return 2;
	}
	public:
	/** has_key */
	bool has_key(const FDevAtom& atom, FFDevJson* context, const FString& key) override {
		return key == FDevAtom::Keys::Value || key == FDevAtom::Keys::Key;
	}
	public:
	/** key_at */
	FString key_at(const FDevAtom& atom, FFDevJson* context, int index) override {
		if (!(index == FDevAtom::Keys::ValueAt || index == FDevAtom::Keys::KeyAt)) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::Never]: %s, %s, %d"), TEXT("FDevAtomTraitPropMap::key_at"), *(atom).ToString(), index));
		}
		return index == FDevAtom::Keys::ValueAt ? FDevAtom::Keys::Value : FDevAtom::Keys::Key;
	}
	public:
	/** under_at */
	const FDevAtom& under_at(const FDevAtom& atom, FFDevJson* context, int index) override {
		if (!(index == FDevAtom::Keys::ValueAt || index == FDevAtom::Keys::KeyAt)) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::Never]: %s, %s, %d"), TEXT("FDevAtomTraitPropMap::under_at"), *(atom).ToString(), index));
		}
		FMapProperty* prop = CastFieldChecked<FMapProperty>(atom.origin_prop());
		return FDevAtoms::for_under_prop(index == FDevAtom::Keys::ValueAt ? prop->ValueProp : prop->KeyProp);
	}
	public:
	/** under_of */
	const FDevAtom& under_of(const FDevAtom& atom, FFDevJson* context, const FString& name) override {
		if (!this->has_key(atom, context, name)) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::Never]: %s, %s, %s"), TEXT("FDevAtomTraitPropMap::under_of"), *(atom).ToString(), *name));
		}
		FMapProperty* prop = CastFieldChecked<FMapProperty>(atom.origin_prop());
		return FDevAtoms::for_under_prop(name == FDevAtom::Keys::Value ? prop->ValueProp : prop->KeyProp);
	}
	// endregion
	// region 属性参照・更新(親=クラス/構造体)
	public:
	/** attr_at */
	void* attr_at(const FDevAtom& atom, FFDevJson* context, void* object_at, bool traversable = true) override {
		return this->p_attr_at(atom, object_at);
	}
	public:
	/** apply_to_attr */
	void apply_to_attr(const FDevAtom& atom, FFDevJson* context, void* object_at, void* value_at) override {
		this->p_apply_to_attr(atom, object_at, value_at);
	}
	// endregion
	// region 属性参照・更新(親=配列/連想配列)
	public:
	/** element_at */
	void* element_at(const FDevAtom& atom, void* collection_at, int index, bool traversable = true) override {
		if (this->p_in_array(atom)) {
			return this->p_element_at_in_array(atom, collection_at, index);
		} else {
			return this->p_element_at_in_map(atom, collection_at, index);
		}
	}
	public:
	/** map_key_at */
	void* map_key_at(const FDevAtom& atom, void* collection_at, int index) override {
		return this->p_map_key_at(atom, collection_at, index);
	}
	public:
	/** apply_to_element */
	void apply_to_element(const FDevAtom& atom, void* collection_at, int index, void* value_at) override {
		this->p_apply_to_element(atom, collection_at, index, value_at);
	}
	// endregion
	// region 配列操作(自身=配列/連想配列)
	public:
	/** count_of_elements */
	int count_of_elements(const FDevAtom& atom, void* collection_at) override {
		return FScriptMapHelper(CastFieldChecked<FMapProperty>(atom.origin_prop()), collection_at).Num();
	}
	public:
	/** add_element */
	int add_element(const FDevAtom& atom, void* collection_at, const FString& add_explain) override {
		FScriptMapHelper helper{CastFieldChecked<FMapProperty>(atom.origin_prop()), collection_at};
		FString key = add_explain;
		FString* key_at = (&(key));
		helper.FindOrAdd(key_at);
		return helper.FindLogicalIndex(helper.FindMapIndexWithKey(key_at));
	}
	public:
	/** clear_elements */
	void clear_elements(const FDevAtom& atom, void* collection_at) override {
		FScriptMapHelper(CastFieldChecked<FMapProperty>(atom.origin_prop()), collection_at).EmptyValues();
	}
	// endregion
};
