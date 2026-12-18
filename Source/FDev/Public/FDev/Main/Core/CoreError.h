// @tranp.meta: {"version":"0.9.25","module":{"hash":"1dd2320c51933cb1788e77e8a633fc9b","path":"FDev.Main.Core.CoreError"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
// #include "typing.h"
// #include "tranp/app/compatible/python/embed.h"
/**
 * 例外(アプリケーション)
 * @note
 * ```
 * * トランスパイル後に参照されるクラスのため、Python上は原則使用禁止
 * @see compatible.lang.error.CoreError
 * @see data/template/statement/throw.j2
 * ```
 */
class CoreError : public std::exception {
	using std::exception::exception;
	private: FString p__message;
	public:
	/**
	 * インスタンスを生成
	 * @param message エラーメッセージ
	 */
	CoreError(const FString& message) : exception(), p__message(message) {}
	public:
	/**
	 *
	 * @return エラーメッセージ @immutable
	 */
	const FString& message() const {
		return this->p__message;
	}
};
