// @tranp.meta: {"version":"0.9.26","module":{"hash":"efaad4fb42f5ce18f39ec939713d9da7","path":"FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropScalar"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/AtomConst.h"
#include "FDev/Main/Core/Reflection/Atom/Trait/AtomTraitPropBase.h"
#include "FDev/Main/Core/Reflection/TypeInspector.h"
#include "Templates/Casts.h"
#include "UObject/UnrealType.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
/**
 * 型情報トレイト(プロパティー/スカラー)
 */
class FDevAtomTraitPropScalar : public FDevAtomTraitPropBase {
	using FDevAtomTraitPropBase::FDevAtomTraitPropBase;
	public:
	/** atom_type */
	FDevAtomTypes atom_type() override {
		return FDevAtomTypes::PropScalar;
	}
	// region 一般
	public:
	/** classification */
	EFDevClassifications classification(const FDevAtom& atom) override {
		return EFDevClassifications::Scalar;
	}
	public:
	/** scalar */
	EFDevScalars scalar(const FDevAtom& atom) override {
		return FDevTypeInspector::prop_to_scalar(atom.origin_prop());
	}
	public:
	/** type_name */
	FString type_name(const FDevAtom& atom) override {
		if (CastField<FEnumProperty>(atom.origin_prop())) {
			return static_cast<FEnumProperty*>(atom.origin_prop())->GetEnum()->GetName();
		} else {
			return FDevTypeInspector::to_scalar_name(atom.scalar());
		}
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
		return atom.scalar() == other.scalar();
	}
	// endregion
	// region 属性参照・更新(親=クラス/構造体)
	public:
	/** attr_at */
	void* attr_at(const FDevAtom& atom, FFDevJson* context, void* object_at, bool traversable = true) override {
		return this->p_attr_at(atom, object_at);
	}
	public:
	/** apply_to_attr */
	void apply_to_attr(const FDevAtom& atom, FFDevJson* context, void* object_at, void* value_at) override {
		this->p_apply_to_attr(atom, object_at, value_at);
	}
	// endregion
	// region 属性参照・更新(親=配列/連想配列)
	public:
	/** element_at */
	void* element_at(const FDevAtom& atom, void* collection_at, int index, bool traversable = true) override {
		if (this->p_in_array(atom)) {
			return this->p_element_at_in_array(atom, collection_at, index);
		} else {
			return this->p_element_at_in_map(atom, collection_at, index);
		}
	}
	public:
	/** map_key_at */
	void* map_key_at(const FDevAtom& atom, void* collection_at, int index) override {
		return this->p_map_key_at(atom, collection_at, index);
	}
	public:
	/** apply_to_element */
	void apply_to_element(const FDevAtom& atom, void* collection_at, int index, void* value_at) override {
		this->p_apply_to_element(atom, collection_at, index, value_at);
	}
	// endregion
};
