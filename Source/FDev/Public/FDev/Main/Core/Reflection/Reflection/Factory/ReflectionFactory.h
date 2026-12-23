// @tranp.meta: {"version":"0.9.26","module":{"hash":"2655c26fe0e4d7da521350e5d16eded6","path":"FDev.Main.Core.Reflection.Reflection.Factory.ReflectionFactory"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Lang/Json/JsonEntry.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/Atoms.h"
#include "FDev/Main/Core/Reflection/ClassDSN.h"
#include "FDev/Main/Core/Reflection/Entity/CppClassDTO.h"
#include "FDev/Main/Core/Reflection/Entity/EntityScalar.h"
#include "FDev/Main/Core/Reflection/Entity/ICppClass.h"
#include "FDev/Main/Core/Reflection/Reflection/Factory/IReflectionFactory.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionArray.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionFunction.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionMap.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionObject.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionScalar.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionStruct.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionTypeVar.h"
#include "FDev/Main/Core/Reflection/Reflection/IReflection.h"
#include "FDev/Main/Core/Reflection/Reflection/Reflection.h"
#include "FDev/Main/Core/Core.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
/**
 * リフレクションファクトリー
 */
class FDevReflectionFactory : public FDevIReflectionFactory {
	using FDevIReflectionFactory::FDevIReflectionFactory;
	public:
	/**
	 * オブジェクトからリフレクションを生成
	 * @param obj オブジェクト
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> from_object(UObject* obj) override {
		const FDevAtom& atom = FDevAtoms::from_type(obj->GetClass());
		TSharedPtr<FDevReflection, ESPMode::NotThreadSafe> reflection = this->p__new(atom.classification());
		reflection->init_root(atom, obj);
		return reflection;
	}
	public:
	/**
	 * クラスの型情報からリフレクションを生成
	 * @param uclass クラスの型情報
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> from_uclass(UClass* uclass) override {
		const FDevAtom& atom = FDevAtoms::from_type_var(uclass);
		TSharedPtr<FDevReflection, ESPMode::NotThreadSafe> reflection = this->p__new(atom.classification());
		reflection->init_root(atom, uclass);
		return reflection;
	}
	public:
	/**
	 * JSONからリフレクションを生成
	 * @param json JSON
	 * @return リフレクション
	 * @throw IncompatibleConvertion スカラー型を指定
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> from_json(FFDevJson json) override {
		if (json.is_scalar()) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::IncompatibleConvertion]: %s"), *(json).ToString()));
		}
		const FDevAtom& atom = FDevAtoms::from_json(json);
		TSharedPtr<FDevReflection, ESPMode::NotThreadSafe> reflection = this->p__new(atom.classification());
		reflection->init_json_root(atom, json);
		return reflection;
	}
	public:
	/**
	 * JSONからリフレクションを生成
	 * @param entity JSONエントリー
	 * @return リフレクション
	 * @throw IncompatibleConvertion スカラー型を指定
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> from_json_entity(TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> entity) override {
		FFDevJson json{(entity).Get()};
		if (json.is_scalar()) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::IncompatibleConvertion]: %s"), *(json).ToString()));
		}
		const FDevAtom& atom = FDevAtoms::from_json(json);
		TSharedPtr<FDevReflection, ESPMode::NotThreadSafe> reflection = this->p__new(atom.classification());
		reflection->init_json_entity(atom, entity);
		return reflection;
	}
	public:
	/**
	 * スカラー(実体)からリフレクションを生成
	 * @param entity スカラー(実体) @immutable
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> from_scalar(const FDevEntityScalar& entity) override {
		const FDevAtom& atom = FDevAtoms::from_scalar(entity.scalar());
		TSharedPtr<FDevReflection, ESPMode::NotThreadSafe> reflection = this->p__new(atom.classification());
		reflection->init_scalar(atom, entity);
		return reflection;
	}
	public:
	/**
	 * C++クラスからリフレクションを生成
	 * @param entity C++クラス
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> from_cpp_class(TSharedPtr<FDevICppClass, ESPMode::NotThreadSafe> entity) override {
		const FDevAtom& atom = FDevAtoms::from_type(FFDevCppClassDTO::StaticStruct());
		TSharedPtr<FDevReflection, ESPMode::NotThreadSafe> reflection = this->p__new(atom.classification());
		reflection->init_dto(atom, entity);
		return reflection;
	}
	public:
	/**
	 * JSONからインスタンスを復元
	 * @param json JSON
	 * @param outer 管理オブジェクト (default = None)
	 * @return オブジェクト
	 * @throw InvalidArguments 不正なJSONを指定
	 * @note 復元用のキーに保存されたクラスDSNからインスタンスを復元 @see FDev.Main.Core.Reflection.Reflection.Impl.ReflectionObject.to_json
	 */
	UObject* restore(FFDevJson json, UObject* outer = nullptr) override {
		if (!json.has_key("__class__")) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::InvalidArguments]: %s, %s"), TEXT("FDevReflectionFactory::restore"), *(json).ToString()));
		}
		UObject* outer_ = outer ? outer : GetTransientPackage();
		UClass* uclass = FDevClassDSN::from_dsn(json["__class__"].as_string()).resolve_class();
		UObject* obj = NewObject<UObject>(outer_, uclass);
		TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> obj_ref = this->from_object(obj);
		obj_ref->from_json(json);
		return obj;
	}
	public:
	/**
	 * リフレクションを生成(クラス/構造体の属性)
	 * @param parent 親のインスタンス
	 * @param atom 型情報(配下要素) @immutable
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_attr(FDevIReflection* parent, const FDevAtom& atom) override {
		TSharedPtr<FDevReflection, ESPMode::NotThreadSafe> reflection = this->p__new(atom.classification());
		reflection->init_attr(atom, static_cast<FDevReflection*>(parent));
		return reflection;
	}
	public:
	/**
	 * リフレクションを生成(JSONの属性)
	 * @param parent 親のインスタンス
	 * @param atom 型情報(配下要素) @immutable
	 * @param json JSON
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_json_attr(FDevIReflection* parent, const FDevAtom& atom, FFDevJson json) override {
		TSharedPtr<FDevReflection, ESPMode::NotThreadSafe> reflection = this->p__new(atom.classification());
		reflection->init_json_attr(atom, static_cast<FDevReflection*>(parent), json);
		return reflection;
	}
	public:
	/**
	 * リフレクションを生成(リスト/連想配列の値)
	 * @param parent 親のインスタンス
	 * @param atom 型情報(値の配下要素) @immutable
	 * @param index インデックス
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_element(FDevIReflection* parent, const FDevAtom& atom, int index) override {
		TSharedPtr<FDevReflection, ESPMode::NotThreadSafe> reflection = this->p__new(atom.classification());
		reflection->init_element(atom, static_cast<FDevReflection*>(parent), index);
		return reflection;
	}
	public:
	/**
	 * リフレクションを生成(連想配列のキー)
	 * @param parent 親のインスタンス
	 * @param atom 型情報(キーの配下要素) @immutable
	 * @param index インデックス
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_key(FDevIReflection* parent, const FDevAtom& atom, int index) override {
		TSharedPtr<FDevReflection, ESPMode::NotThreadSafe> reflection = this->p__new(atom.classification());
		reflection->init_key(atom, static_cast<FDevReflection*>(parent), index);
		return reflection;
	}
	public:
	/**
	 * リフレクションを生成(メソッド)
	 * @param parent 親のインスタンス
	 * @param atom 型情報(関数) @immutable
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_method(FDevIReflection* parent, const FDevAtom& atom) override {
		TSharedPtr<FDevReflection, ESPMode::NotThreadSafe> reflection = this->p__new(atom.classification());
		reflection->init_method(atom, static_cast<FDevReflection*>(parent));
		return reflection;
	}
	public:
	/**
	 * リフレクションを生成(スタティックメソッド)
	 * @param atom 型情報(関数) @immutable
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_static_method(const FDevAtom& atom) override {
		TSharedPtr<FDevReflection, ESPMode::NotThreadSafe> reflection = this->p__new(atom.classification());
		reflection->init_static_method(atom);
		return reflection;
	}
	public:
	/**
	 * リフレクションを生成(関数の戻り値)
	 * @param parent 親のインスタンス(関数)
	 * @param atom 型情報(配下要素) @immutable
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_result(FDevIReflection* parent, const FDevAtom& atom) override {
		TSharedPtr<FDevReflection, ESPMode::NotThreadSafe> reflection = this->p__new(atom.classification());
		reflection->init_result(atom, static_cast<FDevReflection*>(parent));
		return reflection;
	}
	private:
	/**
	 * リフレクションを生成
	 * @param classification 型の種別
	 * @param outer 管理オブジェクト
	 * @return リフレクション
	 */
	TSharedPtr<FDevReflection, ESPMode::NotThreadSafe> p__new(EFDevClassifications classification) {
		if (classification == EFDevClassifications::Scalar) {
			return MakeShared<FDevReflectionScalar, ESPMode::NotThreadSafe>();
		} else if (classification == EFDevClassifications::Array) {
			return MakeShared<FDevReflectionArray, ESPMode::NotThreadSafe>();
		} else if (classification == EFDevClassifications::Map) {
			return MakeShared<FDevReflectionMap, ESPMode::NotThreadSafe>();
		} else if (classification == EFDevClassifications::Struct) {
			return MakeShared<FDevReflectionStruct, ESPMode::NotThreadSafe>();
		} else if (classification == EFDevClassifications::Object) {
			return MakeShared<FDevReflectionObject, ESPMode::NotThreadSafe>();
		} else if (classification == EFDevClassifications::Function) {
			return MakeShared<FDevReflectionFunction, ESPMode::NotThreadSafe>();
		} else if (classification == EFDevClassifications::TypeVar) {
			return MakeShared<FDevReflectionTypeVar, ESPMode::NotThreadSafe>();
		}
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::Never]: %s, %d"), TEXT("FDevReflectionFactory::p__new"), classification));
	}
};
