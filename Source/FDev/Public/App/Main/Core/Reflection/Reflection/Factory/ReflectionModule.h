// @tranp.meta: {"version":"0.9.25","module":{"hash":"74df5afffbfc5a3600434842592489ba","path":"App.Main.Core.Reflection.Reflection.Factory.ReflectionModule"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/ObjectMacros.h"
#include "App/Main/Core/Reflection/Reflection/Factory/IReflectionFactory.h"
#include "App/Main/Core/Reflection/Reflection/Factory/ReflectionFactory.h"
#include "App/Main/Core/Reflection/Reflection/IReflection.h"
#include "App/Main/Core/Reflection/Reflection/Operation/IReflectionOperation.h"
#include "App/Main/Core/Reflection/Reflection/Operation/ReflectionOperation.h"
#include "ReflectionModule.generated.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
/**
 * リフレクションモジュールファクトリー
 */
UCLASS()
class FDEV_API UFDevReflectionModuleFactory : public UFDevIReflectionModuleFactory {
	GENERATED_BODY()
	public:
	/**
	 *
	 * @return リフレクションファクトリー
	 */
	TSharedPtr<FDevIReflectionFactory, ESPMode::NotThreadSafe> factory() override {
		return MakeShared<FDevReflectionFactory, ESPMode::NotThreadSafe>();
	}
	public:
	/**
	 *
	 * @return 演算モジュール(リフレクション)
	 */
	TSharedPtr<FDevIReflectionOperation<FDevIReflection>, ESPMode::NotThreadSafe> operation() override {
		return MakeShared<FDevReflectionOperation, ESPMode::NotThreadSafe>();
	}
};
