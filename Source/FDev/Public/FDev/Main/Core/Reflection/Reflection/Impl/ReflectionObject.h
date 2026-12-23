// @tranp.meta: {"version":"0.9.26","module":{"hash":"a829f0f5cdbc2d806b5595b1b89e39d4","path":"FDev.Main.Core.Reflection.Reflection.Impl.ReflectionObject"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Lang/Json/JsonEntry.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/Atoms.h"
#include "FDev/Main/Core/Reflection/ClassDSN.h"
#include "FDev/Main/Core/Reflection/Reflection/Impl/ReflectionFunction.h"
#include "FDev/Main/Core/Reflection/Reflection/IReflection.h"
#include "FDev/Main/Core/Reflection/Reflection/Reflection.h"
#include "FDev/Main/Core/Core.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/convertion.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
/**
 * リフレクション(オブジェクト)
 */
class FDevReflectionObject : public FDevReflection {
	using FDevReflection::FDevReflection;
	private: FDevAtom* p__concrete_atom;
	public:
	/**
	 * インスタンスを初期化
	 */
	FDevReflectionObject() : FDevReflection(), p__concrete_atom(nullptr) {}
	// region 型情報
	protected:
	/**
	 *
	 * @return 型情報 @immutable
	 */
	const FDevAtom& p_concrete_atom() override {
		if (this->p__concrete_atom) {
			return (*(this->p__concrete_atom));
		} else if (this->is_root()) {
			this->p__concrete_atom = (&(const_cast<FDevAtom&>(this->atom())));
			return (*(this->p__concrete_atom));
		}
		this->p__concrete_atom = (&(const_cast<FDevAtom&>(this->atom())));
		const FDevAtom& candidate_atom = FDevAtoms::from_type(this->instance()->GetClass());
		if (!this->atom().is_same(candidate_atom)) {
			this->p__concrete_atom = (&(const_cast<FDevAtom&>(candidate_atom)));
		}
		return (*(this->p__concrete_atom));
	}
	// endregion
	// region 属性参照
	public:
	/**
	 *
	 * @return 配下要素の数
	 */
	int length() override {
		return this->p_concrete_atom().length(FDevAtom::Contexts::Unders);
	}
	public:
	/**
	 * 指定のシンボル名が存在するか判定
	 * @param name シンボル名
	 * @return True = 存在
	 */
	bool has_key(const FString& name) override {
		return this->p_concrete_atom().has_key(FDevAtom::Contexts::Unders, name);
	}
	public:
	/**
	 * 配下要素のシンボル名を取得
	 * @param index インデックス
	 * @return シンボル名
	 */
	FString key_at(int index) override {
		return this->p_concrete_atom().key_at(FDevAtom::Contexts::Unders, index);
	}
	public:
	/**
	 * 配下要素のリフレクションを生成
	 * @param name シンボル名
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under_of(const FString& name) override {
		return FDevReflection::factory()->new_attr((this), this->p_concrete_atom().under_of(FDevAtom::Contexts::Unders, name));
	}
	public:
	/**
	 * 指定位置の配下要素のリフレクションを生成
	 * @param index インデックス
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under_at(int index) override {
		return FDevReflection::factory()->new_attr((this), this->p_concrete_atom().under_at(FDevAtom::Contexts::Unders, index));
	}
	public:
	/**
	 * 全ての配下要素のリフレクションを生成
	 * @param name シンボル名
	 * @return リフレクションリスト
	 */
	TArray<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> unders() override {
		return [&]() -> TArray<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> {
			TArray<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> l_ret;
			for (auto i = 0; i < this->p_concrete_atom().length(FDevAtom::Contexts::Unders); i++) {
				l_ret.Add(this->under_at(i));
			}
			return l_ret;
		}();
	}
	public:
	/**
	 * メソッドが存在するか判定
	 * @param name メソッド名
	 * @return True = 存在
	 */
	bool has_method(const FString& name) {
		return this->p_concrete_atom().has_method(name);
	}
	// endregion
	// region 実体参照
	public:
	/**
	 *
	 * @return インスタンス
	 */
	UObject* instance() {
		return static_cast<UObject*>(this->entity_at());
	}
	// endregion
	// region シリアライズ
	public:
	/**
	 * JSONシリアライズ
	 * @return JSONエントリー
	 */
	TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> to_json() override {
		if (this->has_method("to_json")) {
			TSharedPtr<FDevReflectionFunction, ESPMode::NotThreadSafe> calls = this->invocation("to_json");
			TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> dump = FFDevJson::new_object();
			TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> arg_ref = FDevReflection::factory()->from_json(FFDevJson((dump).Get()));
			calls->under_at(0)->assign((arg_ref).Get());
			calls->invoke();
			FFDevJson((dump).Get()).apply_of("__class__", this->p_concrete_atom().class_dsn());
			return dump;
		} else {
			TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> dump = FDevReflection::to_json();
			FFDevJson((dump).Get()).apply_of("__class__", this->p_concrete_atom().class_dsn());
			return dump;
		}
	}
	public:
	/**
	 * JSONデシリアライズ
	 * @param json JSON
	 * @throw IncompatibleConvertion 復元するクラスの型が不一致
	 * @throw IncompatibleConvertion 復元メソッドの引数の型が不一致
	 * @note
	 * ```
	 * * 復元用のキーに保存されたクラスDSNからインスタンスを復元 @see to_json
	 * * 復元用のキーが存在しない場合は、インスタンスは事前の初期化処理によって生成済みと言う前提で扱う
	 * ```
	 */
	void from_json(FFDevJson json) override {
		if (!this->is_root() && json.has_key("__class__")) {
			UClass* uclass = FDevClassDSN::from_dsn(json["__class__"].as_string()).resolve_class();
			if (!FDevAtoms::from_type(uclass).is_a(this->atom())) {
				FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
				throw CoreError(FString::Printf(TEXT("[Errors::IncompatibleConvertion]: %s, %s, %s"), TEXT("FDevReflectionObject::from_json"), *(*this).ToString(), *uclass->GetName()));
			}
			UObject* new_entity = NewObject<UObject>(this->p_outer_of_root(), uclass);
			this->p_assign_unsafe(new_entity);
		}
		if (!this->has_method("from_json")) {
			FDevReflection::from_json(json);
			return;
		}
		TSharedPtr<FDevReflectionFunction, ESPMode::NotThreadSafe> calls = this->invocation("from_json");
		TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> arg_ref = FDevReflection::factory()->from_json(json);
		calls->under_at(0)->assign((arg_ref).Get());
		calls->invoke();
	}
	// endregion
	// region 関数コール
	public:
	/**
	 * メソッドのリフレクションを生成
	 * @param name メソッド名
	 * @return リフレクション(関数)
	 */
	TSharedPtr<FDevReflectionFunction, ESPMode::NotThreadSafe> invocation(const FString& name) {
		return StaticCastSharedPtr<FDevReflectionFunction>(FDevReflection::factory()->new_method((this), this->p_concrete_atom().method_of(name)));
	}
	// endregion
};
