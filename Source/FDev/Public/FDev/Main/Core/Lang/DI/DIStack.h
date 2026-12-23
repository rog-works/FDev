// @tranp.meta: {"version":"0.9.26","module":{"hash":"ba6c75ecf69de8339a51bbd338bf3b78","path":"FDev.Main.Core.Lang.DI.DIStack"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "UObject/ObjectMacros.h"
#include "FDev/Main/Core/Lang/Convertion.h"
#include "FDev/Main/Core/Lang/DI/DI.h"
#include "FDev/Main/Core/Lang/DI/Locator.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Core.h"
#include "DIStack.generated.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "tranp/app/lang/annotation.h"
// #include "compatible/lang/error.h"
// #include "compatible/lang/ood.h"
/**
 * DIスタック
 */
UCLASS()
class FDEV_API UFDevDIStack : public UFDevLocator {
	GENERATED_BODY()
	public: FFDevJson definitions;
	private: UFDevDIStack* p__parent;
	private: UPROPERTY() UFDevDI* p__di;
	public: int depth;
	public:
	/**
	 * インスタンスを生成
	 */
	UFDevDIStack() : UFDevLocator(), definitions(), p__parent(nullptr), p__di(nullptr), depth(0) {}
	public:
	/**
	 *
	 * @return シリアライズ表現
	 */
	FString ToString() {
		return FString::Printf(TEXT("<DIStack: #%d %s @ %p>"), this->depth, *this->GetPathName(), (this));
	}
	public:
	/**
	 * インスタンスを解放
	 */
	void release() {
		this->di()->release();
	}
	public:
	/**
	 * インスタンスを生成
	 * @param definitions DI定義
	 * @param outer 管理オブジェクト
	 * @return インスタンス
	 */
	static UFDevDIStack* from_definitions(FFDevJson definitions, UObject* outer) {
		UFDevDIStack* instance = NewObject<UFDevDIStack>(outer);
		instance->definitions = definitions;
		instance->p__parent = nullptr;
		instance->p__di = UFDevDI::from_symbols(instance->symbols_at(0), outer);
		instance->p__di->bind_resolver(instance);
		instance->p__di->bind(UFDevLocator::StaticClass(), instance);
		instance->depth = 0;
		return instance;
	}
	public:
	/**
	 * スタックを追加
	 * @param new_depth スタック深度
	 * @param outer 管理オブジェクト
	 * @return インスタンス
	 * @throw NotAllowed 不正なスタック深度を指定
	 */
	UFDevDIStack* stack(int new_depth, UObject* outer) {
		if (this->depth + 1 != new_depth) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s, %d"), TEXT("UFDevDIStack::stack"), *(*this).ToString(), new_depth));
		}
		UFDevDIStack* instance = NewObject<UFDevDIStack>(outer);
		instance->definitions = this->definitions;
		instance->p__parent = (this);
		instance->p__di = UFDevDI::from_symbols(this->symbols_at(new_depth), outer);
		instance->p__di->bind_resolver(instance);
		instance->p__di->bind(UFDevLocator::StaticClass(), instance);
		instance->depth = new_depth;
		return instance;
	}
	public:
	/**
	 *
	 * @return True = ルート要素
	 */
	bool is_root() {
		return this->p__parent == nullptr;
	}
	public:
	/**
	 *
	 * @return 親
	 */
	UFDevDIStack* parent() {
		return FDevsafe_obj(this->p__parent);
	}
	public:
	/**
	 *
	 * @return DI
	 */
	UFDevDI* di() {
		return FDevsafe_addr(this->p__di);
	}
	public:
	/**
	 * 深度に応じたシンボルマップを生成
	 * @param depth スタック深度
	 * @return シンボルマップ
	 */
	UFDevDI::SymbolMap symbols_at(int depth) {
		int stack_index = FMath::Min(depth, this->definitions["stack"].length() - 1);
		FFDevJson stack_defs = this->definitions["stack"].at(stack_index);
		TArray<int> symbol_indexs = [&]() -> TArray<int> {
			TArray<int> l_ret;
			for (auto& stack_def : stack_defs.entries()) {
				l_ret.Add(stack_def.as_int());
			}
			return l_ret;
		}();
		TArray<FFDevJson> entries = [&]() -> TArray<FFDevJson> {
			TArray<FFDevJson> l_ret;
			for (auto& index : symbol_indexs) {
				l_ret.Add(this->definitions["symbols"].at(index));
			}
			return l_ret;
		}();
		return [&]() -> TArray<TTuple<FString, FString>> {
			TArray<TTuple<FString, FString>> l_ret;
			for (auto& entry : entries) {
				l_ret.Add({entry.at(0).as_string(), entry.at(1).as_string()});
			}
			return l_ret;
		}();
	}
	public:
	/**
	 * シンボルを検索
	 * @param symbol_name クラス名
	 * @return シンボル | None
	 */
	UClass* find_symbol(const FString& symbol_name) override {
		UClass* symbol = this->di()->find_symbol(symbol_name);
		if (symbol) {
			return symbol;
		}
		symbol = !this->is_root() ? this->parent()->find_symbol(symbol_name) : nullptr;
		if (symbol) {
			return symbol;
		}
		return nullptr;
	}
	public:
	/**
	 * シンボル解決の可否を判定
	 * @param symbol クラスの型情報
	 * @return True = 出来る
	 */
	bool can_resolve(UClass* symbol) override {
		if (this->di()->can_resolve(symbol)) {
			return true;
		} else if (!this->is_root()) {
			return this->parent()->can_resolve(symbol);
		} else {
			return false;
		}
	}
	public:
	/**
	 * シンボルに紐づくインスタンスを解決
	 * @param symbol クラスの型情報
	 * @return 解決したインスタンス
	 * @throw OutOfBounds 未登録のシンボルを指定
	 */
	UObject* resolve(UClass* symbol) override {
		if (this->di()->can_resolve(symbol)) {
			return this->di()->resolve(symbol);
		} else if (!this->is_root()) {
			return this->parent()->resolve(symbol);
		} else {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::OutOfBounds]: %s, %s"), TEXT("UFDevDIStack::resolve"), *symbol->GetName()));
		}
	}
	public:
	/**
	 * メソッドを代替呼び出し
	 * @param instance インスタンス
	 * @param method_name メソッド名
	 * @throw InvalidArguments インスタンス以外を指定
	 */
	void invoke(UObject* instance, const FString& method_name) override {
		this->di()->invoke(instance, method_name);
	}
	public:
	/**
	 * インスタンスを代替生成
	 * @param uclass クラスの型情報
	 * @return インスタンス
	 * @note このメソッドで生成したインスタンスは都度生成される
	 */
	UObject* factory(UClass* uclass) override {
		return this->di()->factory(uclass);
	}
	public:
	/**
	 * シンボルを登録
	 * @param symbol シンボル
	 * @param injector クラス/関数の型情報/インスタンス
	 * @throw Conflict 登録済みのシンボルを指定
	 * @throw InvalidArguments クラス/関数/インスタンス以外を指定
	 */
	void bind_proxy(UClass* symbol, UObject* injector) {
		this->di()->bind(symbol, injector);
	}
};
