// @tranp.meta: {"version":"0.9.26","module":{"hash":"9cdf4b09f6db4220e46275d44b12a349","path":"FDev.Main.Core.Reflection.Reflection.Impl.ReflectionFunction"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "FDev/Main/Core/Lang/Convertion.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitTypeFunction.h"
#include "FDev/Main/Core/Reflection/Reflection/IReflection.h"
#include "FDev/Main/Core/Reflection/Reflection/Reflection.h"
#include "FDev/Main/Core/Reflection/Reflection/ReflectionContext.h"
#include "FDev/Main/Core/Core.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "compatible/lang/error.h"
/**
 * リフレクション(関数)
 * @note
 * ```
 * ### 引数
 * * 公開属性として通常通り扱う
 * ### 戻り値
 * * 隠し属性として存在し、固有メソッドを介して扱う
 * * 戻り値を単一のものとして扱う限り、通常名前を意識する必要は無い
 * ### 引数/戻り値のGC保護に関して
 * * 関数のリフレクションは使い捨て前提であり、故に内部データのGC保護はしない
 * * 引数のGC保護は常に非推奨。戻り値のGC保護に関しては利用側の責務とする
 * ### 留意事項
 * * リフレクションで唯一内部に状態を持つが、特に保護などは行わない
 * * リフレクションは基本的にステートレスであるべきなので、このインスタンスを保持してはならない
 * ```
 */
class FDevReflectionFunction : public FDevReflection {
	using FDevReflection::FDevReflection;
	private: TArray<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> p__args;
	private: TArray<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> p__returns;
	public:
	/**
	 * インスタンスを生成
	 */
	FDevReflectionFunction() : FDevReflection(), p__args(), p__returns() {}
	// region 初期化
	protected:
	/**
	 * インスタンスを初期化(派生クラス用)
	 */
	void p_init_spec() override {
		FDevIReflectionFactory* factory = FDevReflection::factory();
		FDevAtomTraitTypeFunction* atom_trait = static_cast<FDevAtomTraitTypeFunction*>(this->atom().trait());
		for (auto& [key, attr] : atom_trait->params(this->atom())) {
			this->p__args.Add(factory->new_attr((this), attr));
		}
		for (auto& [key, attr] : atom_trait->returns(this->atom())) {
			this->p__returns.Add(factory->new_result((this), attr));
		}
	}
	// endregion
	// region 属性参照
	public:
	/**
	 *
	 * @return 配下要素の数
	 */
	int length() override {
		return this->p__args.Num();
	}
	public:
	/**
	 * 指定のシンボル名が存在するか判定
	 * @param name シンボル名
	 * @return True = 存在
	 */
	bool has_key(const FString& name) override {
		return this->atom().has_key(FDevAtom::Contexts::Params, name);
	}
	public:
	/**
	 * 配下要素のシンボル名を取得
	 * @param index インデックス
	 * @return シンボル名
	 */
	FString key_at(int index) override {
		return this->atom().key_at(FDevAtom::Contexts::Params, index);
	}
	public:
	/**
	 * 配下要素のリフレクションを生成
	 * @param name 名前
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under_of(const FString& name) override {
		for (auto index = 0; index < this->length(); index += 1) {
			if (name == this->atom().key_at(FDevAtom::Contexts::Params, index)) {
				return this->p__args[index];
			}
		}
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::Never]: %s, %s, %s"), TEXT("FDevReflectionFunction::under_of"), *(*this).ToString(), *name));
	}
	public:
	/**
	 * 指定位置の配下要素のリフレクションを生成
	 * @param index インデックス
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under_at(int index) override {
		return this->p__args[index];
	}
	public:
	/**
	 * 全ての配下要素のリフレクションを生成
	 * @return リフレクションリスト
	 */
	TArray<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> unders() override {
		return this->p__args;
	}
	// endregion
	// region 属性参照/戻り値
	public:
	/**
	 *
	 * @return True = 戻り値が存在
	 */
	bool has_returns() {
		return this->length_of_returns() > 0;
	}
	public:
	/**
	 *
	 * @return 戻り値の数
	 */
	int length_of_returns() {
		return this->p__returns.Num();
	}
	public:
	/**
	 *
	 * @param index インデックス
	 * @return リフレクション(戻り値)
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> return_at(int index) {
		return this->p__returns[index];
	}
	public:
	/**
	 *
	 * @return リフレクション(戻り値/プライマリー)
	 * @note C++: 0=`ReturnValue`
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> result() {
		return this->p__returns[0];
	}
	// endregion
	// region 実体参照
	public:
	/**
	 *
	 * @return メソッドレシーバー(UObject/UClass)
	 */
	UObject* receiver() {
		return FDevsafe_weak(this->p_self_context()->value.Get<FDevReflectionContext::Method>().receiver);
	}
	// endregion
	// region 実体操作
	public:
	/**
	 * 戻り値を復元
	 * @param json JSON
	 * @note
	 * ```
	 * 以降、引数/戻り値の書き換えを防止
	 * @see FDev.Main.Core.Net.Servant.ServantServer.invoke_in_client
	 * ```
	 */
	void restore_result(FFDevJson json) {
		this->result()->from_json(json);
		this->p_self_context()->value.Get<FDevReflectionContext::Method>().entity->read_only = true;
	}
	// endregion
	// region 関数コール
	public:
	/**
	 * 関数コールプロクシー
	 * @note 以降、引数/戻り値の書き換えを防止
	 */
	void invoke() {
		this->atom().invoke(this->receiver(), this->entity_at());
		this->p_self_context()->value.Get<FDevReflectionContext::Method>().entity->read_only = true;
	}
	//endregion
};
