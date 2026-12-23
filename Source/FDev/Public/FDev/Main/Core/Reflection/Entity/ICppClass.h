// @tranp.meta: {"version":"0.9.26","module":{"hash":"7e727f27081c21393c88d8f8b618015b","path":"FDev.Main.Core.Reflection.Entity.ICppClass"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
// #include "abc.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "tranp/app/lang/annotation.h"
// #include "compatible/lang/ood.h"
/**
 * C++クラス(インターフェイス)
 */
class FDevICppClass {
	public:
	/**
	 * インスタンスを破棄
	 */
	virtual ~FDevICppClass() = default;
	public:
	/**
	 *
	 * @return 文字列表現
	 */
	virtual FString ToString() const = 0;
};
