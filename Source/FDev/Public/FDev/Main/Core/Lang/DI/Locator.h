// @tranp.meta: {"version":"0.9.26","module":{"hash":"6f8cbe23bd42a9ed605486b6f5a8a9de","path":"FDev.Main.Core.Lang.DI.Locator"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "UObject/ObjectMacros.h"
#include "FDev/Main/Core/Core.h"
#include "Locator.generated.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
// class FDevInjectionProtocol
/**
 * サービスロケーター
 */
UCLASS(Abstract, BlueprintType)
class FDEV_API UFDevLocator : public UObject {
	GENERATED_BODY()
	public:
	/**
	 * シンボルを検索
	 * @param symbol_name クラス名
	 * @return シンボル | None
	 */
	UFUNCTION()
	virtual UClass* find_symbol(const FString& symbol_name) {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(TEXT("[Errors::MustBeImplemented]:"));
	}
	public:
	/**
	 * シンボル解決の可否を判定
	 * @param symbol クラスの型情報
	 * @return True = 出来る
	 */
	UFUNCTION()
	virtual bool can_resolve(UClass* symbol) {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(TEXT("[Errors::MustBeImplemented]:"));
	}
	public:
	/**
	 * シンボルに紐づくインスタンスを解決
	 * @param symbol クラスの型情報
	 * @return 解決したインスタンス
	 * @throw OutOfBounds 未登録のシンボルを指定
	 */
	UFUNCTION()
	virtual UObject* resolve(UClass* symbol) {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(TEXT("[Errors::MustBeImplemented]:"));
	}
	public:
	/**
	 * シンボルに紐づくインスタンスを解決
	 * @param symbol_type クラスの型
	 * @return 解決したインスタンス
	 * @throw OutOfBounds 未登録のシンボルを指定
	 */
	template<typename T_Obj>
	T_Obj* resolve_of() {
		return static_cast<T_Obj*>(this->resolve(T_Obj::StaticClass()));
	}
	public:
	/**
	 * 注入メソッドを代替呼び出し
	 * @param instance インスタンス
	 * @throw InvalidArguments インスタンス以外を指定
	 */
	UFUNCTION()
	void inject(UObject* instance) {
		this->invoke(instance, "injection");
	}
	public:
	/**
	 * メソッドを代替呼び出し
	 * @param instance インスタンス
	 * @param method_name メソッド名
	 * @throw InvalidArguments インスタンス以外を指定
	 */
	UFUNCTION()
	virtual void invoke(UObject* instance, const FString& method_name) {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(TEXT("[Errors::MustBeImplemented]:"));
	}
	public:
	/**
	 * インスタンスを代替生成
	 * @param uclass クラスの型情報
	 * @return インスタンス
	 * @note このメソッドで生成したインスタンスは都度生成される
	 */
	UFUNCTION()
	virtual UObject* factory(UClass* uclass) {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(TEXT("[Errors::MustBeImplemented]:"));
	}
	public:
	/**
	 * インスタンスを代替生成
	 * @param returned_type クラスの型
	 * @return インスタンス
	 */
	template<typename T_Obj>
	T_Obj* factory_of() {
		return static_cast<T_Obj*>(this->factory(T_Obj::StaticClass()));
	}
};
