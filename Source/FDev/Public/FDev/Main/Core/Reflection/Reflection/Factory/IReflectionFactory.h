// @tranp.meta: {"version":"0.9.26","module":{"hash":"fcc6cdbc4ed5b32e942640675aabec19","path":"FDev.Main.Core.Reflection.Reflection.Factory.IReflectionFactory"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "UObject/ObjectMacros.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Lang/Json/JsonEntry.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Entity/EntityScalar.h"
#include "FDev/Main/Core/Reflection/Entity/ICppClass.h"
#include "FDev/Main/Core/Reflection/Reflection/IReflection.h"
#include "FDev/Main/Core/Reflection/Reflection/Operation/IReflectionOperation.h"
#include "FDev/Main/Core/Core.h"
#include "IReflectionFactory.generated.h"
// #include "abc.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
/**
 * リフレクションファクトリー
 */
class FDevIReflectionFactory {
	public:
	/**
	 * オブジェクトからリフレクションを生成
	 * @param obj オブジェクト
	 * @return リフレクション
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> from_object(UObject* obj) = 0;
	public:
	/**
	 * クラスの型情報からリフレクションを生成
	 * @param uclass クラスの型情報
	 * @return リフレクション
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> from_uclass(UClass* uclass) = 0;
	public:
	/**
	 * JSONからリフレクションを生成
	 * @param json JSON
	 * @return リフレクション
	 * @throw IncompatibleConvertion スカラー型を指定
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> from_json(FFDevJson json) = 0;
	public:
	/**
	 * JSONからリフレクションを生成
	 * @param entity JSONエントリー
	 * @return リフレクション
	 * @throw IncompatibleConvertion スカラー型を指定
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> from_json_entity(TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> entity) = 0;
	public:
	/**
	 * スカラー(実体)からリフレクションを生成
	 * @param entity スカラー(実体) @immutable
	 * @return リフレクション
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> from_scalar(const FDevEntityScalar& entity) = 0;
	public:
	/**
	 * C++クラスからリフレクションを生成
	 * @param entity C++クラス
	 * @return リフレクション
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> from_cpp_class(TSharedPtr<FDevICppClass, ESPMode::NotThreadSafe> entity) = 0;
	public:
	/**
	 * JSONからインスタンスを復元
	 * @param json JSON
	 * @param outer 管理オブジェクト (default = None)
	 * @return オブジェクト
	 * @throw InvalidArguments 不正なJSONを指定
	 * @note 復元用のキーに保存されたクラスDSNからインスタンスを復元 @see FDev.Main.Core.Reflection.Reflection.Impl.ReflectionObject.to_json
	 */
	virtual UObject* restore(FFDevJson json, UObject* outer = nullptr) = 0;
	public:
	/**
	 * リフレクションを生成(クラス/構造体の属性)
	 * @param parent 親のインスタンス
	 * @param atom 型情報(配下要素) @immutable
	 * @return リフレクション
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_attr(FDevIReflection* parent, const FDevAtom& atom) = 0;
	public:
	/**
	 * リフレクションを生成(JSONの属性)
	 * @param parent 親のインスタンス
	 * @param atom 型情報(配下要素) @immutable
	 * @param json JSON
	 * @return リフレクション
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_json_attr(FDevIReflection* parent, const FDevAtom& atom, FFDevJson json) = 0;
	public:
	/**
	 * リフレクションを生成(リスト/連想配列の値)
	 * @param parent 親のインスタンス
	 * @param atom 型情報(値の配下要素) @immutable
	 * @param index インデックス
	 * @return リフレクション
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_element(FDevIReflection* parent, const FDevAtom& atom, int index) = 0;
	public:
	/**
	 * リフレクションを生成(連想配列のキー)
	 * @param parent 親のインスタンス
	 * @param atom 型情報(キーの配下要素) @immutable
	 * @param index インデックス
	 * @return リフレクション
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_key(FDevIReflection* parent, const FDevAtom& atom, int index) = 0;
	public:
	/**
	 * リフレクションを生成(メソッド)
	 * @param parent 親のインスタンス
	 * @param atom 型情報(関数) @immutable
	 * @return リフレクション
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_method(FDevIReflection* parent, const FDevAtom& atom) = 0;
	public:
	/**
	 * リフレクションを生成(スタティックメソッド)
	 * @param atom 型情報(関数) @immutable
	 * @return リフレクション
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_static_method(const FDevAtom& atom) = 0;
	public:
	/**
	 * リフレクションを生成(関数の戻り値)
	 * @param parent 親のインスタンス(関数)
	 * @param atom 型情報(配下要素) @immutable
	 * @return リフレクション
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_result(FDevIReflection* parent, const FDevAtom& atom) = 0;
};
/**
 * リフレクションモジュールファクトリー(インターフェイス)
 */
UCLASS(Abstract)
class FDEV_API UFDevIReflectionModuleFactory : public UObject {
	GENERATED_BODY()
	public:
	/**
	 *
	 * @return リフレクションファクトリー
	 */
	virtual TSharedPtr<FDevIReflectionFactory, ESPMode::NotThreadSafe> factory() {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(TEXT("[Errors::MustBeImplemented]:"));
	}
	public:
	/**
	 *
	 * @return 演算モジュール(リフレクション)
	 */
	virtual TSharedPtr<FDevIReflectionOperation<FDevIReflection>, ESPMode::NotThreadSafe> operation() {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(TEXT("[Errors::MustBeImplemented]:"));
	}
};
