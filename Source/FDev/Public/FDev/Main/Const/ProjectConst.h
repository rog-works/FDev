// @tranp.meta: {"version":"0.9.25","module":{"hash":"81fcf9e344d4284a34109d8b3b0a46e2","path":"FDev.Main.Const.ProjectConst"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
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
	public: inline static FString App = "FDev";
	public: inline static FString AppMain = "FDev.Main";
};
