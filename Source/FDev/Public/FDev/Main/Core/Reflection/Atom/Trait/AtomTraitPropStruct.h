// @tranp.meta: {"version":"0.9.26","module":{"hash":"cf64f9375544087eb22ac0f125c5a7dc","path":"FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropStruct"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "Templates/Casts.h"
#include "UObject/Object.h"
#include "UObject/UnrealType.h"
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/AtomConst.h"
#include "FDev/Main/Core/Reflection/Atom/Atoms.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitPropBase.h"
#include "FDev/Main/Core/Reflection/ClassDSN.h"
#include "FDev/Main/Core/Core.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/convertion.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
/**
 * 型情報トレイト(プロパティー/構造体)
 */
class FDevAtomTraitPropStruct : public FDevAtomTraitPropBase {
	using FDevAtomTraitPropBase::FDevAtomTraitPropBase;
	private: FDevAtom* p__atom;
	public:
	/**
	 * インスタンスを生成
	 */
	FDevAtomTraitPropStruct() : FDevAtomTraitPropBase(), p__atom(nullptr) {}
	public:
	/** atom_type */
	FDevAtomTypes atom_type() override {
		return FDevAtomTypes::PropStruct;
	}
	// region 一般
	public:
	/** classification */
	EFDevClassifications classification(const FDevAtom& atom) override {
		return EFDevClassifications::Struct;
	}
	public:
	/** scalar */
	EFDevScalars scalar(const FDevAtom& atom) override {
		return EFDevScalars::NoScalar;
	}
	public:
	/** type_name */
	FString type_name(const FDevAtom& atom) override {
		return this->p__utype(atom)->GetName();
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
		if (other.trait()->atom_type() == FDevAtomTypes::TypeStruct) {
			return this->p__utype(atom) == other.origin_utype();
		} else if (other.trait()->atom_type() == FDevAtomTypes::PropStruct) {
			return this->p__utype(atom) == this->p__utype(other);
		} else if (other.trait()->atom_type() == FDevAtomTypes::Json) {
			return this->p__utype(atom) == FFDevJson::StaticStruct();
		}
		// XXX その他は存在しない
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::Never]: %s, %s"), *(atom).ToString(), *(other).ToString()));
	}
	// endregion
	// region 一般(クラス/構造体)
	public:
	/** class_dsn */
	FString class_dsn(const FDevAtom& atom) override {
		return FDevClassDSN::from_type(this->p__utype(atom)).dsn;
	}
	public:
	/** is_a */
	bool is_a(const FDevAtom& atom, const FDevAtom& base) override {
		// XXX baseはTypeStruct以外ほぼあり得ないので限定的に判定
		return this->p__utype(atom) == base.origin_utype();
	}
	// endregion
	// region スキーマ
	public:
	/** length */
	int length(const FDevAtom& atom, FFDevJson* context) override {
		return this->p__resolve(atom).length(context);
	}
	public:
	/** has_key */
	bool has_key(const FDevAtom& atom, FFDevJson* context, const FString& key) override {
		return this->p__resolve(atom).has_key(context, key);
	}
	public:
	/** key_at */
	FString key_at(const FDevAtom& atom, FFDevJson* context, int index) override {
		return this->p__resolve(atom).key_at(context, index);
	}
	public:
	/** under_at */
	const FDevAtom& under_at(const FDevAtom& atom, FFDevJson* context, int index) override {
		return this->p__resolve(atom).under_at(context, index);
	}
	public:
	/** under_of */
	const FDevAtom& under_of(const FDevAtom& atom, FFDevJson* context, const FString& name) override {
		return this->p__resolve(atom).under_of(context, name);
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
	// region その他
	private:
	/**
	 *
	 * @param atom 型情報 @immutable
	 * @return 構造体の型情報
	 */
	UStruct* p__utype(const FDevAtom& atom) {
		return CastFieldChecked<FStructProperty>(atom.origin_prop())->Struct;
	}
	private:
	/**
	 *
	 * @param atom 型情報 @immutable
	 * @return 型情報 @immutable
	 */
	const FDevAtom& p__resolve(const FDevAtom& atom) {
		if (!this->p__atom) {
			this->p__atom = (&(const_cast<FDevAtom&>(FDevAtoms::from_type(this->p__utype(atom)))));
		}
		return (*(this->p__atom));
	}
	// endregion
};
