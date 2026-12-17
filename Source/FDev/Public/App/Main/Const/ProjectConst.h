// @tranp.meta: {"version":"0.9.25","module":{"hash":"60e75cb984b9e722a87f293fb6e9ac8d","path":"App.Main.Const.ProjectConst"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
// #include "typing.h"
/**
 * アプリケーション定数
 */
class FDevProjectConst {
	public: inline static FString Name = "FDev";
	public: inline static TArray<FString> BoundaryPackages = {"/Script/FDev"};
};
/**
 * パッケージ定数
 */
class FDevPackageConst {
	public: inline static FString Script = "/Script";
	public: inline static FString Game = "/Game";
	public: inline static FString App = "App";
	public: inline static FString AppMain = "App.Main";
};
