// @tranp.meta: {"version":"0.9.26","module":{"hash":"17894eeb2c3dda19b9f7a3a59f704f58","path":"FDev.Main.Core.Reflection.Atom.Trait.AtomTraitTypeFunction"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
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
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
/**
 * 型情報トレイト(関数)
 */
class FDevAtomTraitTypeFunction : public FDevAtomTrait {
	using FDevAtomTrait::FDevAtomTrait;
	private: TArray<TTuple<FString, const FDevAtom&>> p__params;
	private: TArray<TTuple<FString, const FDevAtom&>> p__returns;
	private: TArray<UClass*> p__injectables;
	private: bool p__lookuped;
	public:
	/**
	 * インスタンスを生成
	 */
	FDevAtomTraitTypeFunction() : FDevAtomTrait(), p__params(), p__returns(), p__injectables(), p__lookuped(false) {}
	public:
	/** atom_type */
	FDevAtomTypes atom_type() override {
		return FDevAtomTypes::TypeFunction;
	}
	// region 一般
	public:
	/** classification */
	EFDevClassifications classification(const FDevAtom& atom) override {
		return EFDevClassifications::Function;
	}
	public:
	/** scalar */
	EFDevScalars scalar(const FDevAtom& atom) override {
		return EFDevScalars::NoScalar;
	}
	public:
	/** type_name */
	FString type_name(const FDevAtom& atom) override {
		return this->p__ufunc(atom)->GetName();
	}
	public:
	/** dsn */
	FString dsn(const FDevAtom& atom) override {
		return this->p__ufunc(atom)->GetPathName();
	}
	public:
	/** is_same_strict */
	bool is_same_strict(const FDevAtom& atom, const FDevAtom& other) override {
		return this->p__ufunc(atom) == this->p__ufunc(other);
	}
	// endregion
	// region 一般(クラス/構造体)
	public:
	/** class_dsn */
	FString class_dsn(const FDevAtom& atom) override {
		return FDevClassDSN::from_type(this->p__ufunc(atom)).dsn;
	}
	// endregion
	// region スキーマ
	public:
	/** length */
	int length(const FDevAtom& atom, FFDevJson* context) override {
		this->p__lookup(atom);
		return this->p__params.Num();
	}
	public:
	/** has_key */
	bool has_key(const FDevAtom& atom, FFDevJson* context, const FString& key) override {
		this->p__lookup(atom);
		for (auto& [in_key, in_atom] : this->p__params) {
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
		return this->p__params[index].Get<0>();
	}
	public:
	/** under_at */
	const FDevAtom& under_at(const FDevAtom& atom, FFDevJson* context, int index) override {
		this->p__lookup(atom);
		return this->p__params[index].Get<1>();
	}
	public:
	/** under_of */
	const FDevAtom& under_of(const FDevAtom& atom, FFDevJson* context, const FString& name) override {
		this->p__lookup(atom);
		for (auto& [key, under] : this->p__params) {
			if (key == name) {
				return under;
			}
		}
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::Never]: %s, %s, %s"), TEXT("FDevAtomTraitTypeFunction::under_of"), *(atom).ToString(), *name));
	}
	// endregion
	// region 関数コール(自身=関数)
	public:
	/** invoke */
	void invoke(const FDevAtom& atom, UObject* receiver, void* calls_at) override {
		receiver->ProcessEvent(this->p__ufunc(atom), calls_at);
	}
	public:
	/** result */
	const FDevAtom& result(const FDevAtom& atom) override {
		this->p__lookup(atom);
		return this->p__returns[0].Get<1>();
	}
	// endregion
	// region 特化/関数シグネチャー
	public:
	/**
	 *
	 * @param atom 型情報 @immutable
	 * @return メソッドを所有するクラスの型情報
	 */
	UClass* owner_uclass(const FDevAtom& atom) {
		return this->p__ufunc(atom)->GetOuterUClass();
	}
	public:
	/**
	 *
	 * @param atom 型情報 @immutable
	 * @return 型情報リスト(引数) @immutable
	 */
	const TArray<TTuple<FString, const FDevAtom&>>& params(const FDevAtom& atom) {
		this->p__lookup(atom);
		return this->p__params;
	}
	public:
	/**
	 *
	 * @param atom 型情報 @immutable
	 * @return True = 戻り値が存在
	 */
	bool has_returns(const FDevAtom& atom) {
		this->p__lookup(atom);
		return this->p__returns.Num() > 0;
	}
	public:
	/**
	 *
	 * @param atom 型情報 @immutable
	 * @return 戻り値の数
	 */
	int length_of_returns(const FDevAtom& atom) {
		this->p__lookup(atom);
		return this->p__returns.Num();
	}
	public:
	/**
	 *
	 * @param atom 型情報 @immutable, index: インデックス
	 * @return 型情報(戻り値) @immutable
	 */
	const FDevAtom& return_at(const FDevAtom& atom, int index) {
		this->p__lookup(atom);
		return this->p__returns[index].Get<1>();
	}
	public:
	/**
	 *
	 * @param atom 型情報 @immutable
	 * @return 型情報リスト(戻り値) @immutable
	 */
	const TArray<TTuple<FString, const FDevAtom&>>& returns(const FDevAtom& atom) {
		this->p__lookup(atom);
		return this->p__returns;
	}
	public:
	/**
	 *
	 * @param atom 型情報 @immutable
	 * @return 型情報リスト(引数/DI用) @immutable
	 */
	const TArray<UClass*>& injectable_params(const FDevAtom& atom) {
		this->p__lookup(atom);
		// XXX DI用のメソッドは少数ではあるが、実行効率を優先してキャッシュ
		if (this->p__injectables.Num() != this->p__params.Num()) {
			this->p__injectables = [&]() -> TArray<UClass*> {
				TArray<UClass*> l_ret;
				for (auto& [_, under] : this->p__params) {
					l_ret.Add(CastFieldChecked<FObjectProperty>(under.origin_prop())->PropertyClass);
				}
				return l_ret;
			}();
		}
		return this->p__injectables;
	}
	// endregion
	// region その他
	private:
	/**
	 *
	 * @param atom 型情報 @immutable
	 * @return 関数の型情報
	 */
	UFunction* p__ufunc(const FDevAtom& atom) {
		return CastChecked<UFunction>(atom.origin_utype());
	}
	private:
	/**
	 * 配下要素一覧を生成
	 */
	void p__lookup(const FDevAtom& atom) {
		if (this->p__lookuped) {
			return;
		}
		for (auto& [name, prop] : FDevTypeInspector::props(this->p__ufunc(atom))) {
			const FDevAtom& under = FDevAtoms::for_under_prop(prop);
			if (under.its(FDevAtomInquiries::Return)) {
				this->p__returns.Add({name, under});
			} else {
				this->p__params.Add({name, under});
			}
		}
		this->p__lookuped = true;
	}
	// endregion
};
