// @tranp.meta: {"version":"0.9.25","module":{"hash":"0ccb78ea703b1687296a5893fda6034c","path":"FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropBase"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/AtomConst.h"
#include "FDev/Main/Core/Reflection/Atom/AtomTrait.h"
#include "FDev/Main/Core/Reflection/TypeInspector.h"
#include "Templates/Casts.h"
#include "UObject/Object.h"
#include "UObject/UnrealType.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
/**
 * 型情報トレイト(プロパティー/基底)
 */
class FDevAtomTraitPropBase : public FDevAtomTrait {
	using FDevAtomTrait::FDevAtomTrait;
	// region 一般
	protected:
	/** p_its */
	bool p_its(const FDevAtom& atom, FDevAtomInquiries inquiry) {
		if (inquiry == FDevAtomInquiries::Param) {
			return FDevTypeInspector::is_prop_param(atom.origin_prop());
		} else if (inquiry == FDevAtomInquiries::Return) {
			return FDevTypeInspector::is_prop_return(atom.origin_prop());
		} else if (inquiry == FDevAtomInquiries::Replicable) {
			return atom.origin_prop()->HasAnyPropertyFlags(EPropertyFlags::CPF_Net);
		} else {
			return FDevAtomTrait::its(atom, inquiry);
		}
	}
	// endregion
	// region 属性参照・更新(親=クラス/構造体)
	protected:
	/** p_attr_at_addr_traverse */
	void* p_attr_at_addr_traverse(const FDevAtom& atom, void* object_at) {
		return CastFieldChecked<FObjectProperty>(atom.origin_prop())->GetObjectPropertyValue_InContainer(object_at);
	}
	protected:
	/** p_attr_at */
	void* p_attr_at(const FDevAtom& atom, void* object_at) {
		return atom.origin_prop()->ContainerPtrToValuePtr<void>(object_at);
	}
	// method p_apply_to_attr_addr
	// method p_apply_to_attr
	protected:
	/** p_apply_to_attr_addr */
	void p_apply_to_attr_addr(const FDevAtom& atom, void* object_at, void* value_at) {
		// XXX `void* value_at`は実体参照(`*value_at`)した上で代入されるため、ダブルポインターとして渡すことでアドレス値を更新する
		atom.origin_prop()->CopyCompleteValue(this->attr_at(atom, FDevAtom::Contexts::Unders, object_at, false), (&(value_at)));
	}
	protected:
	/** p_apply_to_attr */
	void p_apply_to_attr(const FDevAtom& atom, void* object_at, void* value_at) {
		atom.origin_prop()->CopyCompleteValue(this->attr_at(atom, FDevAtom::Contexts::Unders, object_at), value_at);
	}
	// endregion
	// region 属性参照・更新(親=配列/連想配列)
	protected:
	/** p_in_array */
	bool p_in_array(const FDevAtom& atom) {
		return atom.origin_prop()->GetOwner<FArrayProperty>() != nullptr;
	}
	protected:
	/** p_element_at_in_array_addr_traverse */
	void* p_element_at_in_array_addr_traverse(const FDevAtom& atom, void* collection_at, int index) {
		return CastFieldChecked<FObjectProperty>(atom.origin_prop())->GetObjectPropertyValue_InContainer(this->p_element_at_in_array(atom, collection_at, index));
	}
	protected:
	/** p_element_at_in_array */
	void* p_element_at_in_array(const FDevAtom& atom, void* collection_at, int index) {
		return FScriptArrayHelper(atom.origin_prop()->GetOwnerChecked<FArrayProperty>(), collection_at).GetRawPtr(index);
	}
	protected:
	/** p_element_at_in_map_addr_traverse */
	void* p_element_at_in_map_addr_traverse(const FDevAtom& atom, void* collection_at, int index) {
		return CastFieldChecked<FObjectProperty>(atom.origin_prop())->GetObjectPropertyValue(this->p_element_at_in_map(atom, collection_at, index));
	}
	protected:
	/** p_element_at_in_map */
	void* p_element_at_in_map(const FDevAtom& atom, void* collection_at, int index) {
		FScriptMapHelper helper{atom.origin_prop()->GetOwnerChecked<FMapProperty>(), collection_at};
		return helper.GetValuePtr(helper.FindInternalIndex(index));
	}
	protected:
	/** p_map_key_at_addr */
	void* p_map_key_at_addr(const FDevAtom& atom, void* collection_at, int index) {
		return CastFieldChecked<FObjectProperty>(atom.origin_prop())->GetObjectPropertyValue(this->p_map_key_at(atom, collection_at, index));
	}
	protected:
	/** p_map_key_at */
	void* p_map_key_at(const FDevAtom& atom, void* collection_at, int index) {
		FScriptMapHelper helper{atom.origin_prop()->GetOwnerChecked<FMapProperty>(), collection_at};
		return helper.GetKeyPtr(helper.FindInternalIndex(index));
	}
	// method p_apply_to_element_addr
	// method p_apply_to_element
	protected:
	/** p_apply_to_element_addr */
	void p_apply_to_element_addr(const FDevAtom& atom, void* collection_at, int index, void* value_at) {
		atom.origin_prop()->CopyCompleteValue(this->element_at(atom, collection_at, index, false), (&(value_at)));
	}
	protected:
	/** p_apply_to_element */
	void p_apply_to_element(const FDevAtom& atom, void* collection_at, int index, void* value_at) {
		atom.origin_prop()->CopyCompleteValue(this->element_at(atom, collection_at, index), value_at);
	}
	// endregion
};
