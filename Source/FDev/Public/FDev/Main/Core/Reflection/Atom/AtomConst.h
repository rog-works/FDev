// @tranp.meta: {"version":"0.9.25","module":{"hash":"46679f14b98212301c7ff851a408f534","path":"FDev.Main.Core.Reflection.Atom.AtomConst"},"transpiler":{"version":"0.9.12","module":"tranp.app.implements.cpp.transpiler.py2cpp.Py2Cpp"}}
#pragma once
// #include "enum.h"
/**
 * 型情報種別
 */
enum class FDevAtomTypes {
	TypeStruct = 0,
	TypeObject = 1,
	TypeFunction = 2,
	TypeTypeVar = 3,
	PropScalar = 4,
	PropStruct = 5,
	PropArray = 6,
	PropMap = 7,
	PropObject = 8,
	PropTypeVar = 9,
	Json = 10,
	Scalar = 11,
};
/**
 * 問い合わせ定数
 * @note
 * ```
 * ### 実装に関する留意事項
 * * PropertyFlagsを使った判定に限定
 * * PropertyFlagsと関連の無い、固有の条件を実装することは禁止
 * ### Param
 * * 役割: 引数のプロパティー
 * * 対象: Function配下のPropertyのみ
 * * 初期値: False
 * * 参照: @see FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropBase.AtomTraitPropBase._its
 * ### Return
 * * 役割: 戻り値のプロパティー
 * * 対象: Function配下のPropertyのみ
 * * 初期値: False
 * * 参照: @see FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropBase.AtomTraitPropBase._its
 * ### Replicable
 * * 役割: レプリケーション対象。オブジェクト型はAddReplicatedSubobjectの対象。Replicatedに相当。Json/Scalarは例外として常にFalse
 * * 対象: 全て
 * * 初期値: False
 * * 参照: @see FDev.Main.Core.Net.ReplicationRegistrator.ReplicationRegistrator.each
 * ```
 */
enum class FDevAtomInquiries {
	Param = 0,
	Return = 1,
	Replicable = 2,
};
