// @tranp.meta: {"version":"0.9.26","module":{"hash":"62b9077aca68f84d2d244a37d04ea1b7","path":"FDev.Main.Core.Reflection.Reflection.ReflectionContext"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
#include "FDev/Main/Core/Lang/Json/Json.h"
#include "FDev/Main/Core/Lang/Json/JsonEntry.h"
#include "FDev/Main/Core/Reflection/Atom/Atom.h"
#include "FDev/Main/Core/Reflection/Entity/CppClassDTO.h"
#include "FDev/Main/Core/Reflection/Entity/EntityCalls.h"
#include "FDev/Main/Core/Reflection/Entity/EntityScalar.h"
#include "Misc/TVariant.h"
#include "UObject/Object.h"
// #include "enum.h"
// #include "typing.h"
// #include "tranp/app/compatible/cpp/cvar.h"
// #include "tranp/app/compatible/python/embed.h"
/**
 * リフレクションのコンテキストを管理
 */
class FDevReflectionContext {
	public:
	/**
	 * コンテキスト(クラス/構造体の属性)
	 * @note 所属階層: $Root > ... > Attr
	 */
	class Attr {

	};
	public:
	/**
	 * コンテキスト(配列/連想配列の値)
	 * @note 所属階層: $Root > ... > Attr > Element
	 */
	class Element {
		public: int index;
		public:
		/**
		 * インスタンスを生成
		 * @param index 要素インデックス
		 */
		Element(int index) : index(index) {}
	};
	public:
	/**
	 * コンテキスト(連想配列の要素キー)
	 * @note 所属階層: $Root > ... > Attr > Key
	 */
	class Key {
		public: int index;
		public:
		/**
		 * インスタンスを生成
		 * @param index 要素インデックス
		 */
		Key(int index) : index(index) {}
	};
	public:
	/**
	 * コンテキスト(ルート要素/オブジェクト)
	 * @note * 所属階層: $Root
	 */
	class Root {
		public: UObject* obj;
		public:
		/**
		 * インスタンスを生成
		 * @param obj オブジェクト
		 */
		Root(UObject* obj) : obj(obj) {}
	};
	public:
	/**
	 * コンテキスト(メソッド/スタティックメソッド)
	 * @note * 所属階層: $Method
	 */
	class Method {
		public: UObject* receiver;
		public: TSharedPtr<FDevEntityCalls, ESPMode::NotThreadSafe> entity;
		public:
		/**
		 * インスタンスを生成
		 * @param entity 関数コールの実体
		 */
		Method(UObject* receiver, TSharedPtr<FDevEntityCalls, ESPMode::NotThreadSafe> entity) : receiver(receiver), entity(entity) {}
	};
	public:
	/**
	 * コンテキスト(関数の戻り値)
	 * @note
	 * ```
	 * * 所属階層: $Method > Result
	 * ※メソッドを仮想的なルート要素として扱うことで関数コールの実体を保護
	 * ```
	 */
	class Result {

	};
	public:
	/**
	 * コンテキスト(属性/JSON)
	 * @note * 所属階層: $(Root | JsonRoot | JsonEntity) > JsonAttr
	 */
	class JsonAttr {
		public: FFDevJson json;
		public:
		/**
		 * インスタンスを生成
		 * @param json JSON
		 */
		JsonAttr(FFDevJson json) : json(json) {}
	};
	public:
	/**
	 * コンテキスト(ルート要素/JSON)
	 * @note * 所属階層: $JsonRoot
	 */
	class JsonRoot {
		public: FFDevJson json;
		public:
		/**
		 * インスタンスを生成
		 * @param json JSON
		 */
		JsonRoot(FFDevJson json) : json(json) {}
	};
	public:
	/**
	 * コンテキスト(ルート要素/JSONエントリー)
	 * @note * 所属階層: $JsonEntity
	 */
	class JsonEntity {
		public: FFDevJson json;
		public: TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> entity;
		public:
		/**
		 * インスタンスを生成
		 * @param entity JSONエントリー
		 */
		JsonEntity(TSharedPtr<FDevJsonEntry, ESPMode::NotThreadSafe> entity) : json{(entity).Get()}, entity(entity) {}
	};
	public:
	/**
	 * コンテキスト(ルート要素/スカラー)
	 * @note * 所属階層: $ScalarEntity
	 */
	class ScalarEntity {
		public: FDevEntityScalar entity;
		public:
		/**
		 * インスタンスを生成
		 * @param entity スカラー(実体) @immutable
		 */
		ScalarEntity(const FDevEntityScalar& entity) : entity(entity) {}
	};
	public:
	/**
	 * コンテキスト(ルート要素/C++クラスDTO)
	 * @note * 所属階層: $DTORoot
	 */
	class DTORoot {
		public: FFDevCppClassDTO dto;
		public:
		/**
		 * インスタンスを生成
		 * @param dto C++クラスDTO @immutable
		 */
		DTORoot(const FFDevCppClassDTO& dto) : dto(dto) {}
	};
	/**
	 * コンテキスト種別
	 */
	public: enum class Types {
		Attr = 0,
		Element = 1,
		Key = 2,
		Root = 3,
		Method = 4,
		Result = 5,
		JsonAttr = 6,
		JsonRoot = 7,
		JsonEntity = 8,
		ScalarEntity = 9,
		DTORoot = 10,
	};
	public: using Value = TVariant<Attr, Element, Key, Root, Method, Result, JsonAttr, JsonRoot, JsonEntity, ScalarEntity, DTORoot>;
	public: const FDevAtom& atom;
	public: Value value;
	public:
	/**
	 * インスタンスを生成
	 * @param atom 型情報 @immutable
	 */
	FDevReflectionContext(const FDevAtom& atom) : atom(atom), value() {}
	// class_method make
	public:
	/**
	 * インスタンスを生成
	 * @param atom 型情報 @immutable
	 * @return インスタンス
	 */
	static FDevReflectionContext make(const FDevAtom& atom) {
		FDevReflectionContext instance{atom};
		return instance;
	}
	// method __repr__
};
