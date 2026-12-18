from typing import Annotated, ClassVar

from tranp.app.compatible.cpp.classes import void
from tranp.app.compatible.cpp.cvar import CP, CSP, CW
from tranp.app.compatible.python.embed import Embed
from tranp.app.lang.annotation import duck_typed
from UE5.CoreUObject.UObject.Object import UObject, UStruct
from UE5.CoreUObject.UObject.UnrealType import Property

from compatible.lang.ood import OOD
from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Lang.Convertion import safe_addr, safe_obj
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Lang.Json.JsonParser import JsonEntryTypes
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomInquiries
from FDev.Main.Core.Reflection.Atom.IAtomTrait import IAtomTrait


class Atom:
	"""型の基本情報を管理。あらゆる型情報を透過的に扱う"""

	class Keys:
		"""キー種別

		Attributes:
			ValueAt: 'value'のインデックス
			KeyAt: 'key'のインデックス
			Value: 'value'
			Key: 'key'
			Returns: 'ReturnValue'
		"""
		ValueAt: ClassVar = 0
		KeyAt: ClassVar = 1
		Value: ClassVar = 'value'
		Key: ClassVar = 'key'
		Returns: ClassVar = 'ReturnValue'

	class Contexts:
		"""コンテキストタグ

		Attributes:
			Params: 引数
			Unders: 属性・配下要素
		Note:
			XXX 値自体に意味はなく、単に区別するための定数
		"""
		Empty: ClassVar = Json()
		Params: ClassVar = CP(Empty)
		Unders: ClassVar = CP(Empty)

	@Embed.union
	class Origin:
		"""オリジン"""

		utype: CW[UStruct] | None
		prop: CP[Property] | None
		json_type: JsonEntryTypes
		scalar: Scalars

		@Embed.python
		def __init__(self) -> None:
			"""インスタンスを生成"""
			self.utype = None
			self.prop = None
			self.json_type = JsonEntryTypes.Boolean
			self.scalar = Scalars.NoScalar

	__origin: Origin
	__trait: 'CP[IAtomTrait[Atom]] | None'

	def __init__(self) -> None:
		"""インスタンスを生成"""
		self.__origin = Atom.Origin()
		self.__trait = None

	@Embed.pure
	@Embed.alias(OOD.ToString.__name__)
	def __repr__(self) -> str:
		"""Returns: シリアライズ表現"""
		return '<Atom[{type_name}] \"{dsn}\" @ {addr}>'.format(type_name=self.type_name, dsn=self.dsn, addr=CP(self))

	# region 初期化

	@classmethod
	def make_root(cls, origin: CP[UStruct], trait: 'CP[IAtomTrait[Atom]]') -> 'CSP[Atom]':
		"""インスタンスを生成(型)

		Args:
			origin: 型情報
			trait: 型情報トレイト
		Returns:
			インスタンス
		"""
		instance = CSP.new(cls())
		instance.on.__origin.utype = CW(origin)
		instance.on.__trait = trait
		return instance

	@classmethod
	def make_under_prop(cls, prop: CP[Property], trait: 'CP[IAtomTrait[Atom]]') -> 'CSP[Atom]':
		"""インスタンスを生成(プロパティー)

		Args:
			prop: プロパティー情報
			trait: 型情報トレイト
		Returns:
			インスタンス
		"""
		instance = CSP.new(cls())
		instance.on.__origin.prop = prop
		instance.on.__trait = trait
		return instance

	@classmethod
	def make_json(cls, json_type: JsonEntryTypes, trait: 'CP[IAtomTrait[Atom]]') -> 'CSP[Atom]':
		"""インスタンスを生成(JSON)

		Args:
			json_type: JSONエントリー種別
			trait: 型情報トレイト
		Returns:
			インスタンス
		"""
		instance = CSP.new(cls())
		instance.on.__origin.json_type = json_type
		instance.on.__trait = trait
		return instance

	@classmethod
	def make_scalar(cls, scalar: Scalars, trait: 'CP[IAtomTrait[Atom]]') -> 'CSP[Atom]':
		"""インスタンスを生成(スカラー)

		Args:
			scalar: スカラー型
			trait: 型情報トレイト
		Returns:
			インスタンス
		"""
		instance = CSP.new(cls())
		instance.on.__origin.scalar = scalar
		instance.on.__trait = trait
		return instance

	# endregion
	# region Atom

	@property
	@Embed.pure
	def trait(self) -> 'CP[IAtomTrait[Atom]]':
		"""Returns: 型情報トレイト"""
		return safe_addr(self.__trait)

	@property
	@Embed.pure
	def origin_utype(self) -> CP[UStruct]:
		"""Returns: オリジン(型情報)"""
		return safe_obj(self.__origin.utype)

	@property
	@Embed.pure
	def origin_prop(self) -> CP[Property]:
		"""Returns: オリジン(プロパティー情報)"""
		return safe_addr(self.__origin.prop)

	@property
	@Embed.pure
	def origin_json_type(self) -> JsonEntryTypes:
		"""Returns: オリジン(JSONエントリー種別)"""
		return self.__origin.json_type

	@property
	@Embed.pure
	def origin_scalar(self) -> Scalars:
		"""Returns: オリジン(値型の種別)"""
		return self.__origin.scalar

	# region 一般

	@property
	@Embed.pure
	def classification(self) -> Classifications:
		"""Returns: 型の種別"""
		return self.trait.on.classification(self)

	@property
	@Embed.pure
	def scalar(self) -> Scalars:
		"""Returns: 値の種別"""
		return self.trait.on.scalar(self)

	@property
	@Embed.pure
	def type_name(self) -> str:
		"""Returns: 型の名前"""
		return self.trait.on.type_name(self)

	@property
	@Embed.pure
	def dsn(self) -> str:
		"""Returns: DSN"""
		return self.trait.on.dsn(self)

	@Embed.pure
	def its(self, inquiry: AtomInquiries) -> bool:
		"""問い合わせに該当する属性を保有するか判定

		Args:
			inquiry: 問い合わせ定数
		Returns:
			True = 保有
		"""
		return self.trait.on.its(self, inquiry)

	@Embed.pure
	def is_same(self, other: Annotated['Atom', Embed.immutable]) -> bool:
		"""同一の型か判定

		Args:
			other: 比較対象 @immutable
		Returns:
			True = 同一の型
		Note:
			基本的なシグネチャーの一致を確認し、その後トレイトに型同士の比較を問い合わせ
		"""
		return self.classification == other.classification and self.scalar == other.scalar and self.trait.on.is_same_strict(self, other)

	# endregion
	# region 一般(クラス/構造体)

	@property
	@Embed.pure
	def class_dsn(self) -> str:
		"""Returns: クラスDSN Raises: NotAllowed: 構造体/オブジェクト/タイプ変数型以外で使用"""
		return self.trait.on.class_dsn(self)

	@Embed.pure
	def is_a(self, base: Annotated['Atom', Embed.immutable]) -> bool:
		"""指定の型と同じか派生クラスか判定

		Args:
			base: 期待する基底の型 @immutable
		Returns:
			True = 同じか派生クラス
		Raises:
			NotAllowed: 構造体/オブジェクト/タイプ変数型以外で使用
		"""
		return self.classification == base.classification and self.trait.on.is_a(self, base)

	# endregion
	# region スキーマ

	@Embed.pure
	@duck_typed(OOD.length)
	def length(self, context: CP[Json]) -> int:
		"""配下要素の数を取得

		Args:
			context: コンテキスト @see #Note
		Returns:
			配下要素の数
		Raises:
			NotAllowed: 値型で使用
		Note:
			```
			### context(Json)について
			* Jsonのスキーマ・属性情報を補う目的にのみ利用
			* Json以外でこの情報に依存するのはNG
			@see FDev.Main.Core.Reflection.Atom.Trait.AtomTraitJson.AtomTraitJson
			```
		"""
		return self.trait.on.length(self, context)

	@Embed.pure
	def has_key(self, context: CP[Json], key: str) -> bool:
		"""指定のキーが存在するか判定

		Args:
			context: コンテキスト @see length#Note
			key: キー
		Returns:
			True = 存在
		Raises:
			NotAllowed: 値型で使用
		"""
		return self.trait.on.has_key(self, context, key)

	@Embed.pure
	def key_at(self, context: CP[Json], index: int) -> str:
		"""指定のキーを取得

		Args:
			context: コンテキスト @see length#Note
			index: インデックス
		Returns:
			キー
		Raises:
			NotAllowed: 値型で使用
		"""
		return self.trait.on.key_at(self, context, index)

	@Embed.pure
	def under_at(self, context: CP[Json], index: int) -> Annotated['Atom', Embed.immutable]:
		"""指定の配下要素を取得

		Args:
			context: コンテキスト @see length#Note
			index: インデックス
		Returns:
			配下要素 @immutable
		Raises:
			NotAllowed: 値型で使用
		"""
		return self.trait.on.under_at(self, context, index)

	@Embed.pure
	def under_of(self, context: CP[Json], name: str) -> Annotated['Atom', Embed.immutable]:
		"""指定の配下要素を取得

		Args:
			context: コンテキスト @see length#Note
			name: シンボル名
		Returns:
			配下要素 @immutable
		Raises:
			NotAllowed: 値型で使用
		"""
		return self.trait.on.under_of(self, context, name)

	# endregion
	# region メソッド

	@Embed.pure
	def has_method(self, method_name: str) -> bool:
		"""メソッドが存在するか判定

		Args:
			method_name: メソッド名
		Returns:
			True = 存在
		Raises:
			NotAllowed: オブジェクト以外で使用
		"""
		return self.trait.on.has_method(self, method_name)

	@Embed.pure
	def method_of(self, method_name: str) -> Annotated['Atom', Embed.immutable]:
		"""メソッドを取得

		Args:
			method_name: メソッド名
		Returns:
			関数の型情報 @immutable
		Raises:
			NotAllowed: オブジェクト以外で使用
		"""
		return self.trait.on.method_of(self, method_name)

	# endregion
	# region 属性参照・更新(親=クラス/構造体)

	@Embed.pure
	def attr_at(self, context: CP[Json], object_at: CP[void], traversable: bool = True) -> CP[void]:
		"""属性のアドレスを取得

		Args:
			context: コンテキスト @see length#Note
			object_at: オブジェクトのアドレス
			traversable: 横断フラグ (default = True)
		Returns:
			属性のアドレス
		Note:
			```
			### traversableについて
			* クラスインスタンス(=UObject)にのみ利用 XXX 実質的にAtomTraitProp専用の引数
			* UObjectをリフレクションで扱う場合、参照系と更新系で変数の扱いが異なり、それぞれ使用するアドレスも異なる
			* traversable=True: UObject*をオブジェクトとして扱う
			* traversable=False: UObject*をアドレス変数として扱う
			```
		"""
		return self.trait.on.attr_at(self, context, object_at, traversable)

	@Embed.pure
	def apply_to_attr(self, context: CP[Json], object_at: CP[void], value_at: CP[void]) -> None:
		"""属性の値を更新

		Args:
			context: コンテキスト @see length#Note
			object_at: オブジェクトのアドレス
			value_at: 値のアドレス
		"""
		return self.trait.on.apply_to_attr(self, context, object_at, value_at)

	# endregion
	# region 属性更新(親=スカラー)

	@Embed.pure
	def apply_entity(self, object_at: CP[void], value_at: CP[void]) -> None:
		"""実体の値を更新(スカラー専用)

		Args:
			object_at: オブジェクトのアドレス
			value_at: 値のアドレス
		"""
		return self.trait.on.apply_entity(self, object_at, value_at)

	# endregion
	# region 属性参照・更新(親=配列/連想配列)

	@Embed.pure
	def element_at(self, collection_at: CP[void], index: int, traversable: bool = True) -> CP[void]:
		"""要素のアドレスを取得

		Args:
			collection_at: コレクションのアドレス
			index: インデックス
			traversable: 横断フラグ (default = True) @see attr_at
		Returns:
			要素のアドレス
		"""
		return self.trait.on.element_at(self, collection_at, index, traversable)

	@Embed.pure
	def map_key_at(self, collection_at: CP[void], index: int) -> CP[void]:
		"""キーのアドレスを取得

		Args:
			collection_at: コレクションのアドレス
			index: インデックス
		Returns:
			キーのアドレス
		"""
		return self.trait.on.map_key_at(self, collection_at, index)

	@Embed.pure
	def apply_to_element(self, collection_at: CP[void], index: int, value_at: CP[void]) -> None:
		"""コレクションの要素の値を更新

		Args:
			collection_at: コレクションのアドレス
			index: インデックス
			value_at: 値のアドレス
		Raises:
			NotAllowed: Array/Map以外のプロパティーを指定
		"""
		return self.trait.on.apply_to_element(self, collection_at, index, value_at)

	# endregion
	# region 配列操作(自身=配列/連想配列)

	@Embed.pure
	def count_of_elements(self, collection_at: CP[void]) -> int:
		"""コレクションの要素数を取得

		Args:
			collection_at: コレクションのアドレス
		Returns:
			要素数
		"""
		return self.trait.on.count_of_elements(self, collection_at)

	@Embed.pure
	def add_element(self, collection_at: CP[void], add_explain: str) -> int:
		"""コレクションに要素を追加

		Args:
			collection_at: コレクションのアドレス
			add_explain: 要素追加の補足情報 ※現状は連想配列のキーの補完にのみ利用
		Returns:
			追加したインデックス
		"""
		return self.trait.on.add_element(self, collection_at, add_explain)

	# @deprecated
	# @Embed.pure
	# def remove_element_at(self, collection_at: CP[void], index: int) -> None:
	# 	"""コレクションの要素を削除

	# 	Args:
	# 		collection_at: コレクションのアドレス
	# 		index: 削除インデックス
	# 	Raises:
	# 		NotAllowed: 配列以外で実行
	# 	Note:
	# 		@deprecated ほぼ確実にリフレクションが破壊されるため使用禁止
	# 	"""
	# 	return self.trait.on.remove_element_at(self, collection_at, index)

	@Embed.pure
	def clear_elements(self, collection_at: CP[void]) -> None:
		"""コレクションの要素を全て削除

		Args:
			collection_at: コレクションのアドレス
		"""
		return self.trait.on.clear_elements(self, collection_at)

	# endregion
	# region 関数コール(自身=関数)

	@Embed.pure
	def invoke(self, receiver: CP[UObject], calls_at: CP[void]) -> None:
		"""関数の代替呼び出し

		Args:
			receiver: レシーバー(Function/UObject)
			calls_at: 関数コールの実体のアドレス
		"""
		self.trait.on.invoke(self, receiver, calls_at)

	@Embed.pure
	def result(self) -> Annotated['Atom', Embed.immutable]:
		"""Returns: 配下要素(戻り値) @immutable"""
		return self.trait.on.result(self)

	# endregion
