// @tranp.meta: {"version":"0.9.25","module":{"hash":"a743c54ae0468d4736c2733e768c0582","path":"FDev.Main.Core.Logs"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include <functional>
// #include "enum.h"
// #include "typing.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/helper/env/py_environ.h"
// #include "compatible/lang/enum.h"
/**
 * ロガー
 */
class Logs {
	/**
	 * ログ出力フラグ
	 * @note XXX 最上位バイトを使うとC++でコンパイルエラーになるため使用禁止
	 */
	public: enum class Flags {
		lifecycle = 0x00000001,
		asset = 0x00000002,
		locator = 0x00000004,
		observer = 0x00000008,
		defer = 0x00000010,
		state = 0x00000020,
		net = 0x00000040,
		vm = 0x00000080,
		framework = 0x00000100,
		ui = 0x00000200,
		frontend = 0x00000400,
		editor = 0x00000800,
		all = 0x0fffffff,
	};
	/**
	 * ログの入出力先
	 */
	public: enum class Destinations {
		defaults = 0x0001,
		anim = 0x0002,
		timer = 0x0004,
		input = 0x0008,
		vwatch = 0x0010,
		vprojection = 0x0020,
		all = 0xffff,
	};
	public: inline static bool enabled = true;
	private: inline static int p__dest_in = (int(Destinations::defaults));
	private: inline static int p__dest_out = (int(Destinations::defaults));
	private: inline static int p__flags = (int(Flags::all));
	// region 出力フラグ管理
	// class_method ok
	public:
	/**
	 *
	 * @param flag ログ出力フラグ
	 * @return True = 出力有効
	 * @note @cpp
	 */
	static bool ok(Flags flag) {
		return Logs::enabled && (Logs::p__dest_in & Logs::p__dest_out) != 0 && (Logs::p__flags & (int(flag))) != 0;
	}
	public:
	/**
	 *
	 * @param destination 入力元
	 * @return True = 出力有効
	 */
	static bool dest_in_ok(Destinations destination) {
		return (Logs::p__dest_in & (int(destination))) != 0;
	}
	public:
	/**
	 * 入力元追加
	 * @param destination 入力元
	 */
	static void dest_in_on(Destinations destination) {
		Logs::p__dest_in |= (int(destination));
	}
	public:
	/**
	 * 入力元削除
	 * @param destination 入力元
	 */
	static void dest_in_off(Destinations destination) {
		Logs::p__dest_in &= ~(int(destination));
	}
	public:
	/**
	 * 出力先変更
	 * @param destination 出力先 (default = defaults)
	 */
	static void dest_out(Destinations destination = Destinations::defaults) {
		Logs::p__dest_out = (int(destination));
	}
	public:
	/**
	 *
	 * @param flag ログ出力フラグ
	 * @return True = 出力有効(個別)
	 */
	static bool flag_ok(Flags flag) {
		return (Logs::p__flags & (int(flag))) != 0;
	}
	public:
	/**
	 * 出力追加
	 * @param flag ログ出力フラグ
	 */
	static void on(Flags flag) {
		Logs::p__flags |= (int(flag));
	}
	public:
	/**
	 * 出力削除
	 * @param flag ログ出力フラグ
	 */
	static void off(Flags flag) {
		Logs::p__flags &= ~(int(flag));
	}
	// endregion
	// region ログ出力
	// class_method warning
	// class_method error
	// class_method lifecycle
	// class_method asset
	// class_method locator
	// class_method observer
	// class_method defer
	// class_method state
	// class_method net
	// class_method vm
	// class_method framework
	// class_method ui
	// class_method frontend
	// class_method editor
	// class_method p__put
	// endregion
};
