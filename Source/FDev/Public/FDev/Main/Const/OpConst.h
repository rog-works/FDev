// @tranp.meta: {"version":"0.9.25","module":{"hash":"fe26eae7e628ae2e4e5875cca453cdcd","path":"FDev.Main.Const.OpConst"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
// #include "enum.h"
// #include "tranp/app/compatible/python/embed.h"
/**
 * 演算子
 */
class FDevOpConst {
	/**
	 * 論理演算子
	 */
	public: enum class Logic {
		And,
		Or,
	};
	/**
	 * 比較演算子
	 */
	public: enum class Compare {
		Equal,
		NotEqual,
		Less,
		Greater,
		LessEqual,
		GreaterEqual,
		In,
		NotIn,
		Is,
		IsNot,
	};
	/**
	 * 算術演算子
	 */
	public: enum class Airthmetic {
		Add,
		Sub,
		Mul,
		Div,
		Mod,
	};
	/**
	 * 演算カテゴリー
	 */
	public: enum class Domains {
		Logic,
		Compare,
		Airthmetic,
	};
	public:
	/**
	 *
	 * @param op_str 論理演算子(文字列)
	 * @return 論理演算子
	 */
	static Logic to_logic(const FString& op_str) {
		static TMap<FString, FDevOpConst::Logic> to_op = {
			{"and", FDevOpConst::Logic::And},
			{"or", FDevOpConst::Logic::Or},
		};
		return to_op[op_str];
	}
	public:
	/**
	 *
	 * @param op_str 比較演算子(文字列)
	 * @return 比較演算子
	 */
	static Compare to_compare(const FString& op_str) {
		static TMap<FString, FDevOpConst::Compare> to_op = {
			{"==", FDevOpConst::Compare::Equal},
			{"!=", FDevOpConst::Compare::NotEqual},
			{"<", FDevOpConst::Compare::Less},
			{">", FDevOpConst::Compare::Greater},
			{"<=", FDevOpConst::Compare::LessEqual},
			{">=", FDevOpConst::Compare::GreaterEqual},
			{"in", FDevOpConst::Compare::In},
			{"not in", FDevOpConst::Compare::NotIn},
			{"is", FDevOpConst::Compare::Is},
			{"is not", FDevOpConst::Compare::IsNot},
		};
		return to_op[op_str];
	}
	public:
	/**
	 *
	 * @param op_str 算術演算子(文字列)
	 * @return 算術演算子
	 */
	static Airthmetic to_airthmetic(const FString& op_str) {
		static TMap<FString, FDevOpConst::Airthmetic> to_op = {
			{"+", FDevOpConst::Airthmetic::Add},
			{"-", FDevOpConst::Airthmetic::Sub},
			{"*", FDevOpConst::Airthmetic::Mul},
			{"/", FDevOpConst::Airthmetic::Div},
			{"%", FDevOpConst::Airthmetic::Mod},
		};
		return to_op[op_str];
	}
};
