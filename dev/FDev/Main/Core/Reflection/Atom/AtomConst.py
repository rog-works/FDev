from enum import Enum


class AtomTypes(Enum):
	"""型情報種別"""
	TypeStruct = 0
	TypeObject = 1
	TypeFunction = 2
	TypeTypeVar = 3
	PropScalar = 4
	PropStruct = 5
	PropArray = 6
	PropMap = 7
	PropObject = 8
	PropTypeVar = 9
	Json = 10
	Scalar = 11


class AtomInquiries(Enum):
	"""問い合わせ定数

	Note:
		```
		### 実装に関する留意事項
		* PropertyFlagsを使った判定に限定
		* PropertyFlagsと関連の無い、固有の条件を実装することは禁止
		### Param
		* 役割: 引数のプロパティー
		* 対象: Function配下のPropertyのみ
		* 初期値: False
		* 参照: @see FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropBase.AtomTraitPropBase._its
		### Return
		* 役割: 戻り値のプロパティー
		* 対象: Function配下のPropertyのみ
		* 初期値: False
		* 参照: @see FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropBase.AtomTraitPropBase._its
		### Replicable
		* 役割: レプリケーション対象。オブジェクト型はAddReplicatedSubobjectの対象。Replicatedに相当。Json/Scalarは例外として常にFalse
		* 対象: 全て
		* 初期値: False
		* 参照: @see FDev.Main.Core.Net.ReplicationRegistrator.ReplicationRegistrator.each
		```
	"""
	Param = 0
	Return = 1
	Replicable = 2
