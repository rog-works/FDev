// @tranp.meta: {"version":"0.9.26","module":{"hash":"0f5fb1a85eeb94cbf1e6fd3a9927ad27","path":"FDev.Main.Core.Reflection.Atom.Atoms"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Lang/Json/JsonParser.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/AtomConst.h"
#include "FDev/Main/Core/Reflection/Atom/AtomTrait.h"
#include "FDev/Main/Core/Reflection/ClassDSN.h"
#include "FDev/Main/Core/Reflection/TypeInspector.h"
#include "UObject/Object.h"
#include "UObject/UnrealType.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
/**
 * Atomプロバイダー
 */
class FDevAtoms {
	private: inline static TSharedPtr<FDevIAtomTraitFactory, ESPMode::NotThreadSafe> p__TraitFactory = nullptr;
	private: inline static TMap<UStruct*, TSharedPtr<FDevAtomTrait, ESPMode::NotThreadSafe>> p__TraitTypes = {};
	private: inline static TMap<FProperty*, TSharedPtr<FDevAtomTrait, ESPMode::NotThreadSafe>> p__TraitProps = {};
	private: inline static TMap<FDevAtomTypes, TSharedPtr<FDevAtomTrait, ESPMode::NotThreadSafe>> p__TraitSpecs = {};
	private: inline static TMap<UStruct*, TSharedPtr<FDevAtom, ESPMode::NotThreadSafe>> p__AtomTypes = {};
	private: inline static TMap<UClass*, TSharedPtr<FDevAtom, ESPMode::NotThreadSafe>> p__AtomTypeVars = {};
	private: inline static TMap<FProperty*, TSharedPtr<FDevAtom, ESPMode::NotThreadSafe>> p__AtomProps = {};
	private: inline static TMap<FDevJsonEntryTypes, TSharedPtr<FDevAtom, ESPMode::NotThreadSafe>> p__AtomJsons = {};
	private: inline static TMap<EFDevScalars, TSharedPtr<FDevAtom, ESPMode::NotThreadSafe>> p__AtomScalars = {};
	public:
	/**
	 * 型情報からインスタンスを生成
	 * @param utype 型情報
	 * @return 型情報(クラス・構造体・関数) @immutable
	 */
	static const FDevAtom& from_type(UStruct* utype) {
		if ((!FDevAtoms::p__AtomTypes.Contains(utype))) {
			FDevAtoms::p__AtomTypes.Add(utype, FDevAtom::make_root(utype, FDevAtoms::new_trait_type(utype)));
		}
		return (*(FDevAtoms::p__AtomTypes[utype]));
	}
	public:
	/**
	 * 型情報からインスタンスを生成
	 * @param uclass 型情報
	 * @return 型情報(タイプ変数) @immutable
	 */
	static const FDevAtom& from_type_var(UClass* uclass) {
		if ((!FDevAtoms::p__AtomTypeVars.Contains(uclass))) {
			FDevAtoms::p__AtomTypeVars.Add(uclass, FDevAtom::make_root(uclass, FDevAtoms::new_trait_spec(FDevAtomTypes::TypeTypeVar)));
		}
		return (*(FDevAtoms::p__AtomTypeVars[uclass]));
	}
	public:
	/**
	 * Jsonからインスタンスを生成
	 * @param json JSON
	 * @return 型情報(JSON) @immutable
	 */
	static const FDevAtom& from_json(FFDevJson json) {
		if ((!FDevAtoms::p__AtomJsons.Contains(json.entry_type()))) {
			FDevAtoms::p__AtomJsons.Add(json.entry_type(), FDevAtom::make_json(json.entry_type(), FDevAtoms::new_trait_spec(FDevAtomTypes::Json)));
		}
		return (*(FDevAtoms::p__AtomJsons[json.entry_type()]));
	}
	public:
	/**
	 * 値型の種別からインスタンスを生成
	 * @param scalar 値型の種別
	 * @return 型情報(スカラー) @immutable
	 */
	static const FDevAtom& from_scalar(EFDevScalars scalar) {
		if ((!FDevAtoms::p__AtomScalars.Contains(scalar))) {
			FDevAtoms::p__AtomScalars.Add(scalar, FDevAtom::make_scalar(scalar, FDevAtoms::new_trait_spec(FDevAtomTypes::Scalar)));
		}
		return (*(FDevAtoms::p__AtomScalars[scalar]));
	}
	public:
	/**
	 * 配下要素のインスタンスを生成(プロパティー)
	 * @param prop プロパティー情報
	 * @return 型情報(属性) @immutable
	 */
	static const FDevAtom& for_under_prop(FProperty* prop) {
		if ((!FDevAtoms::p__AtomProps.Contains(prop))) {
			FDevAtoms::p__AtomProps.Add(prop, FDevAtom::make_under_prop(prop, FDevAtoms::new_trait_prop(prop)));
		}
		return (*(FDevAtoms::p__AtomProps[prop]));
	}
	public:
	/**
	 *
	 * @return 型情報トレイトファクトリー
	 */
	static FDevIAtomTraitFactory* trait_factory() {
		if (!FDevAtoms::p__TraitFactory) {
			UClass* uclass = FDevClassDSN::from_module_path("FDev.Main.Core.Reflection.Atom.AtomTraitFactory.AtomModuleFactory").resolve_class();
			FDevAtoms::p__TraitFactory = NewObject<UFDevIAtomModuleFactory>(uclass, uclass)->factory();
		}
		return (FDevAtoms::p__TraitFactory).Get();
	}
	public:
	/**
	 * 型情報を生成
	 * @param utype クラス・構造体の型情報
	 * @return 型情報トレイト
	 */
	static FDevAtomTrait* new_trait_type(UStruct* utype) {
		if ((!FDevAtoms::p__TraitTypes.Contains(utype))) {
			static TMap<EFDevClassifications, FDevAtomTypes> to_atom_types = {
				{EFDevClassifications::Function, FDevAtomTypes::TypeFunction},
				{EFDevClassifications::Struct, FDevAtomTypes::TypeStruct},
				{EFDevClassifications::Object, FDevAtomTypes::TypeObject},
			};
			EFDevClassifications classification = FDevTypeInspector::type_to_classfication(utype);
			FDevAtoms::p__TraitTypes.Add(utype, FDevAtoms::trait_factory()->create(to_atom_types[classification]));
		}
		return (FDevAtoms::p__TraitTypes[utype]).Get();
	}
	public:
	/**
	 * 型情報を生成
	 * @param prop プロパティー情報
	 * @return 型情報トレイト
	 */
	static FDevAtomTrait* new_trait_prop(FProperty* prop) {
		if ((!FDevAtoms::p__TraitProps.Contains(prop))) {
			static TMap<EFDevClassifications, FDevAtomTypes> to_atom_types = {
				{EFDevClassifications::Scalar, FDevAtomTypes::PropScalar},
				{EFDevClassifications::Array, FDevAtomTypes::PropArray},
				{EFDevClassifications::Map, FDevAtomTypes::PropMap},
				{EFDevClassifications::Struct, FDevAtomTypes::PropStruct},
				{EFDevClassifications::Object, FDevAtomTypes::PropObject},
				{EFDevClassifications::TypeVar, FDevAtomTypes::PropTypeVar},
			};
			EFDevClassifications classification = FDevTypeInspector::prop_to_classfication(prop);
			FDevAtoms::p__TraitProps.Add(prop, FDevAtoms::trait_factory()->create(to_atom_types[classification]));
		}
		return (FDevAtoms::p__TraitProps[prop]).Get();
	}
	public:
	/**
	 * 型情報を生成
	 * @param atom_type 型情報種別
	 * @return 型情報トレイト
	 */
	static FDevAtomTrait* new_trait_spec(FDevAtomTypes atom_type) {
		if ((!FDevAtoms::p__TraitSpecs.Contains(atom_type))) {
			FDevAtoms::p__TraitSpecs.Add(atom_type, FDevAtoms::trait_factory()->create(atom_type));
		}
		return (FDevAtoms::p__TraitSpecs[atom_type]).Get();
	}
};
