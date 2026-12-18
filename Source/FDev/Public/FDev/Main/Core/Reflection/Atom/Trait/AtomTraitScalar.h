// @tranp.meta: {"version":"0.9.25","module":{"hash":"43a5f1c3c372fab099df151e04a47e03","path":"FDev.Main.Core.Reflection.Atom.Trait.AtomTraitScalar"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/AtomConst.h"
#include "FDev/Main/Core/Reflection/Atom/AtomTrait.h"
#include "FDev/Main/Core/Reflection/Entity/EntityScalar.h"
#include "FDev/Main/Core/Reflection/TypeInspector.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
/**
 * 型情報トレイト(スカラー)
 */
class FDevAtomTraitScalar : public FDevAtomTrait {
	using FDevAtomTrait::FDevAtomTrait;
	public:
	/** atom_type */
	FDevAtomTypes atom_type() override {
		return FDevAtomTypes::Scalar;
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
		return atom.origin_scalar();
	}
	public:
	/** type_name */
	FString type_name(const FDevAtom& atom) override {
		return FDevTypeInspector::to_scalar_name(atom.scalar());
	}
	public:
	/** dsn */
	FString dsn(const FDevAtom& atom) override {
		return "";
	}
	public:
	/** its */
	bool its(const FDevAtom& atom, FDevAtomInquiries inquiry) override {
		// XXX 静的/一時データとして扱い、Reflection上のシリアライズは非推奨とする
		if (inquiry == FDevAtomInquiries::Replicable) {
			return false;
		} else {
			return FDevAtomTrait::its(atom, inquiry);
		}
	}
	public:
	/** is_same_strict */
	bool is_same_strict(const FDevAtom& atom, const FDevAtom& other) override {
		return atom.scalar() == other.scalar();
	}
	// endregion
	// region 属性更新(親=スカラー)
	public:
	/** apply_entity */
	void apply_entity(const FDevAtom& atom, void* object_at, void* value_at) override {
		if (atom.scalar() == EFDevScalars::Boolean) {
			static_cast<FDevEntityScalar*>(object_at)->value.Set<bool>((*(static_cast<bool*>(value_at))));
		} else if (atom.scalar() == EFDevScalars::Integer) {
			static_cast<FDevEntityScalar*>(object_at)->value.Set<int>((*(static_cast<int*>(value_at))));
		} else if (atom.scalar() == EFDevScalars::Float) {
			static_cast<FDevEntityScalar*>(object_at)->value.Set<float>((*(static_cast<float*>(value_at))));
		} else if (atom.scalar() == EFDevScalars::String) {
			static_cast<FDevEntityScalar*>(object_at)->value.Set<FString>((*(static_cast<FString*>(value_at))));
		}
	}
	// endregion
};
