// @tranp.meta: {"version":"0.9.26","module":{"hash":"dad32e91483c20945cf36ce5bca22cf8","path":"FDev.Main.Core.Reflection.Atom.Trait.AtomTraitTypeTypeVar"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/NameTypes.h"
#include "Templates/Casts.h"
#include "UObject/Object.h"
#include "UObject/UnrealType.h"
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/AtomConst.h"
#include "FDev/Main/Core/Reflection/Atom/Atoms.h"
#include "FDev/Main/Core/Reflection/Atom/AtomTrait.h"
#include "FDev/Main/Core/Reflection/ClassDSN.h"
#include "FDev/Main/Core/Core.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
/**
 * 型情報トレイト(タイプ変数)
 */
class FDevAtomTraitTypeTypeVar : public FDevAtomTrait {
	using FDevAtomTrait::FDevAtomTrait;
	private: TMap<FString, UFunction*> p__ufuncs;
	public:
	/**
	 * インスタンスを生成
	 */
	FDevAtomTraitTypeTypeVar() : FDevAtomTrait(), p__ufuncs() {}
	public:
	/** atom_type */
	FDevAtomTypes atom_type() override {
		return FDevAtomTypes::TypeTypeVar;
	}
	// region 一般
	public:
	/** classification */
	EFDevClassifications classification(const FDevAtom& atom) override {
		return EFDevClassifications::TypeVar;
	}
	public:
	/** scalar */
	EFDevScalars scalar(const FDevAtom& atom) override {
		return EFDevScalars::NoScalar;
	}
	public:
	/** type_name */
	FString type_name(const FDevAtom& atom) override {
		return FString::Printf(TEXT("%s<%s>"), *UClass::StaticClass()->GetName(), *this->p__uclass(atom)->GetName());
	}
	public:
	/** dsn */
	FString dsn(const FDevAtom& atom) override {
		return this->p__uclass(atom)->GetPathName();
	}
	public:
	/** is_same_strict */
	bool is_same_strict(const FDevAtom& atom, const FDevAtom& other) override {
		if (other.trait()->atom_type() == FDevAtomTypes::TypeTypeVar) {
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
		// XXX baseはTypeObject以外ほぼあり得ないので限定的に判定
		return this->p__uclass(atom)->IsChildOf(this->p__uclass(base));
	}
	// endregion
	// region メソッド
	public:
	/** has_method */
	bool has_method(const FDevAtom& atom, const FString& method_name) override {
		if ((!this->p__ufuncs.Contains(method_name))) {
			UFunction* ufunc = this->p__uclass(atom)->FindFunctionByName(FName(method_name));
			// スタティックメソッドのみ保持
			if (ufunc && ufunc->HasAnyFunctionFlags(EFunctionFlags::FUNC_Static)) {
				this->p__ufuncs.Add(method_name, ufunc);
			}
		}
		return this->p__ufuncs.Contains(method_name);
	}
	public:
	/** method_of */
	const FDevAtom& method_of(const FDevAtom& atom, const FString& method_name) override {
		if (!this->has_method(atom, method_name)) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::OutOfBounds]: %s, %s, %s"), TEXT("FDevAtomTraitTypeTypeVar::method_of"), *(atom).ToString(), *method_name));
		}
		return FDevAtoms::from_type(this->p__ufuncs[method_name]);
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
	// endregion
};
