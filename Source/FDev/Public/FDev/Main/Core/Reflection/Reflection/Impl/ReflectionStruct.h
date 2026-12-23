// @tranp.meta: {"version":"0.9.26","module":{"hash":"c5e487caf21d88f709ac949554a12702","path":"FDev.Main.Core.Reflection.Reflection.Impl.ReflectionStruct"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Lang/Json/JsonEntry.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/AtomConst.h"
#include "FDev/Main/Core/Reflection/Atom/Atoms.h"
#include "FDev/Main/Core/Reflection/Reflection/IReflection.h"
#include "FDev/Main/Core/Reflection/Reflection/Reflection.h"
#include "FDev/Main/Core/Core.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/convertion.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
/**
 * リフレクション(構造体)
 */
class FDevReflectionStruct : public FDevReflection {
	using FDevReflection::FDevReflection;
	private: FDevAtom* p__concrete_atom;
	public:
	/**
	 * インスタンスを初期化
	 */
	FDevReflectionStruct() : FDevReflection(), p__concrete_atom(nullptr) {}
	// region 型情報
	protected:
	/**
	 *
	 * @return 型情報 @immutable
	 * @throw IncompatibleConvertion JSONの型の不一致
	 */
	const FDevAtom& p_concrete_atom() override {
		if (this->p__concrete_atom) {
			return (*(this->p__concrete_atom));
		} else if (this->is_root()) {
			// ルート要素
			this->p__concrete_atom = (&(const_cast<FDevAtom&>(this->atom())));
			return (*(this->p__concrete_atom));
		} else if (this->atom().trait()->atom_type() == FDevAtomTypes::Json) {
			// JSON
			this->p__concrete_atom = (&(const_cast<FDevAtom&>(this->atom())));
			return (*(this->p__concrete_atom));
		} else if (this->atom().its(FDevAtomInquiries::Param)) {
			// 引数
			this->p__concrete_atom = (&(const_cast<FDevAtom&>(this->atom())));
			return (*(this->p__concrete_atom));
		} else if (!this->atom().is_same(FDevAtoms::from_type(FFDevJson::StaticStruct()))) {
			// メンバー変数/JSON以外
			this->p__concrete_atom = (&(const_cast<FDevAtom&>(this->atom())));
			return (*(this->p__concrete_atom));
		} else {
			// メンバー変数/JSON
			this->p__concrete_atom = (&(const_cast<FDevAtom&>(FDevAtoms::from_json((*(static_cast<FFDevJson*>(this->entity_at())))))));
			// XXX 公称型が構造体のため、Array/Object型以外は不許可
			if (this->p__concrete_atom->classification() != EFDevClassifications::Struct) {
				FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
				throw CoreError(FString::Printf(TEXT("[Errors::IncompatibleConvertion]: %s, %s, %s"), TEXT("FDevReflectionStruct::p_concrete_atom()"), *(this->p_concrete_atom()).ToString(), *(*this->p__concrete_atom).ToString()));
			}
			return (*(this->p__concrete_atom));
		}
	}
	// endregion
	// region 属性参照
	public:
	/**
	 *
	 * @return 配下要素の数
	 */
	int length() override {
		if (this->p_concrete_atom().trait()->atom_type() == FDevAtomTypes::Json) {
			return this->p_concrete_atom().length(static_cast<FFDevJson*>(this->entity_at()));
		} else {
			return this->p_concrete_atom().length(FDevAtom::Contexts::Unders);
		}
	}
	public:
	/**
	 * 指定のシンボル名が存在するか判定
	 * @param name シンボル名
	 * @return True = 存在
	 */
	bool has_key(const FString& name) override {
		if (this->p_concrete_atom().trait()->atom_type() == FDevAtomTypes::Json) {
			return this->p_concrete_atom().has_key(static_cast<FFDevJson*>(this->entity_at()), name);
		} else {
			return this->p_concrete_atom().has_key(FDevAtom::Contexts::Unders, name);
		}
	}
	public:
	/**
	 * 配下要素のシンボル名を取得
	 * @param index インデックス
	 * @return シンボル名
	 */
	FString key_at(int index) override {
		if (this->p_concrete_atom().trait()->atom_type() == FDevAtomTypes::Json) {
			return this->p_concrete_atom().key_at(static_cast<FFDevJson*>(this->entity_at()), index);
		} else {
			return this->p_concrete_atom().key_at(FDevAtom::Contexts::Unders, index);
		}
	}
	public:
	/**
	 * 配下要素のリフレクションを生成
	 * @param name シンボル名
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under_of(const FString& name) override {
		if (this->p_concrete_atom().trait()->atom_type() == FDevAtomTypes::Json) {
			FFDevJson* json_at = static_cast<FFDevJson*>(this->entity_at());
			return FDevReflection::factory()->new_json_attr((this), this->p_concrete_atom().under_of(json_at, name), json_at->by(name));
		} else {
			return FDevReflection::factory()->new_attr((this), this->p_concrete_atom().under_of(FDevAtom::Contexts::Unders, name));
		}
	}
	public:
	/**
	 * 指定位置の配下要素のリフレクションを生成
	 * @param index インデックス
	 * @return リフレクション
	 */
	TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe> under_at(int index) override {
		if (this->p_concrete_atom().trait()->atom_type() == FDevAtomTypes::Json) {
			FFDevJson* json_at = static_cast<FFDevJson*>(this->entity_at());
			return FDevReflection::factory()->new_json_attr((this), this->p_concrete_atom().under_at(json_at, index), json_at->at(index));
		} else {
			return FDevReflection::factory()->new_attr((this), this->p_concrete_atom().under_at(FDevAtom::Contexts::Unders, index));
		}
	}
	public:
	/**
	 * 全ての配下要素のリフレクションを生成
	 * @param name シンボル名
	 * @return リフレクション
	 */
	TArray<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> unders() override {
		return [&]() -> TArray<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> {
			TArray<TSharedPtr<FDevIReflection, ESPMode::NotThreadSafe>> l_ret;
			for (auto i = 0; i < this->length(); i++) {
				l_ret.Add(this->under_at(i));
			}
			return l_ret;
		}();
	}
	// endregion
	// region 実体操作
	public:
	/**
	 * 代入(JSON)
	 * @param json JSON
	 * @throw IncompatibleConvertion JSON以外に対して実行
	 */
	void assign_json(FFDevJson json) {
		if (!this->is_a(FDevAtoms::from_type(FFDevJson::StaticStruct()))) {
			FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
			throw CoreError(FString::Printf(TEXT("[Errors::IncompatibleConvertion]: %s, %s"), TEXT("FDevReflectionStruct::assign_json"), *(json).ToString()));
		}
		this->p_assign_unsafe((&(json)));
	}
	// endregion
	// region シリアライズ
	public:
	/**
	 * JSONシリアライズ
	 * @return JSONエントリー
	 */
	TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> to_json() override {
		if (this->is_a(FDevAtoms::from_type(FFDevJson::StaticStruct()))) {
			return static_cast<FFDevJson*>(this->entity_at())->to_json();
		} else {
			return FDevReflection::to_json();
		}
	}
	public:
	/**
	 * JSONデシリアライズ
	 * @param json JSON
	 */
	void from_json(FFDevJson json) override {
		if (this->is_a(FDevAtoms::from_type(FFDevJson::StaticStruct()))) {
			static_cast<FFDevJson*>(this->entity_at())->from_json(json);
		} else {
			FDevReflection::from_json(json);
		}
	}
	//endregion
};
