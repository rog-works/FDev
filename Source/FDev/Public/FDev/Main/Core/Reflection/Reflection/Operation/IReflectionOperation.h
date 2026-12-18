// @tranp.meta: {"version":"0.9.25","module":{"hash":"c52e12a7e51893ba4428cbf985405e35","path":"FDev.Main.Core.Reflection.Reflection.Operation.IReflectionOperation"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "FDev/Main/Const/OpConst.h"
// #include "abc.h"
// #include "tranp/app/compatible/cpp/cvar.h"
/**
 * 演算モジュール(インターフェイス)
 */
template<typename T>
class FDevIReflectionOperation {
	public:
	/**
	 * 論理演算
	 * @param left 左オペランド
	 * @param op 論理演算子
	 * @param right 右オペランド
	 * @return True = 真
	 * @throw IncompatibleConvertion 互換性のない型同士を比較
	 */
	virtual bool logic(T* left, FDevOpConst::Logic op, T* right) = 0;
	public:
	/**
	 * 論理演算(否定)
	 * @param operand オペランド
	 * @return True = 真
	 * @throw IncompatibleConvertion 互換性のない型同士を比較
	 */
	virtual bool logic_not(T* operand) = 0;
	public:
	/**
	 * 比較演算
	 * @param left 左オペランド
	 * @param op 比較演算子
	 * @param right 右オペランド
	 * @return True = 一致
	 * @throw IncompatibleConvertion 互換性のない型同士を比較
	 */
	virtual bool compare(T* left, FDevOpConst::Compare op, T* right) = 0;
	public:
	/**
	 * 算術演算(数字)
	 * @param left 左オペランド
	 * @param op 算術演算子
	 * @param right 右オペランド
	 * @return 演算結果
	 * @throw IncompatibleConvertion 互換性のない型同士を演算
	 * @note
	 * ```
	 * * 画一的に処理するため結果は全てfloatとする
	 * * 利用側で必要に応じてキャストすること
	 * ```
	 */
	virtual float calc_number(T* left, FDevOpConst::Airthmetic op, T* right) = 0;
	public:
	/**
	 * 算術演算(文字列)
	 * @param left 左オペランド
	 * @param op 算術演算子
	 * @param right 右オペランド
	 * @return 演算結果
	 * @throw IncompatibleConvertion 互換性のない型同士を演算
	 * @note str同士の文字連結のみサポート
	 */
	virtual FString calc_string(T* left, FDevOpConst::Airthmetic op, T* right) = 0;
	public:
	/**
	 *
	 * @param value 値
	 * @return 変換後の値
	 */
	virtual bool to_bool(T* value) = 0;
	public:
	/**
	 *
	 * @param value 値
	 * @return 変換後の値
	 */
	virtual int to_int(T* value) = 0;
	public:
	/**
	 *
	 * @param value 値
	 * @return 変換後の値
	 */
	virtual float to_float(T* value) = 0;
	public:
	/**
	 *
	 * @param value 値
	 * @return 変換後の値
	 */
	virtual FString to_string(T* value) = 0;
	public:
	/**
	 * 代入可否を判定
	 * @param receiver 代入先
	 * @param value 値
	 * @return True = 代入出来る
	 * @note
	 * ```
	 * ### 代入条件
	 * クラス: 同じか派生クラス
	 * スカラー: 数値型同士/文字列型同士
	 * タイプ変数: タイプ変数同士
	 * それ以外: 完全一致
	 * ```
	 */
	virtual bool assignable(T* receiver, T* value) = 0;
	public:
	/**
	 * 代入(スカラー)
	 * @param receiver 代入先
	 * @param value 値
	 * @throw IncompatibleConvertion 互換性のない代入
	 */
	virtual void assign_for_scalar(T* receiver, T* value) = 0;
};
/**
 * 演算モジュールアダプター
 */
template<typename T>
class FDevReflectionOperationAdaptor {
	private: T* p__receiver;
	private: FDevIReflectionOperation<T>* p__operation;
	public:
	/**
	 * インスタンスを生成
	 * @param receiver レシーバー
	 * @param operation 演算モジュール
	 */
	FDevReflectionOperationAdaptor(T* receiver, FDevIReflectionOperation<T>* operation) : p__receiver(receiver), p__operation(operation) {}
	public:
	/**
	 * 論理演算
	 * @param op 論理演算子
	 * @param right 右オペランド
	 * @return True = 真
	 * @throw IncompatibleConvertion 互換性のない型同士を比較
	 */
	bool logic(FDevOpConst::Logic op, T* right) {
		return this->p__operation->logic(this->p__receiver, op, right);
	}
	public:
	/**
	 * 論理演算(否定)
	 * @param operand オペランド
	 * @return True = 真
	 * @throw IncompatibleConvertion 互換性のない型同士を比較
	 */
	bool logic_not() {
		return this->p__operation->logic_not(this->p__receiver);
	}
	public:
	/**
	 * 比較演算
	 * @param op 比較演算子
	 * @param right 右オペランド
	 * @return True = 一致
	 * @throw IncompatibleConvertion 互換性のない型同士を比較
	 */
	bool compare(FDevOpConst::Compare op, T* right) {
		return this->p__operation->compare(this->p__receiver, op, right);
	}
	public:
	/**
	 * 算術演算(数字)
	 * @param op 算術演算子
	 * @param right 右オペランド
	 * @return 演算結果
	 * @throw IncompatibleConvertion 互換性のない型同士を演算
	 * @note
	 * ```
	 * * 画一的に処理するため結果は全てfloatとする
	 * * 利用側で必要に応じてキャストすること
	 * ```
	 */
	float calc_number(FDevOpConst::Airthmetic op, T* right) {
		return this->p__operation->calc_number(this->p__receiver, op, right);
	}
	public:
	/**
	 * 算術演算(文字列)
	 * @param op 算術演算子
	 * @param right 右オペランド
	 * @return 演算結果
	 * @throw IncompatibleConvertion 互換性のない型同士を演算
	 * @note str同士の文字連結のみサポート
	 */
	FString calc_string(FDevOpConst::Airthmetic op, T* right) {
		return this->p__operation->calc_string(this->p__receiver, op, right);
	}
	public:
	/**
	 *
	 * @return 変換後の値
	 */
	bool to_bool() {
		return this->p__operation->to_bool(this->p__receiver);
	}
	public:
	/**
	 *
	 * @return 変換後の値
	 */
	int to_int() {
		return this->p__operation->to_int(this->p__receiver);
	}
	public:
	/**
	 *
	 * @return 変換後の値
	 */
	float to_float() {
		return this->p__operation->to_float(this->p__receiver);
	}
	public:
	/**
	 *
	 * @return 変換後の値
	 */
	FString to_string() {
		return this->p__operation->to_string(this->p__receiver);
	}
	public:
	/**
	 * 代入可否を判定
	 * @param value 値
	 * @return True = 代入出来る
	 * @note
	 * ```
	 * ### 代入条件
	 * クラス: 同じか派生クラス
	 * スカラー: 数値型同士/文字列型同士
	 * タイプ変数: タイプ変数同士
	 * それ以外: 完全一致
	 * ```
	 */
	bool assignable(T* value) {
		return this->p__operation->assignable(this->p__receiver, value);
	}
	public:
	/**
	 * 代入(スカラー)
	 * @param receiver 代入先
	 * @param value 値
	 * @throw IncompatibleConvertion 互換性のない代入
	 */
	void assign_for_scalr(T* value) {
		return this->p__operation->assign_for_scalar(this->p__receiver, value);
	}
};
