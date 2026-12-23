// @tranp.meta: {"version":"0.9.26","module":{"hash":"9f77beab556ae0c969d2cef17459d4fc","path":"FDev.Main.Core.VM.Operation.CompareOperation"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "FDev/Main/Const/OpConst.h"
#include "FDev/Main/Core/Core.h"
// #include "compatible/lang/error.h"
/**
 * 比較演算モジュール
 */
class FDevCompareOperation {
	public:
	/**
	 * 比較演算(一般)
	 * @param left 左オペランド
	 * @param op 比較演算子
	 * @param right 右オペランド
	 * @return True = 一致
	 * @throw IncompatibleConvertion 対象外の演算子を指定
	 */
	template<typename T_Scalar>
	static bool general(T_Scalar left, FDevOpConst::Compare op, T_Scalar right) {
		if (op == FDevOpConst::Compare::Equal) {
			return left == right;
		} else if (op == FDevOpConst::Compare::NotEqual) {
			return left != right;
		} else if (op == FDevOpConst::Compare::Less) {
			return left < right;
		} else if (op == FDevOpConst::Compare::Greater) {
			return left > right;
		} else if (op == FDevOpConst::Compare::LessEqual) {
			return left <= right;
		} else if (op == FDevOpConst::Compare::GreaterEqual) {
			return left >= right;
		} else {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::IncompatibleConvertion]: %s"), TEXT("FDevCompareOperation::general")));
		}
	}
};
