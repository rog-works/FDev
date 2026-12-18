// @tranp.meta: {"version":"0.9.25","module":{"hash":"c0b46c4051d7a48b2320bd16c009995d","path":"FDev.Main.Core.Reflection.Reflection.IReflection"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Lang/Json/JsonEntry.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/AtomConst.h"
#include "FDev/Main/Core/Reflection/Reflection/Operation/IReflectionOperation.h"
// #include "abc.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "tranp/app/lang/annotation.h"
// #include "compatible/lang/ood.h"
/**
 * リフレクション(インターフェイス)
 */
class FDevIReflection {
	public:
	/**
	 * インスタンスを破棄
	 */
	virtual ~FDevIReflection() = default;
	public:
	/**
	 *
	 * @return 文字列表現
	 */
	virtual FString ToString() = 0;
	// region 型情報
	public:
	/**
	 *
	 * @return 型情報 @immutable
	 */
	virtual const FDevAtom& atom() = 0;
	public:
	/**
	 *
	 * @return 型の名前
	 */
	virtual FString type_name() = 0;
	public:
	/**
	 *
	 * @return 型の種別
	 */
	virtual EFDevClassifications classification() = 0;
	public:
	/**
	 *
	 * @return 値型の種別
	 */
	virtual EFDevScalars scalar() = 0;
	public:
	/**
	 * 問い合わせに該当する属性を保有するか判定
	 * @param inquiry 問い合わせ定数
	 * @return True = 保有
	 */
	virtual bool its(FDevAtomInquiries inquiry) = 0;
	public:
	/**
	 * 指定の型と同じか派生クラスか判定
	 * @param base 期待する基底の型 @immutable
	 * @return True = 同じか派生クラス
	 * @throw NotAllowed 構造体/オブジェクト/タイプ変数型以外で使用
	 */
	virtual bool is_a(const FDevAtom& base) = 0;
	public:
	/**
	 * 同一の型か判定
	 * @param other 比較対象
	 * @return True = 同一の型
	 */
	virtual bool is_same(FDevIReflection* other) = 0;
	// endregion
	// region シンボル情報
	public:
	/**
	 *
	 * @return True = ルートオブジェクト
	 */
	virtual bool is_root() = 0;
	public:
	/**
	 *
	 * @return DSN
	 */
	virtual FString dsn() = 0;
	// endregion
	// region 属性参照
	public:
	/**
	 *
	 * @return 配下要素の数
	 */
	virtual int length() = 0;
	public:
	/**
	 * 指定のシンボル名が存在するか判定
	 * @param name シンボル名
	 * @return True = 存在
	 */
	virtual bool has_key(const FString& name) = 0;
	public:
	/**
	 * 配下要素のシンボル名を取得
	 * @param index インデックス
	 * @return シンボル名
	 */
	virtual FString key_at(int index) = 0;
	public:
	/**
	 * 配下要素のリフレクションを生成
	 * @param name シンボル名
	 * @return リフレクション
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under_of(const FString& name) = 0;
	public:
	/**
	 * 指定位置の配下要素のリフレクションを生成
	 * @param index インデックス
	 * @return リフレクション
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under_at(int index) = 0;
	public:
	/**
	 * 全ての配下要素のリフレクションを生成
	 * @param name シンボル名
	 * @return リフレクションリスト
	 */
	virtual TArray<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> unders() = 0;
	public:
	/**
	 * 指定のパスに該当するエントリーを取得
	 * @param path JSONパス
	 * @return リフレクション
	 * @throw InvalidArguments 空のJSONパスを指定
	 */
	virtual TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> fetch(const FString& path) = 0;
	// endregion
	// region 実体参照
	public:
	/**
	 *
	 * @return 実体の先頭アドレス
	 */
	virtual void* entity_at() = 0;
	// endregion
	// region 実体操作
	public:
	/**
	 * 代入
	 * @param value 値
	 * @throw NotAllowed Mapのキー/Functionに対して実行
	 * @throw IncompatibleConvertion 型の互換性が無い
	 */
	virtual void assign(FDevIReflection* value) = 0;
	public:
	/**
	 * 代入(オブジェクト)
	 * @param obj オブジェクト
	 * @throw NotAllowed オブジェクト型以外で実行
	 */
	virtual void assign_object(UObject* obj) = 0;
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
	virtual UObject* unsafe_gc_internal() = 0;
	// endregion
	// region シリアライズ
	public:
	/**
	 * JSONシリアライズ
	 * @return JSONエントリー
	 */
	virtual TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> to_json() = 0;
	public:
	/**
	 * JSONデシリアライズ
	 * @param json JSON
	 */
	virtual void from_json(FFDevJson json) = 0;
	public:
	/**
	 *
	 * @return ハッシュ値(CRC32)
	 */
	virtual int to_crc() = 0;
	public:
	/**
	 *
	 * @return JSON文字列
	 */
	virtual FString serialize() = 0;
	// endregion
	// region 演算
	public:
	/**
	 *
	 * @return 演算モジュールアダプター(リフレクション)
	 */
	virtual FDevReflectionOperationAdaptor<FDevIReflection> operation() = 0;
	// endregion
};
// class FDevSerializationProtocol
