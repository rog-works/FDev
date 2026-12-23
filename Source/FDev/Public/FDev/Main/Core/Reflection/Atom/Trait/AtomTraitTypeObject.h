// @tranp.meta: {"version":"0.9.26","module":{"hash":"575f628be9be8b380470429e4b82aba4","path":"FDev.Main.Core.Reflection.Atom.Trait.AtomTraitTypeObject"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/NameTypes.h"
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
 * 型情報トレイト(オブジェクト)
 */
class FDevAtomTraitTypeObject : public FDevAtomTrait {
	using FDevAtomTrait::FDevAtomTrait;
	private: TArray<TTuple<FString, const FDevAtom&>> p__unders;
	private: TMap<FString, UFunction*> p__ufuncs;
	public:
	/**
	 * インスタンスを生成
	 */
	FDevAtomTraitTypeObject() : FDevAtomTrait(), p__unders(), p__ufuncs() {}
	public:
	/** atom_type */
	FDevAtomTypes atom_type() override {
		return FDevAtomTypes::TypeObject;
	}
	// region 一般
	public:
	/** classification */
	EFDevClassifications classification(const FDevAtom& atom) override {
		return EFDevClassifications::Object;
	}
	public:
	/** scalar */
	EFDevScalars scalar(const FDevAtom& atom) override {
		return EFDevScalars::NoScalar;
	}
	public:
	/** type_name */
	FString type_name(const FDevAtom& atom) override {
		return this->p__uclass(atom)->GetName();
	}
	public:
	/** dsn */
	FString dsn(const FDevAtom& atom) override {
		return this->p__uclass(atom)->GetPathName();
	}
	public:
	/** is_same_strict */
	bool is_same_strict(const FDevAtom& atom, const FDevAtom& other) override {
		if (other.trait()->atom_type() == FDevAtomTypes::TypeObject) {
			return this->p__uclass(atom) == this->p__uclass(other);
		} else {
			return this->p__uclass(atom) == CastFieldChecked<FObjectProperty>(other.origin_prop())->PropertyClass;
		}
	}
	// endregion
	// region 一般(クラス/構造体)
	public:
	/** class_dsn */
	FString class_dsn(const FDevAtom& atom) override {
		return FDevClassDSN::from_type(this->p__uclass(atom)).dsn;
	}
	public:
	/** is_a */
	bool is_a(const FDevAtom& atom, const FDevAtom& base) override {
		if (base.trait()->atom_type() == FDevAtomTypes::TypeObject) {
			return this->p__uclass(atom)->IsChildOf(this->p__uclass(base));
		} else {
			return this->p__uclass(atom)->IsChildOf(CastFieldChecked<FObjectProperty>(base.origin_prop())->PropertyClass);
		}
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
		throw CoreError(FString::Printf(TEXT("[Errors::Never]: %s, %s, %s"), TEXT("FDevAtomTraitTypeObject::under_of"), *(atom).ToString(), *name));
	}
	// endregion
	// region メソッド
	public:
	/** has_method */
	bool has_method(const FDevAtom& atom, const FString& method_name) override {
		if ((!this->p__ufuncs.Contains(method_name))) {
			this->p__ufuncs.Add(method_name, this->p__uclass(atom)->FindFunctionByName(FName(method_name)));
		}
		return this->p__ufuncs[method_name] != nullptr;
	}
	public:
	/** method_of */
	const FDevAtom& method_of(const FDevAtom& atom, const FString& method_name) override {
		if ((!this->p__ufuncs.Contains(method_name))) {
			this->p__ufuncs.Add(method_name, this->p__uclass(atom)->FindFunctionByName(FName(method_name)));
		}
		UFunction* ufunc = this->p__ufuncs[method_name];
		if (!ufunc) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::OutOfBounds]: %s, %s, %s"), TEXT("FDevAtomTraitTypeObject::method_of"), *(atom).ToString(), *method_name));
		}
		return FDevAtoms::from_type(ufunc);
	}
	// endregion
	// region 特化/メソッド
	public:
	/**
	 *
	 * @param atom 型情報
	 * @return メソッド名リスト
	 * @note デバッグ用
	 */
	TArray<FString> method_names(const FDevAtom& atom) {
		return FDevTypeInspector::method_names(this->p__uclass(atom));
	}
	// endregion
	// region その他
	private:
	/**
	 *
	 * @param atom 型情報
	 * @return 型情報
	 */
	UClass* p__uclass(const FDevAtom& atom) {
		return CastChecked<UClass>(atom.origin_utype());
	}
	private:
	/**
	 * 配下要素一覧を生成
	 * @param atom 型情報
	 */
	void p__lookup(const FDevAtom& atom) {
		if (this->p__unders.Num() == 0) {
			for (auto& [name, prop] : FDevTypeInspector::props(this->p__uclass(atom))) {
				this->p__unders.Add({name, FDevAtoms::for_under_prop(prop)});
			}
		}
	}
	// endregion
};
