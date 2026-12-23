// @tranp.meta: {"version":"0.9.26","module":{"hash":"a35317958058f7ae0ba6ab13618d4033","path":"FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropTypeVar"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/AtomConst.h"
#include "FDev/Main/Core/Reflection/Atom/Atoms.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitPropBase.h"
#include "FDev/Main/Core/Reflection/ClassDSN.h"
#include "Templates/Casts.h"
#include "UObject/Object.h"
#include "UObject/UnrealType.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/convertion.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
/**
 * 型情報トレイト(プロパティー/タイプ変数)
 */
class FDevAtomTraitPropTypeVar : public FDevAtomTraitPropBase {
	using FDevAtomTraitPropBase::FDevAtomTraitPropBase;
	private: FDevAtom* p__atom;
	public:
	/**
	 * インスタンスを生成
	 */
	FDevAtomTraitPropTypeVar() : FDevAtomTraitPropBase(), p__atom(nullptr) {}
	public:
	/** atom_type */
	FDevAtomTypes atom_type() override {
		return FDevAtomTypes::PropTypeVar;
	}
	// region 一般
	public:
	/** classification */
	EFDevClassifications classification(const FDevAtom& atom) override {
		return EFDevClassifications::TypeVar;
	}
	public:
	/** scalar */
	EFDevScalars scalar(const FDevAtom& atom) override {
		return EFDevScalars::NoScalar;
	}
	public:
	/** type_name */
	FString type_name(const FDevAtom& atom) override {
		// 属性の型としてはUClass以外の情報を持たないため、サブタイプはUObject固定
		return FString::Printf(TEXT("%s<%s>"), *UClass::StaticClass()->GetName(), *UObject::StaticClass()->GetName());
	}
	public:
	/** dsn */
	FString dsn(const FDevAtom& atom) override {
		return atom.origin_prop()->GetPathName();
	}
	public:
	/** its */
	bool its(const FDevAtom& atom, FDevAtomInquiries inquiry) override {
		return this->p_its(atom, inquiry);
	}
	public:
	/** is_same_strict */
	bool is_same_strict(const FDevAtom& atom, const FDevAtom& other) override {
		if (other.trait()->atom_type() == FDevAtomTypes::TypeTypeVar) {
			return this->p__uclass(atom) == other.origin_utype();
		} else {
			return this->p__uclass(atom) == this->p__uclass(other);
		}
	}
	// endregion
	// region 一般(クラス/構造体)
	public:
	/** class_dsn */
	FString class_dsn(const FDevAtom& atom) override {
		return FDevClassDSN::from_type(this->p__uclass(atom)).dsn;
	}
	public:
	/** is_a */
	bool is_a(const FDevAtom& atom, const FDevAtom& base) override {
		// XXX baseはTypeObject以外ほぼあり得ないので限定的に判定
		return this->p__uclass(atom)->IsChildOf(static_cast<UClass*>(base.origin_utype()));
	}
	// endregion
	// region メソッド
	public:
	/** has_method */
	bool has_method(const FDevAtom& atom, const FString& method_name) override {
		return this->p__resolve(atom).has_method(method_name);
	}
	public:
	/** method_of */
	const FDevAtom& method_of(const FDevAtom& atom, const FString& method_name) override {
		return this->p__resolve(atom).method_of(method_name);
	}
	// endregion
	// region 属性参照・更新(親=クラス/構造体)
	public:
	/** attr_at */
	void* attr_at(const FDevAtom& atom, FFDevJson* context, void* object_at, bool traversable = true) override {
		if (traversable) {
			return this->p_attr_at_addr_traverse(atom, object_at);
		} else {
			return this->p_attr_at(atom, object_at);
		}
	}
	public:
	/** apply_to_attr */
	void apply_to_attr(const FDevAtom& atom, FFDevJson* context, void* object_at, void* value_at) override {
		this->p_apply_to_attr_addr(atom, object_at, value_at);
	}
	// endregion
	// region 属性参照・更新(親=配列/連想配列)
	public:
	/** element_at */
	void* element_at(const FDevAtom& atom, void* collection_at, int index, bool traversable = true) override {
		if (this->p_in_array(atom)) {
			if (traversable) {
				return this->p_element_at_in_array_addr_traverse(atom, collection_at, index);
			} else {
				return this->p_element_at_in_array(atom, collection_at, index);
			}
		} else {
			if (traversable) {
				return this->p_element_at_in_map_addr_traverse(atom, collection_at, index);
			} else {
				return this->p_element_at_in_map(atom, collection_at, index);
			}
		}
	}
	public:
	/** map_key_at */
	void* map_key_at(const FDevAtom& atom, void* collection_at, int index) override {
		return this->p_map_key_at_addr(atom, collection_at, index);
	}
	public:
	/** apply_to_element */
	void apply_to_element(const FDevAtom& atom, void* collection_at, int index, void* value_at) override {
		this->p_apply_to_element_addr(atom, collection_at, index, value_at);
	}
	// endregion
	// region その他
	private:
	/**
	 *
	 * @param atom 型情報 @immutable
	 * @return クラスの型情報
	 */
	UClass* p__uclass(const FDevAtom& atom) {
		return CastFieldChecked<FObjectProperty>(atom.origin_prop())->PropertyClass;
	}
	private:
	/**
	 *
	 * @param atom 型情報 @immutable
	 * @return 型情報 @immutable
	 */
	const FDevAtom& p__resolve(const FDevAtom& atom) {
		if (!this->p__atom) {
			this->p__atom = (&(const_cast<FDevAtom&>(FDevAtoms::from_type_var(this->p__uclass(atom)))));
		}
		return (*(this->p__atom));
	}
	// endregion
};
