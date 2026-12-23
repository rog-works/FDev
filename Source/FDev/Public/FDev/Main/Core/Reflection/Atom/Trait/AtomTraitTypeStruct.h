// @tranp.meta: {"version":"0.9.26","module":{"hash":"18dae4ed4d7df2a1b3f50e490f0007c3","path":"FDev.Main.Core.Reflection.Atom.Trait.AtomTraitTypeStruct"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "Templates/Casts.h"
#include "UObject/Object.h"
#include "UObject/UnrealType.h"
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/AtomConst.h"
#include "FDev/Main/Core/Reflection/Atom/Atoms.h"
#include "FDev/Main/Core/Reflection/Atom/AtomTrait.h"
#include "FDev/Main/Core/Reflection/ClassDSN.h"
#include "FDev/Main/Core/Reflection/TypeInspector.h"
#include "FDev/Main/Core/Core.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
/**
 * 型情報トレイト(構造体)
 */
class FDevAtomTraitTypeStruct : public FDevAtomTrait {
	using FDevAtomTrait::FDevAtomTrait;
	private: TArray<TTuple<FString, const FDevAtom&>> p__unders;
	public:
	/**
	 * インスタンスを生成
	 */
	FDevAtomTraitTypeStruct() : FDevAtomTrait(), p__unders() {}
	public:
	/** atom_type */
	FDevAtomTypes atom_type() override {
		return FDevAtomTypes::TypeStruct;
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
		return this->p__utype(atom)->GetPathName();
	}
	public:
	/** is_same_strict */
	bool is_same_strict(const FDevAtom& atom, const FDevAtom& other) override {
		if (other.trait()->atom_type() == FDevAtomTypes::TypeStruct) {
			return this->p__utype(atom) == this->p__utype(other);
		} else if (other.trait()->atom_type() == FDevAtomTypes::PropStruct) {
			return this->p__utype(atom) == CastFieldChecked<FStructProperty>(other.origin_prop())->Struct;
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
		return this->p__utype(atom) == this->p__utype(base);
	}
	// endregion
	// region スキーマ
	public:
	/** length */
	int length(const FDevAtom& atom, FFDevJson* context) override {
		this->p__lookup(atom);
		return this->p__unders.Num();
	}
	public:
	/** has_key */
	bool has_key(const FDevAtom& atom, FFDevJson* context, const FString& key) override {
		this->p__lookup(atom);
		for (auto& [in_key, in_atom] : this->p__unders) {
			if (in_key == key) {
				return true;
			}
		}
		return false;
	}
	public:
	/** key_at */
	FString key_at(const FDevAtom& atom, FFDevJson* context, int index) override {
		this->p__lookup(atom);
		return this->p__unders[index].Get<0>();
	}
	public:
	/** under_at */
	const FDevAtom& under_at(const FDevAtom& atom, FFDevJson* context, int index) override {
		this->p__lookup(atom);
		return this->p__unders[index].Get<1>();
	}
	public:
	/** under_of */
	const FDevAtom& under_of(const FDevAtom& atom, FFDevJson* context, const FString& name) override {
		this->p__lookup(atom);
		for (auto& [key, under] : this->p__unders) {
			if (key == name) {
				return under;
			}
		}
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::Never]: %s, %s, %s"), TEXT("FDevAtomTraitTypeStruct::under_of"), *(atom).ToString(), *name));
	}
	// endregion
	// region その他
	private:
	/**
	 *
	 * @param atom 型情報
	 * @return 型情報
	 */
	UStruct* p__utype(const FDevAtom& atom) {
		return atom.origin_utype();
	}
	private:
	/**
	 * 配下要素一覧を生成
	 * @param atom 型情報
	 */
	void p__lookup(const FDevAtom& atom) {
		if (this->p__unders.Num() == 0) {
			for (auto& [name, prop] : FDevTypeInspector::props(this->p__utype(atom))) {
				this->p__unders.Add({FDevTypeInspector::to_definition_name_for_struct_prop(name), FDevAtoms::for_under_prop(prop)});
			}
		}
	}
	// endregion
};
