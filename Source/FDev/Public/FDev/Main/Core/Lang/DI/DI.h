// @tranp.meta: {"version":"0.9.26","module":{"hash":"f4afacd9d65a3d6d4434d0c7cbcb55c4","path":"FDev.Main.Core.Lang.DI.DI"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "Templates/Casts.h"
#include "UObject/Object.h"
#include "UObject/ObjectMacros.h"
#include "FDev/Main/Core/Lang/DI/Locator.h"
#include "FDev/Main/Core/Core.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/Atoms.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitTypeFunction.h"
#include "FDev/Main/Core/Reflection/ClassDSN.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionFunction.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionObject.h"
#include "FDev/Main/Core/Reflection/Reflection/Reflections.h"
#include "DI.generated.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "tranp/app/lang/annotation.h"
// #include "compatible/lang/error.h"
// #include "compatible/lang/ood.h"
/**
 * DIコンテナー
 */
UCLASS()
class FDEV_API UFDevDI : public UFDevLocator {
	GENERATED_BODY()
	public: using SymbolMap = TArray<TTuple<FString, FString>>;
	private: UPROPERTY() TMap<UClass*, UObject*> p__injectors;
	private: UPROPERTY() TMap<UClass*, UObject*> p__instances;
	private: UFDevLocator* p__resolver;
	public:
	/**
	 * インスタンスを生成
	 */
	UFDevDI() : UFDevLocator(), p__injectors(), p__instances(), p__resolver((this)) {}
	public:
	/**
	 * インスタンスを解放
	 */
	void release() {
		log_info(Logs::Flags::lifecycle, "[#lifecycle] [UFDevDI::release]:");
		for (auto& [l_, instance] : this->p__instances) {
			this->p__try_unload(instance);
		}
	}
	public:
	/**
	 * DIを生成
	 * @param symbols シンボルマップ @immutable
	 * @param outer 管理オブジェクト
	 * @return DI
	 * @note @see FDev.Main.Core.Reflection.ClassDSN.ClassDSN
	 * @example
	 * ```python
	 * [
	 * 	('module.path.to.A#A', 'module.path.to.B#B'),
	 * 	('module.path.to.C#C', 'module.path.to.D#D.factory'),
	 * ]
	 * ```
	 */
	static UFDevDI* from_symbols(const SymbolMap& symbols, UObject* outer) {
		UFDevDI* instance = NewObject<UFDevDI>(outer);
		for (auto& [symbol_dsn, injector_dsn] : symbols) {
			UStruct* symbol = FDevClassDSN::from_dsn(symbol_dsn).resolve_type();
			UStruct* injector = FDevClassDSN::from_dsn(injector_dsn).resolve_type();
			instance->bind(CastChecked<UClass>(symbol), injector);
		}
		return instance;
	}
	// region シンボル解決
	public:
	/**
	 * シンボルを検索
	 * @param symbol_name クラス名
	 * @return シンボル | None
	 */
	UClass* find_symbol(const FString& symbol_name) override {
		for (auto& [symbol, l_] : this->p__injectors) {
			if (symbol->GetName() == symbol_name) {
				return symbol;
			}
		}
		return nullptr;
	}
	public:
	/**
	 * シンボル解決の可否を判定
	 * @param symbol シンボル
	 * @return True = 出来る
	 */
	bool can_resolve(UClass* symbol) override {
		return this->p__injectors.Contains(symbol);
	}
	public:
	/**
	 * シンボルに紐づくインスタンスを解決
	 * @param symbol シンボル
	 * @return 解決したインスタンス
	 * @throw OutOfBounds 未登録のシンボルを指定
	 * @throw IllegalSchema 解決したインスタンスとシンボルの型が不一致
	 */
	UObject* resolve(UClass* symbol) override {
		if (!this->can_resolve(symbol)) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::OutOfBounds]: %s, %s"), TEXT("UFDevDI::resolve"), *symbol->GetName()));
		}
		if ((!this->p__instances.Contains(symbol))) {
			UObject* instance = this->p__resolve_internal(this->p__injectors[symbol]);
			if (!instance->IsA(symbol)) {
				FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
				throw CoreError(FString::Printf(TEXT("[Errors::IllegalSchema]: %s, %s, %s"), TEXT("UFDevDI::resolve"), *symbol->GetName(), *instance->GetPathName()));
			}
			this->p__instances.Add(symbol, instance);
			log_info(Logs::Flags::locator, "[#locator] [UFDevDI::resolve]: %s", *FString::Printf(TEXT("symbol: %s, instance: %s @ %p"), *symbol->GetName(), *instance->GetPathName(), instance));
		}
		return this->p__instances[symbol];
	}
	// endregion
	// region インスタンス生成
	private:
	/**
	 * インスタンスを解決
	 * @param injector クラス/関数の型情報/インスタンス
	 * @return インスタンス
	 */
	UObject* p__resolve_internal(UObject* injector) {
		if (Cast<UFunction>(injector)) {
			return this->p__resolve_via_ufunc(static_cast<UFunction*>(injector));
		} else if (Cast<UClass>(injector)) {
			return this->p__resolve_via_uclass(static_cast<UClass*>(injector));
		} else {
			return injector;
		}
	}
	private:
	/**
	 * インスタンスを解決
	 * @param ufunc 関数の型情報
	 * @return インスタンス
	 */
	UObject* p__resolve_via_ufunc(UFunction* ufunc) {
		TSharedPtr<FDevReflectionFunction, ESPMode::NotThreadSafe> calls = FDevReflections::for_static_method(FDevAtoms::from_type(ufunc));
		this->p__ready_inject_args(calls->atom());
		this->p__proxy_invoke(calls);
		return StaticCastSharedPtr<FDevReflectionObject>(calls->result())->instance();
	}
	private:
	/**
	 * インスタンスを解決
	 * @param uclass クラスの型情報
	 * @return インスタンス
	 */
	UObject* p__resolve_via_uclass(UClass* uclass) {
		const FDevAtom& atom = FDevAtoms::from_type(uclass);
		if (!atom.has_method("injection")) {
			return NewObject<UObject>((this), uclass);
		}
		this->p__ready_inject_args(atom.method_of("injection"));
		UObject* instance = NewObject<UObject>((this), uclass);
		TSharedPtr<FDevReflectionFunction, ESPMode::NotThreadSafe> invoker = FDevReflections::for_method(instance, "injection");
		this->p__proxy_invoke(invoker);
		return instance;
	}
	// endregion
	// region 引数解決・関数コール
	private:
	/**
	 * 注入メソッドの引数を事前に解決
	 * @param calls_atom 型情報(関数) @immutable
	 */
	void p__ready_inject_args(const FDevAtom& calls_atom) {
		for (auto arg_uclass : static_cast<FDevAtomTraitTypeFunction*>(calls_atom.trait())->injectable_params(calls_atom)) {
			this->p__resolver->resolve(arg_uclass);
		}
	}
	private:
	/**
	 * 注入メソッドの代替呼び出し
	 * @param calls リフレクション(関数)
	 */
	void p__proxy_invoke(TSharedPtr<FDevReflectionFunction, ESPMode::NotThreadSafe> calls) {
		int index = 0;
		for (auto& arg_uclass : static_cast<FDevAtomTraitTypeFunction*>(calls->atom().trait())->injectable_params(calls->atom())) {
			TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> arg = calls->under_at(index);
			UObject* value = this->p__resolver->resolve(arg_uclass);
			arg->assign_object(value);
			index++;
		}
		calls->invoke();
	}
	public:
	/**
	 * メソッドを代替呼び出し
	 * @param instance インスタンス
	 * @param method_name メソッド名
	 * @throw InvalidArguments インスタンス以外を指定
	 */
	void invoke(UObject* instance, const FString& method_name) override {
		if (Cast<UStruct>(instance)) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::InvalidArguments]: %s, %s, %s"), TEXT("UFDevDI::invoke"), *instance->GetPathName(), *method_name));
		}
		this->p__ready_inject_args(FDevAtoms::from_type(instance->GetClass()).method_of(method_name));
		TSharedPtr<FDevReflectionFunction, ESPMode::NotThreadSafe> invoker = FDevReflections::for_method(instance, method_name);
		this->p__proxy_invoke(invoker);
	}
	public:
	/**
	 * インスタンスを代替生成
	 * @param uclass クラスの型情報
	 * @return インスタンス
	 */
	UObject* factory(UClass* uclass) override {
		return this->p__resolve_via_uclass(uclass);
	}
	// endregion
	// region シンボル登録・解除
	public:
	/**
	 * シンボルを登録
	 * @param symbol シンボル
	 * @param injector クラス/関数の型情報/インスタンス
	 * @throw Conflict 登録済みのシンボルを指定
	 * @throw InvalidArguments クラス/関数/インスタンス以外を指定
	 */
	UFUNCTION()
	void bind(UClass* symbol, UObject* injector) {
		if (this->can_resolve(symbol)) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::Conflict]: %s, %s"), TEXT("UFDevDI::bind"), *symbol->GetName()));
		} else if (!(Cast<UClass>(injector) || Cast<UFunction>(injector) || !Cast<UStruct>(injector))) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::InvalidArguments]: %s, %s, %s"), TEXT("UFDevDI::bind"), *symbol->GetName(), *injector->GetPathName()));
		}
		this->p__injectors.Add(symbol, injector);
		log_info(Logs::Flags::locator, "[#locator] [UFDevDI::bind]: %s", *FString::Printf(TEXT("symbol: %s, injector: %s"), *symbol->GetName(), *injector->GetPathName()));
	}
	public:
	/**
	 * シンボルを解除
	 * @param symbol シンボル
	 */
	UFUNCTION()
	void unbind(UClass* symbol) {
		if (this->p__instances.Contains(symbol)) {
			this->p__try_unload(this->p__instances[symbol]);
			this->p__instances.Remove(symbol);
		}
		if (this->p__injectors.Contains(symbol)) {
			this->p__injectors.Remove(symbol);
		}
		log_info(Logs::Flags::locator, "[#locator] [UFDevDI::unbind]: %s", *FString::Printf(TEXT("symbol: %s"), *symbol->GetName()));
	}
	public:
	/**
	 * シンボルを再登録
	 * @param symbol シンボル
	 * @param injector クラス/関数の型情報/インスタンス
	 */
	UFUNCTION()
	void rebind(UClass* symbol, UObject* injector) {
		this->unbind(symbol);
		this->bind(symbol, injector);
	}
	public:
	/**
	 * 登録情報を全て削除
	 */
	UFUNCTION()
	void clear() {
		TArray<UClass*> symbols = [&]() -> TArray<UClass*> {
			TArray<UClass*> l_ret;
			this->p__injectors.GenerateKeyArray(l_ret);
			return l_ret;
		}();
		for (auto i = 0; i < symbols.Num(); i += 1) {
			int index = symbols.Num() - i - 1;
			this->unbind(symbols[index]);
		}
	}
	private:
	/**
	 * インスタンスのアンロードを試行
	 * @param instance インスタンス
	 */
	void p__try_unload(UObject* instance) {
		if (FDevAtoms::from_type(instance->GetClass()).has_method("unload")) {
			TSharedPtr<FDevReflectionFunction, ESPMode::NotThreadSafe> unload = FDevReflections::for_method(instance, "unload");
			unload->invoke();
		}
	}
	// endregion
	// region DIスタック
	public:
	/**
	 * 解決用ロケーターを紐付け
	 * @param resolver 解決用ロケーター
	 */
	void bind_resolver(UFDevLocator* resolver) {
		this->p__resolver = resolver;
	}
	// endregion
};
