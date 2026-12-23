// @tranp.meta: {"version":"0.9.26","module":{"hash":"784af1372765311ed469d29c6b4289d2","path":"FDev.Main.Core.Reflection.Atom.AtomTrait"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "UObject/ObjectMacros.h"
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Atom/AtomConst.h"
#include "FDev/Main/Core/Reflection/Atom/IAtomTrait.h"
#include "FDev/Main/Core/Core.h"
#include "AtomTrait.generated.h"
// #include "abc.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
/**
 * 型情報トレイト(基底)
 */
class FDevAtomTrait : public FDevIAtomTrait<FDevAtom> {
	using FDevIAtomTrait::FDevIAtomTrait;
	// region 一般
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.roles_from_origin
	 */
	virtual EFDevClassifications classification(const FDevAtom& atom) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.roles_from_origin
	 */
	virtual EFDevScalars scalar(const FDevAtom& atom) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.type_name
	 */
	virtual FString type_name(const FDevAtom& atom) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.dsn
	 */
	virtual FString dsn(const FDevAtom& atom) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.its
	 */
	virtual bool its(const FDevAtom& atom, FDevAtomInquiries inquiry) override {
		return false;
	}
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.is_same
	 */
	virtual bool is_same_strict(const FDevAtom& atom, const FDevAtom& other) = 0;
	// endregion
	// region 一般(クラス/構造体)
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.class_dsn
	 */
	virtual FString class_dsn(const FDevAtom& atom) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::class_dsn"), *(atom).ToString()));
	}
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.is_a
	 */
	virtual bool is_a(const FDevAtom& atom, const FDevAtom& base) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::is_a"), *(atom).ToString()));
	}
	// endregion
	// region スキーマ
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.length
	 */
	virtual int length(const FDevAtom& atom, FFDevJson* context) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::length"), *(atom).ToString()));
	}
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.has_key
	 */
	virtual bool has_key(const FDevAtom& atom, FFDevJson* context, const FString& key) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::has_key"), *(atom).ToString()));
	}
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.key_at
	 */
	virtual FString key_at(const FDevAtom& atom, FFDevJson* context, int index) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::key_at"), *(atom).ToString()));
	}
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.under_at
	 */
	virtual const FDevAtom& under_at(const FDevAtom& atom, FFDevJson* context, int index) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::under_at"), *(atom).ToString()));
	}
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.under_of
	 */
	virtual const FDevAtom& under_of(const FDevAtom& atom, FFDevJson* context, const FString& name) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::under_of"), *(atom).ToString()));
	}
	// endregion
	// region メソッド
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.has_method
	 */
	virtual bool has_method(const FDevAtom& atom, const FString& method_name) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::has_method"), *(atom).ToString()));
	}
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.method_of
	 */
	virtual const FDevAtom& method_of(const FDevAtom& atom, const FString& method_name) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::method_of"), *(atom).ToString()));
	}
	// endregion
	// region 属性参照・更新(親=クラス/構造体)
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.attr_at
	 */
	virtual void* attr_at(const FDevAtom& atom, FFDevJson* context, void* object_at, bool traversable = true) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::attr_at"), *(atom).ToString()));
	}
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.apply_to_attr
	 */
	virtual void apply_to_attr(const FDevAtom& atom, FFDevJson* context, void* object_at, void* value_at) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::apply_to_attr"), *(atom).ToString()));
	}
	// endregion
	// region 属性更新(親=スカラー)
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.apply_entity
	 */
	virtual void apply_entity(const FDevAtom& atom, void* object_at, void* value_at) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::apply_entity"), *(atom).ToString()));
	}
	// endregion
	// region 属性参照・更新(親=配列/連想配列)
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.element_at
	 */
	virtual void* element_at(const FDevAtom& atom, void* collection_at, int index, bool traversable = true) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::element_at"), *(atom).ToString()));
	}
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.map_key_at
	 */
	virtual void* map_key_at(const FDevAtom& atom, void* collection_at, int index) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::map_key_at"), *(atom).ToString()));
	}
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.apply_to_element
	 */
	virtual void apply_to_element(const FDevAtom& atom, void* collection_at, int index, void* value_at) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::apply_to_element"), *(atom).ToString()));
	}
	// endregion
	// region 配列操作(自身=配列/連想配列)
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.count_of_elements
	 */
	virtual int count_of_elements(const FDevAtom& atom, void* collection_at) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::count_of_elements"), *(atom).ToString()));
	}
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.add_element
	 */
	virtual int add_element(const FDevAtom& atom, void* collection_at, const FString& add_explain) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::add_element"), *(atom).ToString()));
	}
	// @deprecated
	// @override
	// @Embed.allow_override
	// def remove_element_at(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int) -> None:
	// 	"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.remove_element_at"""
	// 	raise Errors.NotAllowed(AtomTrait.remove_element_at, atom)
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.clear_elements
	 */
	virtual void clear_elements(const FDevAtom& atom, void* collection_at) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::clear_elements"), *(atom).ToString()));
	}
	// endregion
	// region 関数コール(自身=関数)
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.invoke
	 */
	virtual void invoke(const FDevAtom& atom, UObject* receiver, void* calls_at) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::invoke"), *(atom).ToString()));
	}
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.result
	 */
	virtual const FDevAtom& result(const FDevAtom& atom) override {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(FString::Printf(TEXT("[Errors::NotAllowed]: %s, %s"), TEXT("FDevAtomTrait::invoke"), *(atom).ToString()));
	}
	// endregion
};
/**
 * 型情報トレイトファクトリー(インターフェイス)
 */
class FDevIAtomTraitFactory {
	public:
	/**
	 * 型情報トレイトを生成
	 * @param atom_type 型情報種別
	 * @return 型情報トレイト
	 */
	virtual TSharedPtr<FDevAtomTrait, ESPMode::NotThreadSafe> create(FDevAtomTypes atom_type) = 0;
};
/**
 * 型情報モジュールファクトリー(インターフェイス)
 */
UCLASS(Abstract)
class FDEV_API UFDevIAtomModuleFactory : public UObject {
	GENERATED_BODY()
	public:
	/**
	 * 型情報トレイトファクトリーを生成
	 * @return 型情報トレイトファクトリー
	 */
	virtual TSharedPtr<FDevIAtomTraitFactory, ESPMode::NotThreadSafe> factory() {
		FDebug::DumpStackTraceToLog(TEXT("StackTrace:"), ELogVerbosity::Error);
		throw CoreError(TEXT("[Errors::MustBeImplemented]:"));
	}
};
