// @tranp.meta: {"version":"0.9.26","module":{"hash":"acae4366f4ea57cdb010168dabc0aa5e","path":"FDev.Main.Core.Reflection.CRCHash"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "Misc/Crc.h"
#include "Serialization/BufferArchive.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/convertion.h"
// #include "tranp/app/compatible/cpp/cvar.h"
/**
 * ハッシュ(CRC32)
 */
class FDevCRCHash {
	private: FBufferArchive p__buffer;
	public:
	/**
	 * インスタンスを生成
	 */
	FDevCRCHash() : p__buffer() {}
	public:
	/**
	 * 書き込み(bool)
	 * @param value 値
	 */
	void add_bool(bool value) {
		this->p__buffer << value;
	}
	public:
	/**
	 * 書き込み(byte)
	 * @param value 値
	 */
	void add_byte(uint8 value) {
		this->p__buffer << value;
	}
	public:
	/**
	 * 書き込み(int)
	 * @param value 値
	 */
	void add_int(int value) {
		this->p__buffer << value;
	}
	public:
	/**
	 * 書き込み(int64)
	 * @param value 値
	 */
	void add_int64(int64 value) {
		this->p__buffer << value;
	}
	public:
	/**
	 * 書き込み(float)
	 * @param value 値
	 */
	void add_float(float value) {
		this->p__buffer << value;
	}
	public:
	/**
	 * 書き込み(str)
	 * @param value 値
	 */
	void add_string(const FString& value) {
		this->p__buffer << const_cast<FString&>(value);
	}
	public:
	/**
	 * 書き込み(アドレス)
	 * @param value 値
	 */
	void add_addr(void* value) {
		this->add_int64((int64((value))));
	}
	public:
	/**
	 *
	 * @return CRC32
	 */
	int to_crc() {
		return FCrc::MemCrc32(this->p__buffer.GetData(), this->p__buffer.Num());
	}
};
