// @tranp.meta: {"version":"0.9.25","module":{"hash":"cb8da12a05d227e306d0944c08403c92","path":"FDev.Main.Core.Reflection.Atom.IAtomTrait"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "UObject/Object.h"
#include "FDev/Main/Const/TypeConst.h"
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Reflection/Atom/AtomConst.h"
#include "FDev/Main/Core/Core.h"
// #include "abc.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/classes.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
// #include "compatible/lang/error.h"
/**
 * 型情報トレイト(インターフェイス)
 */
template<typename T_Atom>
class FDevIAtomTrait {
	public:
	/**
	 * インスタンスを破棄
	 */
	virtual ~FDevIAtomTrait() = default;
	public:
	/**
	 *
	 * @return 型情報種別
	 * @note なるべく使用しないことを推奨
	 */
	virtual FDevAtomTypes atom_type() = 0;
	// region 一般
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.classification
	 */
	virtual EFDevClassifications classification(const T_Atom& atom) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.scalar
	 */
	virtual EFDevScalars scalar(const T_Atom& atom) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.type_name
	 */
	virtual FString type_name(const T_Atom& atom) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.dsn
	 */
	virtual FString dsn(const T_Atom& atom) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.its
	 */
	virtual bool its(const T_Atom& atom, FDevAtomInquiries inquiry) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.is_same
	 */
	virtual bool is_same_strict(const T_Atom& atom, const T_Atom& other) = 0;
	// endregion
	// region 一般(クラス/構造体)
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.class_dsn
	 */
	virtual FString class_dsn(const T_Atom& atom) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.is_a
	 */
	virtual bool is_a(const T_Atom& atom, const T_Atom& base) = 0;
	// endregion
	// region スキーマ
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.length
	 */
	virtual int length(const T_Atom& atom, FFDevJson* context) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.has_key
	 */
	virtual bool has_key(const T_Atom& atom, FFDevJson* context, const FString& key) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.key_at
	 */
	virtual FString key_at(const T_Atom& atom, FFDevJson* context, int index) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.under_at
	 */
	virtual const T_Atom& under_at(const T_Atom& atom, FFDevJson* context, int index) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.under_of
	 */
	virtual const T_Atom& under_of(const T_Atom& atom, FFDevJson* context, const FString& name) = 0;
	// endregion
	// region メソッド
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.has_method
	 */
	virtual bool has_method(const T_Atom& atom, const FString& method_name) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.method_of
	 */
	virtual const T_Atom& method_of(const T_Atom& atom, const FString& method_name) = 0;
	// endregion
	// region 属性参照・更新(親=クラス/構造体)
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.attr_at
	 */
	virtual void* attr_at(const T_Atom& atom, FFDevJson* context, void* object_at, bool traversable = true) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.apply_to_attr
	 */
	virtual void apply_to_attr(const T_Atom& atom, FFDevJson* context, void* object_at, void* value_at) = 0;
	// endregion
	// region 属性更新(親=スカラー)
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.apply_entity
	 */
	virtual void apply_entity(const T_Atom& atom, void* object_at, void* value_at) = 0;
	// endregion
	// region 属性参照・更新(親=配列/連想配列)
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.element_at
	 */
	virtual void* element_at(const T_Atom& atom, void* collection_at, int index, bool traversable = true) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.map_key_at
	 */
	virtual void* map_key_at(const T_Atom& atom, void* collection_at, int index) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.apply_to_element
	 */
	virtual void apply_to_element(const T_Atom& atom, void* collection_at, int index, void* value_at) = 0;
	// endregion
	// region 配列操作(自身=配列/連想配列)
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.count_of_elements
	 */
	virtual int count_of_elements(const T_Atom& atom, void* collection_at) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.add_element
	 */
	virtual int add_element(const T_Atom& atom, void* collection_at, const FString& add_explain) = 0;
	// @deprecated
	// @abstractmethod
	// def remove_element_at(self, atom: Annotated[T_Atom, Embed.immutable], collection_at: CP[void], index: int) -> None:
	// 	"""Note: @see FDev.Main.Core.Reflection.Atom.Atom.Atom.remove_element_at"""
	// 	raise Errors.MustBeImplemented
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.clear_elements
	 */
	virtual void clear_elements(const T_Atom& atom, void* collection_at) = 0;
	// endregion
	// region 関数コール(自身=関数)
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.invoke
	 */
	virtual void invoke(const T_Atom& atom, UObject* receiver, void* calls_at) = 0;
	public:
	/**
	 *
	 * @note @see FDev.Main.Core.Reflection.Atom.Atom.Atom.result
	 */
	virtual const T_Atom& result(const T_Atom& atom) = 0;
	// endregion
};
