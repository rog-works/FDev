// @tranp.meta: {"version":"0.9.26","module":{"hash":"5db8440459151a13a4c3148a252c8e01","path":"FDev.Main.Core.Reflection.Atom.AtomTraitFactory"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/ObjectMacros.h"
#include "FDev/Main/Core/Reflection/Atom/AtomConst.h"
#include "FDev/Main/Core/Reflection/Atom/AtomTrait.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitJson.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitPropArray.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitPropMap.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitPropObject.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitPropScalar.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitPropStruct.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitPropTypeVar.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitScalar.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitTypeFunction.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitTypeObject.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitTypeStruct.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitTypeTypeVar.h"
#include "FDev/Main/Core/Core.h"
#include "AtomTraitFactory.generated.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
/**
 * 型情報トレイトファクトリー
 */
class FDevAtomTraitFactory : public FDevIAtomTraitFactory {
	using FDevIAtomTraitFactory::FDevIAtomTraitFactory;
	public:
	/**
	 * 型情報トレイトを生成
	 * @param atom_type 型情報種別
	 * @return 型情報トレイト
	 */
	TSharedPtr<FDevAtomTrait, ESPMode::NotThreadSafe> create(FDevAtomTypes atom_type) override {
		if (atom_type == FDevAtomTypes::TypeStruct) {
			return MakeShared<FDevAtomTraitTypeStruct, ESPMode::NotThreadSafe>();
		} else if (atom_type == FDevAtomTypes::TypeObject) {
			return MakeShared<FDevAtomTraitTypeObject, ESPMode::NotThreadSafe>();
		} else if (atom_type == FDevAtomTypes::TypeFunction) {
			return MakeShared<FDevAtomTraitTypeFunction, ESPMode::NotThreadSafe>();
		} else if (atom_type == FDevAtomTypes::TypeTypeVar) {
			return MakeShared<FDevAtomTraitTypeTypeVar, ESPMode::NotThreadSafe>();
		} else if (atom_type == FDevAtomTypes::PropScalar) {
			return MakeShared<FDevAtomTraitPropScalar, ESPMode::NotThreadSafe>();
		} else if (atom_type == FDevAtomTypes::PropArray) {
			return MakeShared<FDevAtomTraitPropArray, ESPMode::NotThreadSafe>();
		} else if (atom_type == FDevAtomTypes::PropMap) {
			return MakeShared<FDevAtomTraitPropMap, ESPMode::NotThreadSafe>();
		} else if (atom_type == FDevAtomTypes::PropStruct) {
			return MakeShared<FDevAtomTraitPropStruct, ESPMode::NotThreadSafe>();
		} else if (atom_type == FDevAtomTypes::PropObject) {
			return MakeShared<FDevAtomTraitPropObject, ESPMode::NotThreadSafe>();
		} else if (atom_type == FDevAtomTypes::PropTypeVar) {
			return MakeShared<FDevAtomTraitPropTypeVar, ESPMode::NotThreadSafe>();
		} else if (atom_type == FDevAtomTypes::Json) {
			return MakeShared<FDevAtomTraitJson, ESPMode::NotThreadSafe>();
		} else if (atom_type == FDevAtomTypes::Scalar) {
			return MakeShared<FDevAtomTraitScalar, ESPMode::NotThreadSafe>();
		}
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::Never]: %s, %d"), TEXT("FDevAtomTraitFactory::create"), atom_type));
	}
};
/**
 * 型情報モジュールファクトリー
 */
UCLASS()
class FDEV_API UFDevAtomModuleFactory : public UFDevIAtomModuleFactory {
	GENERATED_BODY()
	public:
	/**
	 * 型情報トレイトファクトリーを生成
	 * @return 型情報トレイトファクトリー
	 */
	TSharedPtr<FDevIAtomTraitFactory, ESPMode::NotThreadSafe> factory() override {
		return MakeShared<FDevAtomTraitFactory, ESPMode::NotThreadSafe>();
	}
};
