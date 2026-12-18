// @tranp.meta: {"version":"0.9.25","module":{"hash":"b8ece4af0ee74470c4d13f1246348c8f","path":"FDev.Main.Core.Reflection.Reflection.Reflections"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Lang/Json/JsonEntry.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Entity/EntityScalar.h"
#include "FDev/Main/Core/Reflection/Entity/ICppClass.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionFunction.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionObject.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionTypeVar.h"
#include "FDev/Main/Core/Reflection/Reflection/IReflection.h"
#include "FDev/Main/Core/Reflection/Reflection/Reflection.h"
#include "UObject/Object.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
/**
 * リフレクションプロバイダー
 * @note CSPの型変換コストを軽減するため、Object/TypeVar/Function以外はIReflectionで返却 ※具象型で返すことに実用性がないため
 */
class FDevReflections {
	public:
	/**
	 * オブジェクトからリフレクションを生成
	 * @param obj オブジェクト
	 * @return リフレクション(オブジェクト)
	 */
	static TSharedPtr<FDevReflectionObject, ESPMode::NotThreadSafe> from_object(UObject* obj) {
		return StaticCastSharedPtr<FDevReflectionObject>(FDevReflection::factory()->from_object(obj));
	}
	public:
	/**
	 * クラスの型情報からリフレクションを生成
	 * @param uclass クラスの型情報
	 * @return リフレクション(タイプ変数)
	 */
	static TSharedPtr<FDevReflectionTypeVar, ESPMode::NotThreadSafe> from_uclass(UClass* uclass) {
		return StaticCastSharedPtr<FDevReflectionTypeVar>(FDevReflection::factory()->from_uclass(uclass));
	}
	public:
	/**
	 * JSONからリフレクションを生成
	 * @param json JSON
	 * @return リフレクション(構造体)
	 * @throw IncompatibleConvertion スカラー型を指定
	 */
	static TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> from_json(FFDevJson json) {
		return FDevReflection::factory()->from_json(json);
	}
	public:
	/**
	 * JSONエントリーからリフレクションを生成
	 * @param entity JSONエントリー
	 * @return リフレクション(構造体)
	 * @throw IncompatibleConvertion スカラー型を指定
	 */
	static TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> from_json_entity(TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> entity) {
		return FDevReflection::factory()->from_json_entity(entity);
	}
	public:
	/**
	 * スカラーからリフレクションを生成
	 * @param entity スカラー(実体) @immutable
	 * @return リフレクション(スカラー)
	 */
	static TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> from_scalar(const FDevEntityScalar& entity) {
		return FDevReflection::factory()->from_scalar(entity);
	}
	public:
	/**
	 * C++クラスからリフレクションを生成
	 * @param entity C++クラス
	 * @return リフレクション(構造体)
	 */
	static TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> from_cpp_class(TSharedPtr<FDevICppClass, ESPMode::NotThreadSafe> entity) {
		return FDevReflection::factory()->from_cpp_class(entity);
	}
	public:
	/**
	 * レシーバーとメソッド名からリフレクション(関数)を生成
	 * @param receiver レシーバー
	 * @param method_name メソッド名
	 * @return リフレクション(関数)
	 */
	static TSharedPtr<FDevReflectionFunction, ESPMode::NotThreadSafe> for_method(UObject* receiver, const FString& method_name) {
		return FDevReflections::from_object(receiver)->invocation(method_name);
	}
	public:
	/**
	 * 型情報からリフレクション(関数)を生成
	 * @param atom 型情報(関数) @immutable
	 * @return リフレクション(関数)
	 */
	static TSharedPtr<FDevReflectionFunction, ESPMode::NotThreadSafe> for_static_method(const FDevAtom& atom) {
		return StaticCastSharedPtr<FDevReflectionFunction>(FDevReflection::factory()->new_static_method(atom));
	}
	public:
	/**
	 * JSONからインスタンスを復元
	 * @param json JSON
	 * @param outer 管理オブジェクト (default = None)
	 * @return オブジェクト
	 */
	static UObject* restore(FFDevJson json, UObject* outer = nullptr) {
		return FDevReflection::factory()->restore(json, outer);
	}
	public:
	/**
	 * 空のリフレクションを生成
	 * @return リフレクション
	 * @note XXX 実体は空のスカラープロクシーであるため、本質的には空ではない点に注意
	 */
	static TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_empty() {
		return FDevReflections::from_scalar(FDevEntityScalar::make_empty());
	}
	public:
	/**
	 * リフレクションを生成(bool)
	 * @param value 値
	 * @return リフレクション(スカラー)
	 */
	static TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_bool(bool value) {
		return FDevReflections::from_scalar(FDevEntityScalar::make<bool>(value));
	}
	public:
	/**
	 * リフレクションを生成(int)
	 * @param value 値
	 * @return リフレクション(スカラー)
	 */
	static TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_int(int value) {
		return FDevReflections::from_scalar(FDevEntityScalar::make<int>(value));
	}
	public:
	/**
	 * リフレクションを生成(float)
	 * @param value 値
	 * @return リフレクション(スカラー)
	 */
	static TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_float(float value) {
		return FDevReflections::from_scalar(FDevEntityScalar::make<float>(value));
	}
	public:
	/**
	 * リフレクションを生成(str)
	 * @param value 値
	 * @return リフレクション(スカラー)
	 */
	static TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> new_string(const FString& value) {
		return FDevReflections::from_scalar(FDevEntityScalar::make<FString>(value));
	}
	public:
	/**
	 * 関数の戻り値を復元
	 * @param atom 型情報(関数) @immutable
	 * @param json JSON
	 * @return リフレクション(戻り値)
	 * @note @see FDev.Main.Core.Net.Servant.ServantServer.invoke_in_client
	 */
	static TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> restore_result(const FDevAtom& atom, FFDevJson json) {
		// 関数のスキーマを利用するだけなら通常のメソッドでも実用上は問題ない XXX 濫用に当たるのでシグネチャーを検討
		TSharedPtr<FDevReflectionFunction, ESPMode::NotThreadSafe> calls = FDevReflections::for_static_method(atom);
		if (calls->has_returns()) {
			calls->restore_result(json);
			return calls->result();
		} else {
			return FDevReflections::new_empty();
		}
	}
	public:
	/**
	 * 実体参照可能な状態までアンラップを試行する
	 * @param value リフレクション
	 * @return リフレクション
	 * @note
	 * ```
	 * ### アンラップ対象
	 * * 関数/メソッド: () -> Entity > Entity
	 * ```
	 */
	static TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> actualize(TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> value) {
		if (value->classification() == EFDevClassifications::Function) {
			TSharedPtr<FDevReflectionFunction, ESPMode::NotThreadSafe> calls = StaticCastSharedPtr<FDevReflectionFunction>(value);
			calls->invoke();
			if (calls->has_returns()) {
				return FDevReflections::actualize(calls->result());
			} else {
				return FDevReflections::new_empty();
			}
		} else {
			return value;
		}
	}
};
