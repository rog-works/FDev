// @tranp.meta: {"version":"0.9.26","module":{"hash":"83952f6b6a4a874e4c8a5e215c621cde","path":"FDev.Main.Core.Reflection.Atom.Atom"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "UObject/UnrealType.h"
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Convertion.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Lang/Json/JsonParser.h"
#include "FDev/Main/Core/Reflection/Atom/AtomConst.h"
#include "FDev/Main/Core/Reflection/Atom/IAtomTrait.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "tranp/app/lang/annotation.h"
// #include "compatible/lang/ood.h"
/**
 * 型の基本情報を管理。あらゆる型情報を透過的に扱う
 */
class FDevAtom {
	public:
	/**
	 * キー種別
	 * @return 'ReturnValue'
	 */
	class Keys {
		public: inline static int ValueAt = 0;
		public: inline static int KeyAt = 1;
		public: inline static FString Value = "value";
		public: inline static FString Key = "key";
		public: inline static FString Returns = "ReturnValue";
	};
	public:
	/**
	 * コンテキストタグ
	 * @note XXX 値自体に意味はなく、単に区別するための定数
	 */
	class Contexts {
		public: inline static FFDevJson Empty{};
		public: inline static FFDevJson* Params = (&(Empty));
		public: inline static FFDevJson* Unders = (&(Empty));
	};
	public:
	/**
	 * オリジン
	 */
	union Origin {
		public: UStruct* utype;
		public: FProperty* prop;
		public: FDevJsonEntryTypes json_type;
		public: EFDevScalars scalar;
		// constructor __init__
	};
	private: Origin p__origin;
	private: FDevIAtomTrait<FDevAtom>* p__trait;
	public:
	/**
	 * インスタンスを生成
	 */
	FDevAtom() : p__origin(), p__trait(nullptr) {}
	public:
	/**
	 *
	 * @return シリアライズ表現
	 */
	FString ToString() const {
		return FString::Printf(TEXT("<Atom[%s] \"%s\" @ %p>"), *this->type_name(), *this->dsn(), (this));
	}
	// region 初期化
	public:
	/**
	 * インスタンスを生成(型)
	 * @param origin 型情報
	 * @param trait 型情報トレイト
	 * @return インスタンス
	 */
	static TSharedPtr<FDevAtom, ESPMode::NotThreadSafe> make_root(UStruct* origin, FDevIAtomTrait<FDevAtom>* trait) {
		TSharedPtr<FDevAtom, ESPMode::NotThreadSafe> instance = MakeShared<FDevAtom, ESPMode::NotThreadSafe>();
		instance->p__origin.utype = origin;
		instance->p__trait = trait;
		return instance;
	}
	public:
	/**
	 * インスタンスを生成(プロパティー)
	 * @param prop プロパティー情報
	 * @param trait 型情報トレイト
	 * @return インスタンス
	 */
	static TSharedPtr<FDevAtom, ESPMode::NotThreadSafe> make_under_prop(FProperty* prop, FDevIAtomTrait<FDevAtom>* trait) {
		TSharedPtr<FDevAtom, ESPMode::NotThreadSafe> instance = MakeShared<FDevAtom, ESPMode::NotThreadSafe>();
		instance->p__origin.prop = prop;
		instance->p__trait = trait;
		return instance;
	}
	public:
	/**
	 * インスタンスを生成(JSON)
	 * @param json_type JSONエントリー種別
	 * @param trait 型情報トレイト
	 * @return インスタンス
	 */
	static TSharedPtr<FDevAtom, ESPMode::NotThreadSafe> make_json(FDevJsonEntryTypes json_type, FDevIAtomTrait<FDevAtom>* trait) {
		TSharedPtr<FDevAtom, ESPMode::NotThreadSafe> instance = MakeShared<FDevAtom, ESPMode::NotThreadSafe>();
		instance->p__origin.json_type = json_type;
		instance->p__trait = trait;
		return instance;
	}
	public:
	/**
	 * インスタンスを生成(スカラー)
	 * @param scalar スカラー型
	 * @param trait 型情報トレイト
	 * @return インスタンス
	 */
	static TSharedPtr<FDevAtom, ESPMode::NotThreadSafe> make_scalar(EFDevScalars scalar, FDevIAtomTrait<FDevAtom>* trait) {
		TSharedPtr<FDevAtom, ESPMode::NotThreadSafe> instance = MakeShared<FDevAtom, ESPMode::NotThreadSafe>();
		instance->p__origin.scalar = scalar;
		instance->p__trait = trait;
		return instance;
	}
	// endregion
	// region Atom
	public:
	/**
	 *
	 * @return 型情報トレイト
	 */
	FDevIAtomTrait<FDevAtom>* trait() const {
		return FDevsafe_addr(this->p__trait);
	}
	public:
	/**
	 *
	 * @return オリジン(型情報)
	 */
	UStruct* origin_utype() const {
		return FDevsafe_obj(this->p__origin.utype);
	}
	public:
	/**
	 *
	 * @return オリジン(プロパティー情報)
	 */
	FProperty* origin_prop() const {
		return FDevsafe_addr(this->p__origin.prop);
	}
	public:
	/**
	 *
	 * @return オリジン(JSONエントリー種別)
	 */
	FDevJsonEntryTypes origin_json_type() const {
		return this->p__origin.json_type;
	}
	public:
	/**
	 *
	 * @return オリジン(値型の種別)
	 */
	EFDevScalars origin_scalar() const {
		return this->p__origin.scalar;
	}
	// region 一般
	public:
	/**
	 *
	 * @return 型の種別
	 */
	EFDevClassifications classification() const {
		return this->trait()->classification(*this);
	}
	public:
	/**
	 *
	 * @return 値の種別
	 */
	EFDevScalars scalar() const {
		return this->trait()->scalar(*this);
	}
	public:
	/**
	 *
	 * @return 型の名前
	 */
	FString type_name() const {
		return this->trait()->type_name(*this);
	}
	public:
	/**
	 *
	 * @return DSN
	 */
	FString dsn() const {
		return this->trait()->dsn(*this);
	}
	public:
	/**
	 * 問い合わせに該当する属性を保有するか判定
	 * @param inquiry 問い合わせ定数
	 * @return True = 保有
	 */
	bool its(FDevAtomInquiries inquiry) const {
		return this->trait()->its(*this, inquiry);
	}
	public:
	/**
	 * 同一の型か判定
	 * @param other 比較対象 @immutable
	 * @return True = 同一の型
	 * @note 基本的なシグネチャーの一致を確認し、その後トレイトに型同士の比較を問い合わせ
	 */
	bool is_same(const FDevAtom& other) const {
		return this->classification() == other.classification() && this->scalar() == other.scalar() && this->trait()->is_same_strict(*this, other);
	}
	// endregion
	// region 一般(クラス/構造体)
	public:
	/**
	 *
	 * @return クラスDSN
	 * @throw NotAllowed 構造体/オブジェクト/タイプ変数型以外で使用
	 */
	FString class_dsn() const {
		return this->trait()->class_dsn(*this);
	}
	public:
	/**
	 * 指定の型と同じか派生クラスか判定
	 * @param base 期待する基底の型 @immutable
	 * @return True = 同じか派生クラス
	 * @throw NotAllowed 構造体/オブジェクト/タイプ変数型以外で使用
	 */
	bool is_a(const FDevAtom& base) const {
		return this->classification() == base.classification() && this->trait()->is_a(*this, base);
	}
	// endregion
	// region スキーマ
	public:
	/**
	 * 配下要素の数を取得
	 * @param context コンテキスト @see #Note
	 * @return 配下要素の数
	 * @throw NotAllowed 値型で使用
	 * @note
	 * ```
	 * ### context(Json)について
	 * * Jsonのスキーマ・属性情報を補う目的にのみ利用
	 * * Json以外でこの情報に依存するのはNG
	 * @see FDev.Main.Core.Reflection.Atom.Trait.AtomTraitJson.AtomTraitJson
	 * ```
	 */
	int length(FFDevJson* context) const {
		return this->trait()->length(*this, context);
	}
	public:
	/**
	 * 指定のキーが存在するか判定
	 * @param context コンテキスト @see length#Note
	 * @param key キー
	 * @return True = 存在
	 * @throw NotAllowed 値型で使用
	 */
	bool has_key(FFDevJson* context, const FString& key) const {
		return this->trait()->has_key(*this, context, key);
	}
	public:
	/**
	 * 指定のキーを取得
	 * @param context コンテキスト @see length#Note
	 * @param index インデックス
	 * @return キー
	 * @throw NotAllowed 値型で使用
	 */
	FString key_at(FFDevJson* context, int index) const {
		return this->trait()->key_at(*this, context, index);
	}
	public:
	/**
	 * 指定の配下要素を取得
	 * @param context コンテキスト @see length#Note
	 * @param index インデックス
	 * @return 配下要素 @immutable
	 * @throw NotAllowed 値型で使用
	 */
	const FDevAtom& under_at(FFDevJson* context, int index) const {
		return this->trait()->under_at(*this, context, index);
	}
	public:
	/**
	 * 指定の配下要素を取得
	 * @param context コンテキスト @see length#Note
	 * @param name シンボル名
	 * @return 配下要素 @immutable
	 * @throw NotAllowed 値型で使用
	 */
	const FDevAtom& under_of(FFDevJson* context, const FString& name) const {
		return this->trait()->under_of(*this, context, name);
	}
	// endregion
	// region メソッド
	public:
	/**
	 * メソッドが存在するか判定
	 * @param method_name メソッド名
	 * @return True = 存在
	 * @throw NotAllowed オブジェクト以外で使用
	 */
	bool has_method(const FString& method_name) const {
		return this->trait()->has_method(*this, method_name);
	}
	public:
	/**
	 * メソッドを取得
	 * @param method_name メソッド名
	 * @return 関数の型情報 @immutable
	 * @throw NotAllowed オブジェクト以外で使用
	 */
	const FDevAtom& method_of(const FString& method_name) const {
		return this->trait()->method_of(*this, method_name);
	}
	// endregion
	// region 属性参照・更新(親=クラス/構造体)
	public:
	/**
	 * 属性のアドレスを取得
	 * @param context コンテキスト @see length#Note
	 * @param object_at オブジェクトのアドレス
	 * @param traversable 横断フラグ (default = True)
	 * @return 属性のアドレス
	 * @note
	 * ```
	 * ### traversableについて
	 * * クラスインスタンス(=UObject)にのみ利用 XXX 実質的にAtomTraitProp専用の引数
	 * * UObjectをリフレクションで扱う場合、参照系と更新系で変数の扱いが異なり、それぞれ使用するアドレスも異なる
	 * * traversable=True: UObject*をオブジェクトとして扱う
	 * * traversable=False: UObject*をアドレス変数として扱う
	 * ```
	 */
	void* attr_at(FFDevJson* context, void* object_at, bool traversable = true) const {
		return this->trait()->attr_at(*this, context, object_at, traversable);
	}
	public:
	/**
	 * 属性の値を更新
	 * @param context コンテキスト @see length#Note
	 * @param object_at オブジェクトのアドレス
	 * @param value_at 値のアドレス
	 */
	void apply_to_attr(FFDevJson* context, void* object_at, void* value_at) const {
		return this->trait()->apply_to_attr(*this, context, object_at, value_at);
	}
	// endregion
	// region 属性更新(親=スカラー)
	public:
	/**
	 * 実体の値を更新(スカラー専用)
	 * @param object_at オブジェクトのアドレス
	 * @param value_at 値のアドレス
	 */
	void apply_entity(void* object_at, void* value_at) const {
		return this->trait()->apply_entity(*this, object_at, value_at);
	}
	// endregion
	// region 属性参照・更新(親=配列/連想配列)
	public:
	/**
	 * 要素のアドレスを取得
	 * @param collection_at コレクションのアドレス
	 * @param index インデックス
	 * @param traversable 横断フラグ (default = True) @see attr_at
	 * @return 要素のアドレス
	 */
	void* element_at(void* collection_at, int index, bool traversable = true) const {
		return this->trait()->element_at(*this, collection_at, index, traversable);
	}
	public:
	/**
	 * キーのアドレスを取得
	 * @param collection_at コレクションのアドレス
	 * @param index インデックス
	 * @return キーのアドレス
	 */
	void* map_key_at(void* collection_at, int index) const {
		return this->trait()->map_key_at(*this, collection_at, index);
	}
	public:
	/**
	 * コレクションの要素の値を更新
	 * @param collection_at コレクションのアドレス
	 * @param index インデックス
	 * @param value_at 値のアドレス
	 * @throw NotAllowed Array/Map以外のプロパティーを指定
	 */
	void apply_to_element(void* collection_at, int index, void* value_at) const {
		return this->trait()->apply_to_element(*this, collection_at, index, value_at);
	}
	// endregion
	// region 配列操作(自身=配列/連想配列)
	public:
	/**
	 * コレクションの要素数を取得
	 * @param collection_at コレクションのアドレス
	 * @return 要素数
	 */
	int count_of_elements(void* collection_at) const {
		return this->trait()->count_of_elements(*this, collection_at);
	}
	public:
	/**
	 * コレクションに要素を追加
	 * @param collection_at コレクションのアドレス
	 * @param add_explain 要素追加の補足情報 ※現状は連想配列のキーの補完にのみ利用
	 * @return 追加したインデックス
	 */
	int add_element(void* collection_at, const FString& add_explain) const {
		return this->trait()->add_element(*this, collection_at, add_explain);
	}
	// @deprecated
	// @Embed.pure
	// def remove_element_at(self, collection_at: CP[void], index: int) -> None:
	// 	"""コレクションの要素を削除
	// 	Args:
	// 		collection_at: コレクションのアドレス
	// 		index: 削除インデックス
	// 	Raises:
	// 		NotAllowed: 配列以外で実行
	// 	Note:
	// 		@deprecated ほぼ確実にリフレクションが破壊されるため使用禁止
	// 	"""
	// 	return self.trait.on.remove_element_at(self, collection_at, index)
	public:
	/**
	 * コレクションの要素を全て削除
	 * @param collection_at コレクションのアドレス
	 */
	void clear_elements(void* collection_at) const {
		return this->trait()->clear_elements(*this, collection_at);
	}
	// endregion
	// region 関数コール(自身=関数)
	public:
	/**
	 * 関数の代替呼び出し
	 * @param receiver レシーバー(Function/UObject)
	 * @param calls_at 関数コールの実体のアドレス
	 */
	void invoke(UObject* receiver, void* calls_at) const {
		this->trait()->invoke(*this, receiver, calls_at);
	}
	public:
	/**
	 *
	 * @return 配下要素(戻り値) @immutable
	 */
	const FDevAtom& result() const {
		return this->trait()->result(*this);
	}
	// endregion
};
