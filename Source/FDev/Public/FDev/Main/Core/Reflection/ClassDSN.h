// @tranp.meta: {"version":"0.9.26","module":{"hash":"00ed3b5bdc215530219e7b6228598c59","path":"FDev.Main.Core.Reflection.ClassDSN"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "Misc/App.h"
#include "Templates/Casts.h"
#include "UObject/Object.h"
#include "FDev/Main/Const/FDevConst.h"
#include "FDev/Main/Const/PackageConst.h"
#include "FDev/Main/Const/ProjectConst.h"
#include "FDev/Main/Core/Lang/Convertion.h"
#include "FDev/Main/Core/Lang/DSN/DSN.h"
#include "FDev/Main/Core/Core.h"
// #include "types.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
// #include "compatible/lang/ood.h"
/**
 * クラス(構造体・クラス・関数)のDSNを管理
 * @note
 * ```
 * ### 書式
 * * '{module_path or asset_path}#{type_name}.{method_name}'
 * ### 例
 * * Python: 'App.Main.App.Actor.MyActor#MyActor.func'
 * * C++: '/Script/MyProject#MyActor.func'
 * * BP: '/Game/actor#BPActor.func'
 * ### プロジェクト名の補完ルール
 * * 'App.Main': '{ProjectName}'
 * * 'App.Editor': '{ProjectName}Editor'
 * * 'UMG': 'UMG'
 * ```
 */
class FDevClassDSN {
	private: inline static TMap<FString, TSharedPtr<FDevClassDSN, ESPMode::NotThreadSafe>> p__FromDSNs = {};
	private: inline static TMap<UStruct*, TSharedPtr<FDevClassDSN, ESPMode::NotThreadSafe>> p__FromUTypes = {};
	private: inline static TMap<FString, TSharedPtr<FDevClassDSN, ESPMode::NotThreadSafe>> p__FromModulePaths = {};
	private: inline static TMap<int, UStruct*> p__HashToUTypes = {};
	public: FString dsn;
	private: int p__hash;
	public:
	/**
	 * インスタンスを初期化
	 * @param dsn DSN
	 */
	FDevClassDSN(const FString& dsn) : dsn(dsn), p__hash(GetTypeHash(dsn)) {}
	public:
	/**
	 *
	 * @return シリアライズ表現
	 */
	FString ToString() const {
		return FString::Printf(TEXT("<ClassDSN: \"%s\">"), *this->dsn);
	}
	// region ファクトリー
	public:
	/**
	 *
	 * @param dsn DSN
	 * @return インスタンス @immutable
	 */
	static const FDevClassDSN& from_dsn(const FString& dsn) {
		if ((!FDevClassDSN::p__FromDSNs.Contains(dsn))) {
			FDevClassDSN::p__FromDSNs.Add(dsn, MakeShared<FDevClassDSN, ESPMode::NotThreadSafe>(dsn));
		}
		return (*(FDevClassDSN::p__FromDSNs[dsn]));
	}
	// class_method from_type
	public:
	/**
	 *
	 * @param utype 型情報
	 * @return インスタンス @immutable
	 */
	static const FDevClassDSN& from_type(UStruct* utype) {
		if ((!FDevClassDSN::p__FromUTypes.Contains(utype))) {
			auto [asset_path, type_name] = FDevClassDSN::break_path_name(utype->GetPathName());
			if (Cast<UFunction>(utype)) {
				FDevClassDSN::p__FromUTypes.Add(utype, MakeShared<FDevClassDSN, ESPMode::NotThreadSafe>(FDevClassDSN::joined(asset_path, type_name, utype->GetName())));
			} else {
				FDevClassDSN::p__FromUTypes.Add(utype, MakeShared<FDevClassDSN, ESPMode::NotThreadSafe>(FDevClassDSN::joined(asset_path, type_name)));
			}
		}
		return (*(FDevClassDSN::p__FromUTypes[utype]));
	}
	public:
	/**
	 *
	 * @param module_path モジュールパス
	 * @return インスタンス @immutable
	 */
	static const FDevClassDSN& from_module_path(const FString& module_path) {
		if ((!FDevClassDSN::p__FromModulePaths.Contains(module_path))) {
			FDevClassDSN::p__FromModulePaths.Add(module_path, MakeShared<FDevClassDSN, ESPMode::NotThreadSafe>(FDevClassDSN::joined(FDevDSN::pad_right(module_path, 1), FDevDSN::last(module_path))));
		}
		return (*(FDevClassDSN::p__FromModulePaths[module_path]));
	}
	// endregion
	// region ファクトリー/Python専用
	// class_method type_of
	// class_method method_of
	// class_method from_asset_src
	// class_method from_asset_path
	// endregion
	// region タイプ解決
	// method resolve_type
	public:
	/**
	 * @see resolve_type
	 */
	UStruct* resolve_type() const {
		if ((!FDevClassDSN::p__HashToUTypes.Contains(this->p__hash))) {
			auto [asset_path, type_name, method_name] = FDevClassDSN::break_dsn(this->dsn);
			TSoftObjectPtr<UStruct> resolver{FSoftObjectPath(FDevClassDSN::build_ue_class_path(asset_path, type_name, method_name))};
			UStruct* utype = resolver.LoadSynchronous();
			if (!utype) {
				FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
				throw CoreError(FString::Printf(TEXT("[Errors::NotFound]: %s, %s"), TEXT("FDevClassDSN::resolve_type"), *(*this).ToString()));
			}
			FDevClassDSN::p__HashToUTypes.Add(this->p__hash, utype);
		}
		return FDevClassDSN::p__HashToUTypes[this->p__hash];
	}
	public:
	/**
	 *
	 * @return クラスの型情報
	 * @note @see resolve_type
	 */
	UClass* resolve_class() const {
		return CastChecked<UClass>(this->resolve_type());
	}
	// endregion
	// region DSN操作
	public:
	/**
	 *
	 * @param dsn DSN
	 * @return (アセットパス, 型名, メソッド名)
	 */
	static TTuple<FString, FString, FString> break_dsn(const FString& dsn) {
		int begin_type = dsn.Find(TEXT("#"));
		int begin_method = dsn.Find(TEXT("."), ESearchCase::IgnoreCase, ESearchDir::FromStart, begin_type + 1);
		FString asset_path = dsn.Mid(0, begin_type);
		FString type_name = begin_method > 0 ? dsn.Mid(begin_type + 1, begin_method - (begin_type + 1)) : dsn.Mid(begin_type + 1, dsn.Len() - (begin_type + 1));
		FString method_name = begin_method > 0 ? dsn.Mid(begin_method + 1, dsn.Len() - (begin_method + 1)) : "";
		if (asset_path.StartsWith("/")) {
			return {asset_path, type_name, method_name};
		} else if (asset_path.StartsWith(FDevProjectConst::AppMain)) {
			return {FDevDSN::joined(FDevPackageConst::Script, FApp::GetProjectName(), "/"), type_name, method_name};
		} else if (asset_path.StartsWith(FDevProjectConst::AppRoot)) {
			return {FDevDSN::joined(FDevPackageConst::Script, FDevDSN::joined(FApp::GetProjectName(), FDevDSN::pick(asset_path, 1), ""), "/"), type_name, method_name};
		} else if (asset_path.StartsWith(FDevFDevConst::FDevMain)) {
			return {FDevDSN::joined(FDevPackageConst::Script, FDevFDevConst::FDevRoot, "/"), type_name, method_name};
		} else if (asset_path.StartsWith(FDevFDevConst::FDevRoot)) {
			return {FDevDSN::joined(FDevPackageConst::Script, FDevDSN::joined(FDevFDevConst::FDevRoot, FDevDSN::pick(asset_path, 1), ""), "/"), type_name, method_name};
		} else {
			return {FDevDSN::joined(FDevPackageConst::Script, FDevDSN::pick(asset_path, 1), "/"), type_name, method_name};
		}
	}
	public:
	/**
	 *
	 * @param path_name 型情報のDSN
	 * @return (アセットパス, 型名)
	 */
	static TTuple<FString, FString> break_path_name(const FString& path_name) {
		if (path_name.StartsWith(FDevPackageConst::Script)) {
			int begin_project = path_name.Find(TEXT("/"), ESearchCase::IgnoreCase, ESearchDir::FromEnd);
			int begin_type = path_name.Find(TEXT("."), ESearchCase::IgnoreCase, ESearchDir::FromStart, begin_project);
			int begin_method = path_name.Find(TEXT(":"), ESearchCase::IgnoreCase, ESearchDir::FromStart, begin_type);
			if (begin_method > 0) {
				return {path_name.Mid(0, begin_type), path_name.Mid(begin_type + 1, begin_method - (begin_type + 1))};
			} else {
				return {path_name.Mid(0, begin_type), path_name.Mid(begin_type + 1, path_name.Len() - (begin_type + 1))};
			}
		} else {
			int begin_type = path_name.Find(TEXT("/"), ESearchCase::IgnoreCase, ESearchDir::FromEnd);
			int end_type = path_name.Find(TEXT("."), ESearchCase::IgnoreCase, ESearchDir::FromStart, begin_type);
			return {path_name.Mid(0, begin_type), path_name.Mid(begin_type + 1, end_type - (begin_type + 1))};
		}
	}
	public:
	/**
	 * 各要素を結合してDSNを生成
	 * @param module_path モジュールパス
	 * @param type_name 型の名前
	 * @param method_name メソッド名 (default = '')
	 * @return DSN
	 */
	static FString joined(const FString& module_path, const FString& type_name, const FString& method_name = "") {
		if (method_name.Len() > 0) {
			return FString::Printf(TEXT("%s#%s.%s"), *module_path, *type_name, *method_name);
		} else {
			return FString::Printf(TEXT("%s#%s"), *module_path, *type_name);
		}
	}
	public:
	/**
	 * クラスのアセットパスを生成
	 * @param asset_path アセットパス
	 * @param type_name 型の名前
	 * @param method_name メソッド名 (default = '')
	 * @return クラスのアセットパス
	 */
	static FString build_ue_class_path(const FString& asset_path, const FString& type_name, const FString& method_name) {
		if (asset_path.StartsWith(FDevFDevConst::FDevScript)) {
			if (method_name.Len() > 0) {
				return FString::Printf(TEXT("Class '%s.%s%s:%s'"), *asset_path, *FDevFDevConst::FDevRoot, *type_name, *method_name);
			} else {
				return FString::Printf(TEXT("Class '%s.%s%s'"), *asset_path, *FDevFDevConst::FDevRoot, *type_name);
			}
		} else if (asset_path.StartsWith(FDevPackageConst::Script)) {
			if (method_name.Len() > 0) {
				return FString::Printf(TEXT("Class '%s.%s:%s'"), *asset_path, *type_name, *method_name);
			} else {
				return FString::Printf(TEXT("Class '%s.%s'"), *asset_path, *type_name);
			}
		} else {
			if (method_name.Len() > 0) {
				return FString::Printf(TEXT("Class '%s/%s_C:%s'"), *asset_path, *FDevDSN::joined(type_name, type_name), *method_name);
			} else {
				return FString::Printf(TEXT("Class '%s/%s_C'"), *asset_path, *FDevDSN::joined(type_name, type_name));
			}
		}
	}
	// endregion
};
