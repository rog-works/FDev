// @tranp.meta: {"version":"0.9.25","module":{"hash":"5b31207fdc8b7d37f9c2227bae736543","path":"FDev.Main.Core.Reflection.Entity.EntityCalls"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "FDev/Main/Core/Lang/Convertion.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitTypeFunction.h"
#include "HAL/UnrealMemory.h"
#include "Templates/Casts.h"
#include "UObject/Object.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
/**
 * 関数コールの実体プロクシー(引数・戻り値を管理)
 * @note
 * ```
 * ### read_onlyに関して
 * * リフレクション経由の代入を禁止する目的で利用
 * * このクラスにおいては特に何も影響しない
 * ```
 */
class FDevEntityCalls {
	// class Body
	public: const FDevAtom& atom;
	public: bool read_only;
	private: void* p__body_at;
	public:
	/**
	 * インスタンスを生成
	 * @param Atom 型情報 @immutable
	 */
	FDevEntityCalls(const FDevAtom& atom) : atom(atom), read_only(false), p__body_at(FDevEntityCalls::make_body(atom)) {}
	// method __del__
	public:
	/**
	 * インスタンスを破棄
	 */
	~FDevEntityCalls() {
		if (this->p__body_at == nullptr) {
			return;
		}
		FDevAtomTraitTypeFunction* atom_trait = static_cast<FDevAtomTraitTypeFunction*>(this->atom.trait());
		for (auto& [key, attr] : atom_trait->returns(this->atom)) {
			attr.origin_prop()->DestroyValue(attr.attr_at(FDevAtom::Contexts::Params, this->entity_at(), false));
		}
		for (auto& [key, attr] : atom_trait->params(this->atom)) {
			attr.origin_prop()->DestroyValue(attr.attr_at(FDevAtom::Contexts::Params, this->entity_at(), false));
		}
		FMemory::Free(this->p__body_at);
	}
	public:
	/**
	 * コピーコンストラクター @ignore
	 */
	FDevEntityCalls(const FDevEntityCalls& other) = delete;
	// class_method make_body
	public:
	/**
	 * 実体を生成 @cpp
	 * @param Atom 型情報 @immutable
	 * @return 実体の先頭アドレス
	 */
	static void* make_body(const FDevAtom& atom) {
		UStruct* utype = atom.origin_utype();
		int size = utype->GetStructureSize();
		if (Cast<UFunction>(utype)) {
			size = CastChecked<UFunction>(utype)->ParmsSize;
		}
		void* body_at = FMemory::Malloc(size);
		FMemory::Memzero(body_at, size);
		FDevAtomTraitTypeFunction* atom_trait = static_cast<FDevAtomTraitTypeFunction*>(atom.trait());
		for (auto& [key, attr] : atom_trait->params(atom)) {
			attr.origin_prop()->InitializeValue(attr.attr_at(FDevAtom::Contexts::Params, body_at, false));
		}
		for (auto& [key, attr] : atom_trait->returns(atom)) {
			attr.origin_prop()->InitializeValue(attr.attr_at(FDevAtom::Contexts::Params, body_at, false));
		}
		return body_at;
	}
	public:
	/**
	 *
	 * @return 実体の先頭アドレス
	 */
	void* entity_at() {
		return FDevsafe_addr(this->p__body_at);
	}
};
