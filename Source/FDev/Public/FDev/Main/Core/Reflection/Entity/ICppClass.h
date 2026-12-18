// @tranp.meta: {"version":"0.9.25","module":{"hash":"b2c07746a46662605631bfa93f7b56e5","path":"FDev.Main.Core.Reflection.Entity.ICppClass"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
// #include "abc.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "tranp/app/lang/annotation.h"
// #include "compatible/ood.h"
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
