// @tranp.meta: {"version":"0.9.26","module":{"hash":"0d4b203054e9ca83a4569463be5602a9","path":"FDev.Main.Core.Reflection.Reflection.Reflection"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Convertion.h"
#include "FDev/Main/Core/Lang/DSN/DSN.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Lang/Json/JsonEntry.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/AtomConst.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitTypeFunction.h"
#include "FDev/Main/Core/Reflection/ClassDSN.h"
#include "FDev/Main/Core/Reflection/CRCHash.h"
#include "FDev/Main/Core/Reflection/Entity/CppClassDTO.h"
#include "FDev/Main/Core/Reflection/Entity/EntityCalls.h"
#include "FDev/Main/Core/Reflection/Entity/EntityScalar.h"
#include "FDev/Main/Core/Reflection/Entity/ICppClass.h"
#include "FDev/Main/Core/Reflection/Reflection/Factory/IReflectionFactory.h"
#include "FDev/Main/Core/Reflection/Reflection/IReflection.h"
#include "FDev/Main/Core/Reflection/Reflection/Operation/IReflectionOperation.h"
#include "FDev/Main/Core/Reflection/Reflection/ReflectionContext.h"
#include "FDev/Main/Core/Core.h"
// #include "enum.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
/**
 * リフレクション。あらゆる型のインスタンス参照を中継し、透過的に扱う
 */
class FDevReflection : public FDevIReflection {
	using FDevIReflection::FDevIReflection;
	/**
	 * 操作制限
	 */
	public: enum class Restrictions {
		Assign = 0,
		ToCrc = 1,
	};
	private: inline static TSharedPtr<FDevIReflectionFactory, ESPMode::NotThreadSafe> p__Factory = nullptr;
	private: inline static TSharedPtr<FDevIReflectionOperation<FDevIReflection>, ESPMode::NotThreadSafe> p__Operation = nullptr;
	private: TArray<FDevReflectionContext> p__contexts;
	public:
	/**
	 * インスタンスを生成
	 */
	FDevReflection() : FDevIReflection(), p__contexts() {}
	// method __repr__
	public:
	/**
	 *
	 * @return 文字列表現
	 */
	FString ToString() override {
		return FString::Printf(TEXT("<Reflection[%s]: \"%s\" @ %p>"), *this->type_name(), *this->dsn(), (this));
	}
	// region コンテキスト
	protected:
	/**
	 *
	 * @return コンテキスト(自身)
	 */
	FDevReflectionContext* p_self_context() {
		return (&(this->p__contexts[this->p__contexts.Num() - 1]));
	}
	protected:
	/**
	 *
	 * @return 管理オブジェクト
	 * @throw NotAllowed オブジェクト以外で使用
	 * @note ルート要素のオブジェクトで代用
	 */
	UObject* p_outer_of_root() {
		if (this->p__contexts[0].value.GetIndex() != 3) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflection::p_outer_of_root()"), *(*this).ToString()));
		}
		return FDevsafe_obj(this->p__contexts[0].value.Get<FDevReflectionContext::Root>().obj);
	}
	// endregion
	// region 初期化
	public:
	/**
	 * インスタンスを初期化(ルートオブジェクト)
	 * @param atom 型情報 @immutable
	 * @param root_obj ルートオブジェクト
	 */
	void init_root(const FDevAtom& atom, UObject* root_obj) {
		FDevReflectionContext context = FDevReflectionContext::make(atom);
		context.value.Set<FDevReflectionContext::Root>(FDevReflectionContext::Root(root_obj));
		this->p__contexts.Add(context);
		this->p_init_spec();
	}
	public:
	/**
	 * インスタンスを初期化(クラス/構造体の属性)
	 * @param atom 型情報 @immutable
	 * @param parent 親のインスタンス
	 */
	void init_attr(const FDevAtom& atom, FDevReflection* parent) {
		FDevReflectionContext context = FDevReflectionContext::make(atom);
		context.value.Set<FDevReflectionContext::Attr>(FDevReflectionContext::Attr());
		this->p__contexts = parent->p__contexts;
		this->p__contexts.Add(context);
		this->p_init_spec();
	}
	public:
	/**
	 * インスタンスを初期化(リスト/連想配列の値)
	 * @param atom 型情報 @immutable
	 * @param parent 親のインスタンス
	 * @param index インデックス
	 */
	void init_element(const FDevAtom& atom, FDevReflection* parent, int index) {
		FDevReflectionContext context = FDevReflectionContext::make(atom);
		context.value.Set<FDevReflectionContext::Element>(FDevReflectionContext::Element(index));
		this->p__contexts = parent->p__contexts;
		this->p__contexts.Add(context);
		this->p_init_spec();
	}
	public:
	/**
	 * インスタンスを初期化(連想配列のキー)
	 * @param atom 型情報 @immutable
	 * @param parent 親のインスタンス
	 * @param index インデックス
	 */
	void init_key(const FDevAtom& atom, FDevReflection* parent, int index) {
		FDevReflectionContext context = FDevReflectionContext::make(atom);
		context.value.Set<FDevReflectionContext::Key>(FDevReflectionContext::Key(index));
		this->p__contexts = parent->p__contexts;
		this->p__contexts.Add(context);
		this->p_init_spec();
	}
	public:
	/**
	 * インスタンスを初期化(メソッド)
	 * @param atom 型情報 @immutable
	 * @param parent 親のインスタンス
	 */
	void init_method(const FDevAtom& atom, FDevReflection* parent) {
		TSharedPtr<FDevEntityCalls, ESPMode::NotThreadSafe> entity = MakeShared<FDevEntityCalls, ESPMode::NotThreadSafe>(atom);
		UObject* receiver = static_cast<UObject*>(parent->entity_at());
		FDevReflectionContext context = FDevReflectionContext::make(atom);
		context.value.Set<FDevReflectionContext::Method>(FDevReflectionContext::Method(receiver, entity));
		this->p__contexts.Add(context);
		this->p_init_spec();
	}
	public:
	/**
	 * インスタンスを初期化(スタティックメソッド)
	 * @param atom 型情報 @immutable
	 */
	void init_static_method(const FDevAtom& atom) {
		TSharedPtr<FDevEntityCalls, ESPMode::NotThreadSafe> entity = MakeShared<FDevEntityCalls, ESPMode::NotThreadSafe>(atom);
		UClass* receiver = static_cast<FDevAtomTraitTypeFunction*>(atom.trait())->owner_uclass(atom);
		FDevReflectionContext context = FDevReflectionContext::make(atom);
		context.value.Set<FDevReflectionContext::Method>(FDevReflectionContext::Method(receiver, entity));
		this->p__contexts.Add(context);
		this->p_init_spec();
	}
	public:
	/**
	 * インスタンスを初期化(関数の戻り値)
	 * @param atom 型情報 @immutable
	 * @param parent 親のインスタンス(関数)
	 */
	void init_result(const FDevAtom& atom, FDevReflection* parent) {
		FDevReflectionContext context = FDevReflectionContext::make(atom);
		context.value.Set<FDevReflectionContext::Result>(FDevReflectionContext::Result());
		this->p__contexts = {(*(parent->p_self_context()))};
		this->p__contexts.Add(context);
		this->p_init_spec();
	}
	public:
	/**
	 * インスタンスを初期化(JSONの属性)
	 * @param atom 型情報 @immutable
	 * @param parent 親のインスタンス
	 * @param json JSON
	 */
	void init_json_attr(const FDevAtom& atom, FDevReflection* parent, FFDevJson json) {
		FDevReflectionContext context = FDevReflectionContext::make(atom);
		context.value.Set<FDevReflectionContext::JsonAttr>(FDevReflectionContext::JsonAttr(json));
		this->p__contexts = parent->p__contexts;
		this->p__contexts.Add(context);
		this->p_init_spec();
	}
	public:
	/**
	 * インスタンスを初期化(JSONルート)
	 * @param atom 型情報 @immutable
	 * @param json JSON
	 */
	void init_json_root(const FDevAtom& atom, FFDevJson json) {
		FDevReflectionContext context = FDevReflectionContext::make(atom);
		context.value.Set<FDevReflectionContext::JsonRoot>(FDevReflectionContext::JsonRoot(json));
		this->p__contexts.Add(context);
		this->p_init_spec();
	}
	public:
	/**
	 * インスタンスを初期化(JSONエントリー)
	 * @param atom 型情報 @immutable
	 * @param entity JSONエントリー
	 */
	void init_json_entity(const FDevAtom& atom, TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> entity) {
		FDevReflectionContext context = FDevReflectionContext::make(atom);
		context.value.Set<FDevReflectionContext::JsonEntity>(FDevReflectionContext::JsonEntity(entity));
		this->p__contexts.Add(context);
		this->p_init_spec();
	}
	public:
	/**
	 * インスタンスを初期化(スカラー)
	 * @param atom 型情報 @immutable
	 * @param entity スカラー(実体) @immutable
	 */
	void init_scalar(const FDevAtom& atom, const FDevEntityScalar& entity) {
		FDevReflectionContext context = FDevReflectionContext::make(atom);
		context.value.Set<FDevReflectionContext::ScalarEntity>(FDevReflectionContext::ScalarEntity(entity));
		this->p__contexts.Add(context);
		this->p_init_spec();
	}
	public:
	/**
	 * インスタンスを初期化(C++クラス)
	 * @param atom 型情報 @immutable
	 * @param entity C++クラス
	 */
	void init_dto(const FDevAtom& atom, TSharedPtr<FDevICppClass, ESPMode::NotThreadSafe> entity) {
		FDevReflectionContext context = FDevReflectionContext::make(atom);
		context.value.Set<FDevReflectionContext::DTORoot>(FDevReflectionContext::DTORoot(FFDevCppClassDTO::wrap(entity)));
		this->p__contexts.Add(context);
		this->p_init_spec();
	}
	protected:
	/**
	 * インスタンスを初期化(派生クラス用)
	 * @note
	 * ```
	 * * 初期化系メソッドの最後に呼び出される
	 * * 派生クラス専用の処理を実装
	 * ```
	 */
	virtual void p_init_spec() {}
	// endregion
	// region 制約
	private:
	/**
	 * 操作可否を確認
	 * @param restriction 操作制限
	 * @return True = 操作OK
	 * @note
	 * ```
	 * * 基底クラスの操作可否を判断するものであり、派生クラスに対して強制するものではない
	 * * 余計な共通処理を簡易的に除外し、不要なoverride実装を回避することが主目的
	 * ```
	 */
	bool p__pass_restriction(Restrictions restriction) {
		if (restriction == FDevReflection::Restrictions::Assign) {
			return !(this->classification() == EFDevClassifications::Function || this->p_self_context()->value.GetIndex() == 2);
		} else if (restriction == FDevReflection::Restrictions::ToCrc) {
			return !(this->classification() == EFDevClassifications::Function);
		}
		return false;
	}
	// endregion
	// region 型情報
	public:
	/**
	 *
	 * @return 型情報 @immutable
	 */
	const FDevAtom& atom() override {
		return this->p_self_context()->atom;
	}
	protected:
	/**
	 *
	 * @return 型情報 @immutable
	 * @note
	 * ```
	 * * 実体に紐付く具象型の型情報を取得
	 * * 型の同一比較やメンバーを扱う場合のみ使用
	 * * 構造体/オブジェクト型以外は通常のatomと同一
	 * ```
	 */
	virtual const FDevAtom& p_concrete_atom() {
		return this->p_self_context()->atom;
	}
	public:
	/**
	 *
	 * @return 型の名前
	 */
	FString type_name() override {
		return this->p_concrete_atom().type_name();
	}
	public:
	/**
	 *
	 * @return 型の種別
	 */
	EFDevClassifications classification() override {
		return this->atom().classification();
	}
	public:
	/**
	 *
	 * @return 値型の種別
	 */
	EFDevScalars scalar() override {
		return this->atom().scalar();
	}
	public:
	/**
	 * 問い合わせに該当する属性を保有するか判定
	 * @param inquiry 問い合わせ定数
	 * @return True = 保有
	 */
	bool its(FDevAtomInquiries inquiry) override {
		return this->atom().its(inquiry);
	}
	public:
	/**
	 * 指定の型と同じか派生クラスか判定
	 * @param base 期待する基底の型 @immutable
	 * @return True = 同じか派生クラス
	 * @throw NotAllowed 構造体/オブジェクト/タイプ変数型以外で使用
	 */
	bool is_a(const FDevAtom& base) override {
		return this->p_concrete_atom().is_a(base);
	}
	public:
	/**
	 * 同一の型か判定
	 * @param other 比較対象
	 * @return True = 同一の型
	 */
	bool is_same(FDevIReflection* other) override {
		return this->p_concrete_atom().is_same(static_cast<FDevReflection*>(other)->p_concrete_atom());
	}
	// endregion
	// region シンボル情報
	public:
	/**
	 *
	 * @return True = ルートオブジェクト
	 */
	bool is_root() override {
		return this->p__contexts.Num() == 1;
	}
	public:
	/**
	 *
	 * @return DSN
	 */
	FString dsn() override {
		return this->atom().dsn();
	}
	public:
	/**
	 *
	 * @return アドレス(16進数)。デバッグ用途
	 */
	FString addr_hex() {
		return FString::Printf(TEXT("%p"), this->entity_at());
	}
	// endregion
	// region 属性参照
	public:
	/**
	 *
	 * @return 配下要素の数
	 */
	virtual int length() override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflection::length()"), *(*this).ToString()));
	}
	public:
	/**
	 * 指定のシンボル名が存在するか判定
	 * @param name シンボル名
	 * @return True = 存在
	 */
	virtual bool has_key(const FString& name) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflection::has_key"), *(*this).ToString()));
	}
	public:
	/**
	 * 配下要素のシンボル名を取得
	 * @param index インデックス
	 * @return シンボル名
	 */
	virtual FString key_at(int index) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflection::key_at"), *(*this).ToString()));
	}
	public:
	/**
	 * 配下要素のリフレクションを生成
	 * @param name シンボル名
	 * @return リフレクション
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under_of(const FString& name) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflection::under_of"), *(*this).ToString()));
	}
	public:
	/**
	 * 指定位置の配下要素のリフレクションを生成
	 * @param index インデックス
	 * @return リフレクション
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under_at(int index) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflection::under_at"), *(*this).ToString()));
	}
	public:
	/**
	 * 全ての配下要素のリフレクションを生成
	 * @param name シンボル名
	 * @return リフレクションリスト
	 */
	virtual TArray<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> unders() override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflection::unders"), *(*this).ToString()));
	}
	public:
	/**
	 * 指定のパスに該当するエントリーを取得
	 * @param path JSONパス
	 * @return リフレクション
	 * @throw InvalidArguments 空のJSONパスを指定
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> fetch(const FString& path) override {
		if (path.Len() == 0) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::InvalidArguments]: %s, %s, %s"), TEXT("FDevReflection::fetch"), *(*this).ToString(), *path));
		}
		TArray<FString> elems = FDevDSN::elements(path);
		TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> curr = this->under_of(elems[0]);
		for (auto i = 0; i < elems.Num() - 1; i += 1) {
			curr = curr->under_of(elems[i + 1]);
		}
		return curr;
	}
	// endregion
	// region 実体参照
	public:
	/**
	 *
	 * @return 実体の先頭アドレス
	 */
	void* entity_at() override {
		return this->p__resolve_entity_at(this->p__contexts.Num() - 1);
	}
	protected:
	/**
	 *
	 * @return 実体の先頭アドレス(親)
	 */
	void* p_parent_entity_at() {
		return this->p__resolve_entity_at(this->p__contexts.Num() - 2);
	}
	private:
	/**
	 *
	 * @param index 参照インデックス
	 * @return 解決した実体の先頭アドレス
	 * @note
	 * ```
	 * * コンテキスト以外のリフレクションの状態に依存するのはNG
	 * * メソッドを分離することが可能な実装とすること
	 * * メソッドを分離していないのはリストの共有を簡略化すると言う1点のみ
	 * ```
	 */
	void* p__resolve_entity_at(int index) {
		int context_type = this->p__contexts[index].value.GetIndex();
		// ルート要素
		if (index == 0) {
			if (context_type == 4) {
				return this->p__contexts[index].value.Get<FDevReflectionContext::Method>().entity->entity_at();
			} else if (context_type == 7) {
				return this->p__contexts[index].value.Get<FDevReflectionContext::JsonRoot>().json.entity_at();
			} else if (context_type == 8) {
				return this->p__contexts[index].value.Get<FDevReflectionContext::JsonEntity>().json.entity_at();
			} else if (context_type == 9) {
				return this->p__contexts[index].value.Get<FDevReflectionContext::ScalarEntity>().entity.entity_at();
			} else if (context_type == 10) {
				return (&(this->p__contexts[index].value.Get<FDevReflectionContext::DTORoot>().dto));
			} else {
				return FDevsafe_obj(this->p__contexts[0].value.Get<FDevReflectionContext::Root>().obj);
			}
		}
		// 配列/連想配列
		if (context_type == 1) {
			return this->p__contexts[index].atom.element_at(this->p__resolve_entity_at(index - 1), this->p__contexts[index].value.Get<FDevReflectionContext::Element>().index);
		} else if (context_type == 2) {
			return this->p__contexts[index].atom.map_key_at(this->p__resolve_entity_at(index - 1), this->p__contexts[index].value.Get<FDevReflectionContext::Key>().index);
		}
		// 属性
		if (context_type == 6) {
			return this->p__contexts[index].atom.attr_at((&(this->p__contexts[index].value.Get<FDevReflectionContext::JsonAttr>().json)), this->p__resolve_entity_at(index - 1));
		} else {
			return this->p__contexts[index].atom.attr_at(FDevAtom::Contexts::Unders, this->p__resolve_entity_at(index - 1));
		}
	}
	public:
	/**
	 *
	 * @return GC保護保証外の内部オブジェクト | None ※1
	 * @throw NotAllowed 関数のGC保護禁止 ※2
	 * @note
	 * ```
	 * ※1 Noneの場合はGC保護不要
	 * ※2 リフレクションの関数は使い捨て前提のため
	 * ### 保護対象
	 * * オブジェクト型: UObjectは安全のため全て保護
	 * ```
	 */
	UObject* unsafe_gc_internal() override {
		if (this->classification() == EFDevClassifications::Function) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflection::unsafe_gc_internal"), *(*this).ToString()));
		}
		if (this->classification() == EFDevClassifications::Object) {
			// オブジェクト
			return static_cast<UObject*>(this->entity_at());
		} else {
			// 関数の戻り値(スカラー/構造体)
			// プロパティーの実体参照
			// JSON
			// EntityScalar
			return nullptr;
		}
	}
	// endregion
	// region 実体操作
	public:
	/**
	 * 代入
	 * @param value 値
	 * @throw NotAllowed Mapのキー/Functionに対して実行
	 * @throw IncompatibleConvertion 型の互換性が無い
	 */
	void assign(FDevIReflection* value) override {
		if (!this->p__pass_restriction(FDevReflection::Restrictions::Assign)) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s, %s"), TEXT("FDevReflection::assign"), *(*this).ToString(), *(*value).ToString()));
		} else if (!this->operation().assignable(value)) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::IncompatibleConvertion]: %s, %s, %s"), TEXT("FDevReflection::assign"), *(*this).ToString(), *(*value).ToString()));
		}
		if (this->classification() == EFDevClassifications::Scalar) {
			this->operation().assign_for_scalr(value);
		} else {
			this->p_assign_unsafe(value->entity_at());
		}
	}
	public:
	/**
	 * 代入(オブジェクト)
	 * @param obj オブジェクト
	 * @throw NotAllowed オブジェクト型以外で実行
	 * @note XXX 型の互換性は呼び出し側の責務とする
	 */
	void assign_object(UObject* obj) override {
		if (this->classification() != EFDevClassifications::Object) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevReflection::assign_object"), *(*this).ToString()));
		}
		this->p_assign_unsafe(obj);
	}
	protected:
	/**
	 * 代入(アンセーフ)
	 * @param value_at 値のアドレス
	 * @note
	 * ```
	 * ### 注意点
	 * * このメソッドで型安全性は担保しないため、呼び出し側で必ず検証すること
	 * ### 前提
	 * * UEのリフレクションの制限により、代入は基本的に親を経由しなければ成り立たたず、よってルート要素の書き換えは出来ない
	 * * 例外としてルート要素のスカラー型のみ直接代入を許容する
	 * ### 結果への代入
	 * * XXX ServantServer内のレスポンス復元時のみ結果への代入を許容
	 * * @see FDev.Main.Core.Net.Servant.ServantServer.invoke_in_client
	 * ```
	 */
	void p_assign_unsafe(void* value_at) {
		if (!this->p__assign_ok()) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("this->p_assign_unsafe"), *(*this).ToString()));
		}
		int context_type = this->p_self_context()->value.GetIndex();
		if (context_type == 9) {
			// スカラー(ルート要素)
			this->atom().apply_entity((&(this->p_self_context()->value.Get<FDevReflectionContext::ScalarEntity>().entity)), value_at);
		} else if (context_type == 1) {
			// 配列/連想配列
			this->atom().apply_to_element(this->p_parent_entity_at(), this->p_self_context()->value.Get<FDevReflectionContext::Element>().index, value_at);
		} else if (context_type == 6) {
			// 属性/JSON
			this->atom().apply_to_attr((&(this->p_self_context()->value.Get<FDevReflectionContext::JsonAttr>().json)), this->p_parent_entity_at(), value_at);
		} else {
			// 属性/結果
			this->atom().apply_to_attr(FDevAtom::Contexts::Unders, this->p_parent_entity_at(), value_at);
		}
	}
	private:
	/**
	 *
	 * @return True = 代入条件OK
	 * @note 関数の戻り値の保護が主目的
	 */
	bool p__assign_ok() {
		if (this->p__contexts[0].value.GetIndex() == 4) {
			return !this->p__contexts[0].value.Get<FDevReflectionContext::Method>().entity->read_only;
		}
		return true;
	}
	// endregion
	// region シリアライズ
	public:
	/**
	 * JSONシリアライズ
	 * @return JSONエントリー
	 */
	virtual TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> to_json() override {
		TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> dump = FFDevJson::new_object();
		FFDevJson json{(dump).Get()};
		for (auto index = 0; index < this->length(); index += 1) {
			TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under = this->under_at(index);
			json.apply_of(this->key_at(index), under->to_json());
		}
		return dump;
	}
	public:
	/**
	 * JSONデシリアライズ
	 * @param json JSON
	 */
	virtual void from_json(FFDevJson json) override {
		for (auto index = 0; index < this->length(); index += 1) {
			TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under = this->under_at(index);
			if (json.has_key(this->key_at(index))) {
				under->from_json(json[this->key_at(index)]);
			}
		}
	}
	public:
	/**
	 *
	 * @return ハッシュ値(CRC32)
	 */
	virtual int to_crc() override {
		if (!this->p__pass_restriction(FDevReflection::Restrictions::ToCrc)) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::Never]: %s, %s"), TEXT("FDevReflection::to_crc"), *(*this).ToString()));
		}
		FDevCRCHash writer{};
		for (auto index = 0; index < this->length(); index += 1) {
			writer.add_int(this->under_at(index)->to_crc());
		}
		return writer.to_crc();
	}
	public:
	/**
	 *
	 * @return JSON文字列
	 */
	FString serialize() override {
		TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> dump = this->to_json();
		return FFDevJson((dump).Get()).serialize();
	}
	// endregion
	// region モジュール
	public:
	/**
	 *
	 * @return 演算モジュールアダプター(リフレクション)
	 */
	FDevReflectionOperationAdaptor<FDevIReflection> operation() override {
		FDevReflection::p__resolve_modules();
		if (!FDevReflection::p__Operation) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::Never]: %s, %s"), TEXT("FDevReflection::operation()"), *(*this).ToString()));
		}
		return FDevReflectionOperationAdaptor<FDevIReflection>((this), (FDevReflection::p__Operation).Get());
	}
	public:
	/**
	 *
	 * @return リフレクションファクトリー
	 */
	static FDevIReflectionFactory* factory() {
		FDevReflection::p__resolve_modules();
		if (!FDevReflection::p__Factory) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::Never]: %s"), TEXT("FDevReflection::factory")));
		}
		return (FDevReflection::p__Factory).Get();
	}
	private:
	/**
	 * 依存モジュールを解決
	 */
	static void p__resolve_modules() {
		if (!FDevReflection::p__Factory) {
			UClass* uclass = FDevClassDSN::from_module_path("FDev.Main.Core.Reflection.Reflection.Factory.ReflectionModule.ReflectionModuleFactory").resolve_class();
			UFDevIReflectionModuleFactory* modules = NewObject<UFDevIReflectionModuleFactory>(uclass, uclass);
			FDevReflection::p__Factory = modules->factory();
			FDevReflection::p__Operation = modules->operation();
		}
	}
	// endregion
};
