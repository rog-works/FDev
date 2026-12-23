// @tranp.meta: {"version":"0.9.25","module":{"hash":"151b7e7ef44ffb5c892897b396fbb88a","path":"FDev.Main.Core.Reflection.TypeInspector"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "Misc/App.h"
#include "UObject/NameTypes.h"
#include "Templates/Casts.h"
#include "UObject/Object.h"
#include "UObject/UnrealType.h"
#include "FDev/Main/Const/FDevConst.h"
#include "FDev/Main/Const/PackageConst.h"
#include "FDev/Main/Const/ProjectConst.h"
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/DSN/DSN.h"
#include "FDev/Main/Core/Core.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/convertion.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
/**
 * 型情報ヘルパー
 */
class FDevTypeInspector {
	public:
	/**
	 * クラスの型情報からメソッド名リストを取得
	 * @param uclass クラスの型情報
	 * @return メソッド名リスト
	 * @note 並び順は不定である点に注意
	 */
	static TArray<FString> method_names(UClass* uclass) {
		return [&]() -> TArray<FString> {
			TArray<FString> l_ret;
			for (auto ufunc : FDevTypeInspector::methods(uclass)) {
				l_ret.Add(ufunc->GetName());
			}
			return l_ret;
		}();
	}
	public:
	/**
	 * クラスの型情報からメソッドリストを取得
	 * @param uclass クラスの型情報
	 * @return メソッドリスト
	 * @note 並び順は不定である点に注意
	 */
	static TArray<UFunction*> methods(UClass* uclass) {
		TArray<UFunction*> methods = {};
		for (auto in_uclass : FDevTypeInspector::viewing_classes(uclass)) {
			methods.Append([&]() -> TArray<UFunction*> {
				TArray<UFunction*> l_ret;
				for (auto ufunc : TFieldRange<UFunction>(in_uclass, EFieldIterationFlags::None)) {
					if (FDevTypeInspector::allow_method(ufunc)) {
						l_ret.Add(ufunc);
					}
				}
				return l_ret;
			}());
		}
		return methods;
	}
	public:
	/**
	 * 型情報からプロパティー情報一覧を生成
	 * @param utype 型情報
	 * @return プロパティー情報一覧
	 */
	static TArray<TTuple<FString, FProperty*>> props(UStruct* utype) {
		if (Cast<UClass>(utype)) {
			UClass* uclass = static_cast<UClass*>(utype);
			TArray<TTuple<FString, FProperty*>> props = {};
			for (auto in_uclass : FDevTypeInspector::viewing_classes(uclass)) {
				for (auto prop : TFieldRange<FProperty>(in_uclass, EFieldIterationFlags::None)) {
					if (FDevTypeInspector::allow_prop_with_uclass(prop)) {
						props.Add({prop->GetAuthoredName(), prop});
					}
				}
			}
			return props;
		} else if (Cast<UFunction>(utype)) {
			return [&]() -> TArray<TTuple<FString, FProperty*>> {
				TArray<TTuple<FString, FProperty*>> l_ret;
				for (auto prop : TFieldRange<FProperty>(utype, EFieldIterationFlags::None)) {
					if (FDevTypeInspector::allow_prop_with_ufunc(prop)) {
						l_ret.Add({prop->GetAuthoredName(), prop});
					}
				}
				return l_ret;
			}();
		} else {
			return [&]() -> TArray<TTuple<FString, FProperty*>> {
				TArray<TTuple<FString, FProperty*>> l_ret;
				for (auto prop : TFieldRange<FProperty>(utype, EFieldIterationFlags::None)) {
					if (FDevTypeInspector::allow_prop_with_utype(prop)) {
						l_ret.Add({prop->GetAuthoredName(), prop});
					}
				}
				return l_ret;
			}();
		}
	}
	public:
	/**
	 * クラスチェーンを辿って参照可能なクラスリストを抽出
	 * @param uclass クラスの型情報
	 * @return クラスリスト
	 * @note
	 * ```
	 * ### クラスの参照境界に関して
	 * * C++: プロジェクトの定数で設定したパッケージのみ対象
	 * * BP: 全て対象
	 * ```
	 */
	static TArray<UClass*> viewing_classes(UClass* uclass) {
		static TArray<UPackage*> boundary_packages = FDevTypeInspector::boundary_packages();
		TArray<UClass*> chain = {};
		UClass* cursor = uclass;
		while (cursor) {
			UPackage* package = cursor->GetPackage();
			bool is_native = cursor->HasAnyClassFlags(EClassFlags::CLASS_Native);
			bool in_boundary = boundary_packages.Contains(package);
			if (is_native && !in_boundary) {
				break;
			}
			chain.Add(cursor);
			cursor = cursor->GetSuperClass();
		}
		return chain;
	}
	public:
	/**
	 *
	 * @return 境界パッケージリスト
	 */
	static TArray<UPackage*> boundary_packages() {
		TArray<FString> boundaries = {
			{FDevDSN::joined(FDevPackageConst::Script, FApp::GetProjectName(), "/")},
			{FDevDSN::joined(FDevPackageConst::Script, FDevFDevConst::FDevRoot, "/")},
		};
		return [&]() -> TArray<UPackage*> {
			TArray<UPackage*> l_ret;
			for (auto& package_path : boundaries) {
				l_ret.Add(FindPackage(nullptr, (*package_path)));
			}
			return l_ret;
		}();
	}
	public:
	/**
	 *
	 * @param ufunc 関数の型情報
	 * @return True = 出力
	 */
	static bool allow_method(UFunction* ufunc) {
		return !ufunc->GetName().StartsWith("__");
	}
	public:
	/**
	 *
	 * @param prop 構造体のプロパティー情報
	 * @return True = 出力
	 */
	static bool allow_prop_with_utype(FProperty* prop) {
		return !prop->GetAuthoredName().StartsWith("__");
	}
	public:
	/**
	 *
	 * @param prop クラスのプロパティー情報
	 * @return True = 出力
	 * @note
	 * ```
	 * * クラスに関してはパッケージでプロパティーの抽出を行うため、プロパティーフラグの考慮は基本的に不要
	 * ### 要注意プロパティーフラグ
	 * * UE側で暗黙的に生成されるプロパティー (CPF_BlueprintVisible無し)
	 * * ローカル変数のプロパティー (CPF_Edit | CPF_BlueprintVisible)
	 * ```
	 */
	static bool allow_prop_with_uclass(FProperty* prop) {
		return !prop->GetAuthoredName().StartsWith("__");
	}
	public:
	/**
	 *
	 * @param prop 関数のプロパティー情報
	 * @return True = 出力
	 */
	static bool allow_prop_with_ufunc(FProperty* prop) {
		EPropertyFlags allow_flags = EPropertyFlags::CPF_Parm | EPropertyFlags::CPF_ReturnParm | EPropertyFlags::CPF_OutParm;
		return prop->HasAnyPropertyFlags(EPropertyFlags::CPF_Parm) && prop->HasAnyPropertyFlags(allow_flags);
	}
	public:
	/**
	 *
	 * @param prop 関数のプロパティー情報
	 * @return True = 引数
	 * @note
	 * ```
	 * ### プロパティーフラグの組み合わせ
	 * * 引数(C++): CPF_Parm | CPF_NoDestructor
	 * * 引数(BP): CPF_BlueprintVisible | CPF_BlueprintReadOnly | CPF_Parm | CPF_OutParm | CPF_ReferenceParm
	 * * ローカル変数: CPF_Edit | CPF_BlueprintVisible
	 * ```
	 */
	static bool is_prop_param(FProperty* prop) {
		return prop->HasAnyPropertyFlags(EPropertyFlags::CPF_Parm) && !prop->HasAnyPropertyFlags(EPropertyFlags::CPF_OutParm | EPropertyFlags::CPF_ReturnParm);
	}
	public:
	/**
	 *
	 * @param prop 関数のプロパティー情報
	 * @return True = 戻り値
	 * @note
	 * ```
	 * ### プロパティーフラグの組み合わせ
	 * * 戻り値(C++): CPF_Parm | CPF_OutParm | CPF_ReturnParm | CPF_NoDestructor
	 * * 戻り値(BP): CPF_Parm | CPF_OutParm
	 * ```
	 */
	static bool is_prop_return(FProperty* prop) {
		return !prop->HasAnyPropertyFlags(EPropertyFlags::CPF_BlueprintVisible) && prop->HasAnyPropertyFlags(EPropertyFlags::CPF_ReturnParm | EPropertyFlags::CPF_OutParm);
	}
	public:
	/**
	 * プロパティー情報から型の種別に変換
	 * @param prop プロパティー情報
	 * @return 型の種別
	 */
	static EFDevClassifications prop_to_classfication(FProperty* prop) {
		uint64 flags = prop->GetClass()->GetCastFlags();
		if ((flags & EClassCastFlags::CASTCLASS_FStructProperty) != 0) {
			return EFDevClassifications::Struct;
		} else if ((flags & EClassCastFlags::CASTCLASS_FObjectProperty) != 0) {
			return EFDevClassifications::Object;
		} else if ((flags & EClassCastFlags::CASTCLASS_FClassProperty) != 0) {
			return EFDevClassifications::TypeVar;
		} else if ((flags & EClassCastFlags::CASTCLASS_FArrayProperty) != 0) {
			return EFDevClassifications::Array;
		} else if ((flags & EClassCastFlags::CASTCLASS_FMapProperty) != 0) {
			return EFDevClassifications::Map;
		} else {
			return EFDevClassifications::Scalar;
		}
	}
	public:
	/**
	 * 型情報から型の種別に変換
	 * @param utype 型情報
	 * @return 型の種別
	 */
	static EFDevClassifications type_to_classfication(UStruct* utype) {
		if (Cast<UFunction>(utype)) {
			return EFDevClassifications::Function;
		} else if (Cast<UClass>(utype)) {
			return EFDevClassifications::Object;
		} else {
			return EFDevClassifications::Struct;
		}
	}
	public:
	/**
	 * プロパティー情報から値型の種別に変換
	 * @param prop プロパティー情報
	 * @return 値型の種別
	 */
	static EFDevScalars prop_to_scalar(FProperty* prop) {
		uint64 flags = prop->GetClass()->GetCastFlags();
		if ((flags & EClassCastFlags::CASTCLASS_FBoolProperty) != 0) {
			return EFDevScalars::Boolean;
		} else if ((flags & EClassCastFlags::CASTCLASS_FIntProperty) != 0) {
			return EFDevScalars::Integer;
		} else if ((flags & EClassCastFlags::CASTCLASS_FUInt32Property) != 0) {
			return EFDevScalars::Integer;
		} else if ((flags & EClassCastFlags::CASTCLASS_FFloatProperty) != 0) {
			return EFDevScalars::Float;
		} else if ((flags & EClassCastFlags::CASTCLASS_FDoubleProperty) != 0) {
			return EFDevScalars::Double;
		} else if ((flags & EClassCastFlags::CASTCLASS_FStrProperty) != 0) {
			return EFDevScalars::String;
		} else if ((flags & EClassCastFlags::CASTCLASS_FInt64Property) != 0) {
			return EFDevScalars::Int64;
		} else if ((flags & EClassCastFlags::CASTCLASS_FUInt64Property) != 0) {
			return EFDevScalars::Int64;
		} else if ((flags & EClassCastFlags::CASTCLASS_FEnumProperty) != 0) {
			return EFDevScalars::Byte;
		} else if ((flags & EClassCastFlags::CASTCLASS_FByteProperty) != 0) {
			return EFDevScalars::Byte;
		} else if ((flags & EClassCastFlags::CASTCLASS_FInt8Property) != 0) {
			return EFDevScalars::Byte;
		} else if ((flags & EClassCastFlags::CASTCLASS_FNameProperty) != 0) {
			return EFDevScalars::Name;
		} else if ((flags & EClassCastFlags::CASTCLASS_FTextProperty) != 0) {
			return EFDevScalars::Text;
		} else {
			return EFDevScalars::NoScalar;
		}
	}
	public:
	/**
	 * 定義上のプロパティー名に変換(構造体のプロパティー専用)
	 * @param name プロパティー名
	 * @return 変換後の名前
	 * @note BP上で定義した構造体のプロパティー名には競合回避用のハッシュ値が付与される @see FProperty.GetName
	 */
	static FString to_definition_name_for_struct_prop(const FString& name) {
		if (name.Len() < 32 + 3) {
			return name;
		}
		TArray<FString> elems = String::split(name, "_");
		if (elems.Num() < 3) {
			return name;
		}
		elems.Pop();
		elems.Pop();
		return String::join(elems, "_");
	}
	public:
	/**
	 * 型の種別の名前に変換
	 * @param classification 型の種別
	 * @return 名前 @immutable
	 */
	static const FString& to_classification_name(EFDevClassifications classification) {
		static TMap<EFDevClassifications, FString> classification_to_names = {
			{EFDevClassifications::Scalar, "Scalar"},
			{EFDevClassifications::Array, "Array"},
			{EFDevClassifications::Map, "Map"},
			{EFDevClassifications::Struct, "Struct"},
			{EFDevClassifications::Object, "Object"},
			{EFDevClassifications::Function, "Function"},
			{EFDevClassifications::TypeVar, "TypeVar"},
		};
		return classification_to_names[classification];
	}
	public:
	/**
	 * 値型の種別の名前に変換
	 * @param scalar 値型の種別
	 * @return 名前 @immutable
	 */
	static const FString& to_scalar_name(EFDevScalars scalar) {
		static TMap<EFDevScalars, FString> scalar_to_names = {
			{EFDevScalars::Boolean, "bool"},
			{EFDevScalars::Byte, "uint8"},
			{EFDevScalars::Integer, "int"},
			{EFDevScalars::Int64, "int64"},
			{EFDevScalars::Float, "float"},
			{EFDevScalars::Double, "double"},
			{EFDevScalars::String, "String"},
			{EFDevScalars::Name, "Name"},
			{EFDevScalars::Text, "Text"},
		};
		return scalar_to_names[scalar];
	}
	public:
	/**
	 * 型のサイズを取得
	 * @param utype 型情報
	 * @return 型のサイズ
	 */
	static int size_of_type(UStruct* utype) {
		return utype->GetStructureSize();
	}
	public:
	/**
	 * コレクション型のサイズを取得
	 * @param classification 型の種別
	 * @return 型のサイズ
	 * @note
	 * ```
	 * TArray: 16
	 * TMap: 80
	 * ```
	 */
	static int size_of_collection(EFDevClassifications classification) {
		if (classification == EFDevClassifications::Array) {
			return sizeof(TArray<int>);
		} else {
			return sizeof(TMap<FString, int>);
		}
	}
	public:
	/**
	 * 値型のサイズを取得
	 * @param scalar 値型の種別
	 * @return 型のサイズ
	 * @note
	 * ```
	 * FString: 16
	 * FName: 12
	 * FText: 16
	 * FVector: 24
	 * FVector2f: 8
	 * FIntVector: 12
	 * FIntVector2: 8
	 * FRotator: 24
	 * FTransform: 96
	 * FQuat: 32
	 * ```
	 */
	static int size_of_scalar(EFDevScalars scalar) {
		static TMap<EFDevScalars, int> scalar_to_sizes = {
			{EFDevScalars::NoScalar, 0},
			{EFDevScalars::Boolean, sizeof(uint8)},
			{EFDevScalars::Byte, sizeof(uint8)},
			{EFDevScalars::Integer, sizeof(int)},
			{EFDevScalars::Int64, sizeof(int64)},
			{EFDevScalars::Float, sizeof(float)},
			{EFDevScalars::Double, sizeof(double)},
			{EFDevScalars::String, sizeof(FString)},
			{EFDevScalars::Name, sizeof(FName)},
			{EFDevScalars::Text, sizeof(FText)},
		};
		return scalar_to_sizes[scalar];
	}
};
