from enum import Enum
from typing import Annotated, ClassVar, override

from tranp.app.compatible.cpp.classes import void
from tranp.app.compatible.cpp.cvar import CP, CSP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.Object import NewObject, UObject

from compatible.lang.error import Errors
from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Lang.Convertion import safe_obj
from FDev.Main.Core.Lang.DSN.DSN import DSN
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Lang.Json.JsonEntry import JsonEntry
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomInquiries
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitTypeFunction import AtomTraitTypeFunction
from FDev.Main.Core.Reflection.ClassDSN import ClassDSN
from FDev.Main.Core.Reflection.CRCHash import CRCHash
from FDev.Main.Core.Reflection.Entity.CppClassDTO import CppClassDTO
from FDev.Main.Core.Reflection.Entity.EntityCalls import EntityCalls
from FDev.Main.Core.Reflection.Entity.EntityScalar import EntityScalar
from FDev.Main.Core.Reflection.Entity.ICppClass import ICppClass
from FDev.Main.Core.Reflection.Reflection.Factory.IReflectionFactory import IReflectionFactory, IReflectionModuleFactory
from FDev.Main.Core.Reflection.Reflection.IReflection import IReflection
from FDev.Main.Core.Reflection.Reflection.Operation.IReflectionOperation import IReflectionOperation, ReflectionOperationAdaptor
from FDev.Main.Core.Reflection.Reflection.ReflectionContext import ReflectionContext


class Reflection(IReflection):
	"""リフレクション。あらゆる型のインスタンス参照を中継し、透過的に扱う"""

	class Restrictions(Enum):
		"""操作制限"""
		Assign = 0
		ToCrc = 1

	__Factory: ClassVar[CSP[IReflectionFactory] | None] = None
	__Operation: ClassVar[CSP[IReflectionOperation[IReflection]] | None] = None

	__contexts: list[ReflectionContext]

	def __init__(self) -> None:
		"""インスタンスを生成"""
		super().__init__()
		self.__contexts = []

	@Embed.python
	def __repr__(self) -> str:
		"""Returns: シリアライズ表現"""
		return f'<{self.__class__.__name__}[{self.type_name}]: "{self.dsn}" @ {CP(self)}>'

	@override
	def ToString(self) -> str:
		"""Returns: 文字列表現"""
		return '<Reflection[{type_name}]: \"{dsn}\" @ {addr}>'.format(type_name=self.type_name, dsn=self.dsn, addr=CP(self))

	# region コンテキスト

	@property
	def _self_context(self) -> CP[ReflectionContext]:
		"""Returns: コンテキスト(自身)"""
		return CP(self.__contexts[len(self.__contexts) - 1])

	@property
	def _outer_of_root(self) -> CP[UObject]:
		"""Returns: 管理オブジェクト Note: ルート要素のオブジェクトで代用 Raises: NotAllowed: オブジェクト以外で使用"""
		if self.__contexts[0].value.GetIndex() != ReflectionContext.Types.Root.value:
			raise Errors.NotAllowed(Reflection._outer_of_root, self)

		return safe_obj(self.__contexts[0].value.Get(ReflectionContext.Root).obj)

	# endregion
	# region 初期化

	def init_root(self, atom: Annotated[Atom, Embed.immutable], root_obj: CP[UObject]) -> None:
		"""インスタンスを初期化(ルートオブジェクト)

		Args:
			atom: 型情報 @immutable
			root_obj: ルートオブジェクト
		"""
		context = ReflectionContext.make(atom)
		context.value.Set(ReflectionContext.Root, ReflectionContext.Root(root_obj))
		self.__contexts.append(context)
		self._init_spec()

	def init_attr(self, atom: Annotated[Atom, Embed.immutable], parent: 'CP[Reflection]') -> None:
		"""インスタンスを初期化(クラス/構造体の属性)

		Args:
			atom: 型情報 @immutable
			parent: 親のインスタンス
		"""
		context = ReflectionContext.make(atom)
		context.value.Set(ReflectionContext.Attr, ReflectionContext.Attr())
		self.__contexts = parent.on.__contexts.copy()
		self.__contexts.append(context)
		self._init_spec()

	def init_element(self, atom: Annotated[Atom, Embed.immutable], parent: 'CP[Reflection]', index: int) -> None:
		"""インスタンスを初期化(リスト/連想配列の値)

		Args:
			atom: 型情報 @immutable
			parent: 親のインスタンス
			index: インデックス
		"""
		context = ReflectionContext.make(atom)
		context.value.Set(ReflectionContext.Element, ReflectionContext.Element(index))
		self.__contexts = parent.on.__contexts.copy()
		self.__contexts.append(context)
		self._init_spec()

	def init_key(self, atom: Annotated[Atom, Embed.immutable], parent: 'CP[Reflection]', index: int) -> None:
		"""インスタンスを初期化(連想配列のキー)

		Args:
			atom: 型情報 @immutable
			parent: 親のインスタンス
			index: インデックス
		"""
		context = ReflectionContext.make(atom)
		context.value.Set(ReflectionContext.Key, ReflectionContext.Key(index))
		self.__contexts = parent.on.__contexts.copy()
		self.__contexts.append(context)
		self._init_spec()

	def init_method(self, atom: Annotated[Atom, Embed.immutable], parent: 'CP[Reflection]') -> None:
		"""インスタンスを初期化(メソッド)

		Args:
			atom: 型情報 @immutable
			parent: 親のインスタンス
		"""
		entity = CSP.new(EntityCalls(atom))
		receiver = parent.on.entity_at.down(UObject)
		context = ReflectionContext.make(atom)
		context.value.Set(ReflectionContext.Method, ReflectionContext.Method(receiver, entity))
		self.__contexts.append(context)
		self._init_spec()

	def init_static_method(self, atom: Annotated[Atom, Embed.immutable]) -> None:
		"""インスタンスを初期化(スタティックメソッド)

		Args:
			atom: 型情報 @immutable
		"""
		entity = CSP.new(EntityCalls(atom))
		receiver = atom.trait.down(AtomTraitTypeFunction).on.owner_uclass(atom)
		context = ReflectionContext.make(atom)
		context.value.Set(ReflectionContext.Method, ReflectionContext.Method(receiver, entity))
		self.__contexts.append(context)
		self._init_spec()

	def init_result(self, atom: Annotated[Atom, Embed.immutable], parent: 'CP[Reflection]') -> None:
		"""インスタンスを初期化(関数の戻り値)

		Args:
			atom: 型情報 @immutable
			parent: 親のインスタンス(関数)
		"""
		context = ReflectionContext.make(atom)
		context.value.Set(ReflectionContext.Result, ReflectionContext.Result())
		self.__contexts = [parent.on._self_context.raw]
		self.__contexts.append(context)
		self._init_spec()

	def init_json_attr(self, atom: Annotated[Atom, Embed.immutable], parent: 'CP[Reflection]', json: Json) -> None:
		"""インスタンスを初期化(JSONの属性)

		Args:
			atom: 型情報 @immutable
			parent: 親のインスタンス
			json: JSON
		"""
		context = ReflectionContext.make(atom)
		context.value.Set(ReflectionContext.JsonAttr, ReflectionContext.JsonAttr(json))
		self.__contexts = parent.on.__contexts.copy()
		self.__contexts.append(context)
		self._init_spec()

	def init_json_root(self, atom: Annotated[Atom, Embed.immutable], json: Json) -> None:
		"""インスタンスを初期化(JSONルート)

		Args:
			atom: 型情報 @immutable
			json: JSON
		"""
		context = ReflectionContext.make(atom)
		context.value.Set(ReflectionContext.JsonRoot, ReflectionContext.JsonRoot(json))
		self.__contexts.append(context)
		self._init_spec()

	def init_json_entity(self, atom: Annotated[Atom, Embed.immutable], entity: CSP[JsonEntry]) -> None:
		"""インスタンスを初期化(JSONエントリー)

		Args:
			atom: 型情報 @immutable
			entity: JSONエントリー
		"""
		context = ReflectionContext.make(atom)
		context.value.Set(ReflectionContext.JsonEntity, ReflectionContext.JsonEntity(entity))
		self.__contexts.append(context)
		self._init_spec()

	def init_scalar(self, atom: Annotated[Atom, Embed.immutable], entity: Annotated[EntityScalar, Embed.immutable]) -> None:
		"""インスタンスを初期化(スカラー)

		Args:
			atom: 型情報 @immutable
			entity: スカラー(実体) @immutable
		"""
		context = ReflectionContext.make(atom)
		context.value.Set(ReflectionContext.ScalarEntity, ReflectionContext.ScalarEntity(entity))
		self.__contexts.append(context)
		self._init_spec()

	def init_dto(self, atom: Annotated[Atom, Embed.immutable], entity: CSP[ICppClass]) -> None:
		"""インスタンスを初期化(C++クラス)

		Args:
			atom: 型情報 @immutable
			entity: C++クラス
		"""
		context = ReflectionContext.make(atom)
		context.value.Set(ReflectionContext.DTORoot, ReflectionContext.DTORoot(CppClassDTO.wrap(entity)))
		self.__contexts.append(context)
		self._init_spec()

	@Embed.allow_override
	def _init_spec(self) -> None:
		"""インスタンスを初期化(派生クラス用)

		Note:
			```
			* 初期化系メソッドの最後に呼び出される
			* 派生クラス専用の処理を実装
			```
		"""
		...

	# endregion
	# region 制約

	def __pass_restriction(self, restriction: Restrictions) -> bool:
		"""操作可否を確認

		Args:
			restriction: 操作制限
		Returns:
			True = 操作OK
		Note:
			```
			* 基底クラスの操作可否を判断するものであり、派生クラスに対して強制するものではない
			* 余計な共通処理を簡易的に除外し、不要なoverride実装を回避することが主目的
			```
		"""
		if restriction == Reflection.Restrictions.Assign:
			return not (self.classification == Classifications.Function or self._self_context.on.value.GetIndex() == ReflectionContext.Types.Key.value)
		elif restriction == Reflection.Restrictions.ToCrc:
			return not (self.classification == Classifications.Function)

		return False

	# endregion
	# region 型情報

	@property
	@override
	def atom(self) -> Annotated[Atom, Embed.immutable]:
		"""Returns: 型情報 @immutable"""
		return self._self_context.on.atom

	@property
	@Embed.allow_override
	def _concrete_atom(self) -> Annotated[Atom, Embed.immutable]:
		"""Returns: 型情報 @immutable

		Note:
			```
			* 実体に紐付く具象型の型情報を取得
			* 型の同一比較やメンバーを扱う場合のみ使用
			* 構造体/オブジェクト型以外は通常のatomと同一
			```
		"""
		return self._self_context.on.atom

	@property
	@override
	def type_name(self) -> str:
		"""Returns: 型の名前"""
		return self._concrete_atom.type_name

	@property
	@override
	def classification(self) -> Classifications:
		"""Returns: 型の種別"""
		return self.atom.classification

	@property
	@override
	def scalar(self) -> Scalars:
		"""Returns: 値型の種別"""
		return self.atom.scalar

	@override
	def its(self, inquiry: AtomInquiries) -> bool:
		"""問い合わせに該当する属性を保有するか判定

		Args:
			inquiry: 問い合わせ定数
		Returns:
			True = 保有
		"""
		return self.atom.its(inquiry)

	@override
	def is_a(self, base: Annotated[Atom, Embed.immutable]) -> bool:
		"""指定の型と同じか派生クラスか判定

		Args:
			base: 期待する基底の型 @immutable
		Returns:
			True = 同じか派生クラス
		Raises:
			NotAllowed: 構造体/オブジェクト/タイプ変数型以外で使用
		"""
		return self._concrete_atom.is_a(base)

	@override
	def is_same(self, other: CP[IReflection]) -> bool:
		"""同一の型か判定

		Args:
			other: 比較対象
		Returns:
			True = 同一の型
		"""
		return self._concrete_atom.is_same(other.down(Reflection).on._concrete_atom)

	# endregion
	# region シンボル情報

	@property
	@override
	def is_root(self) -> bool:
		"""Returns: True = ルートオブジェクト"""
		return len(self.__contexts) == 1

	@property
	@override
	def dsn(self) -> str:
		"""Returns: DSN"""
		return self.atom.dsn

	@property
	def addr_hex(self) -> str:
		"""Returns: アドレス(16進数)。デバッグ用途"""
		return '{addr}'.format(addr=self.entity_at)

	# endregion
	# region 属性参照

	@property
	@override
	@Embed.allow_override
	def length(self) -> int:
		"""Returns: 配下要素の数"""
		raise Errors.NotAllowed(Reflection.length, self)

	@override
	@Embed.allow_override
	def has_key(self, name: str) -> bool:
		"""指定のシンボル名が存在するか判定

		Args:
			name: シンボル名
		Returns:
			True = 存在
		"""
		raise Errors.NotAllowed(Reflection.has_key, self)

	@override
	@Embed.allow_override
	def key_at(self, index: int) -> str:
		"""配下要素のシンボル名を取得

		Args:
			index: インデックス
		Returns:
			シンボル名
		"""
		raise Errors.NotAllowed(Reflection.key_at, self)

	@override
	@Embed.allow_override
	def under_of(self, name: str) -> 'CSP[IReflection]':
		"""配下要素のリフレクションを生成

		Args:
			name: シンボル名
		Returns:
			リフレクション
		"""
		raise Errors.NotAllowed(Reflection.under_of, self)

	@override
	@Embed.allow_override
	def under_at(self, index: int) -> 'CSP[IReflection]':
		"""指定位置の配下要素のリフレクションを生成

		Args:
			index: インデックス
		Returns:
			リフレクション
		"""
		raise Errors.NotAllowed(Reflection.under_at, self)

	@override
	@Embed.allow_override
	def unders(self) -> 'list[CSP[IReflection]]':
		"""全ての配下要素のリフレクションを生成

		Args:
			name: シンボル名
		Returns:
			リフレクションリスト
		"""
		raise Errors.NotAllowed(Reflection.unders, self)

	@override
	def fetch(self, path: str) -> CSP[IReflection]:
		"""指定のパスに該当するエントリーを取得

		Args:
			path: JSONパス
		Returns:
			リフレクション
		Raises:
			InvalidArguments: 空のJSONパスを指定
		"""
		if len(path) == 0:
			raise Errors.InvalidArguments(Reflection.fetch, self, path)

		elems = DSN.elements(path)
		curr = self.under_of(elems[0])
		for i in range(len(elems) - 1):
			curr = curr.on.under_of(elems[i + 1])

		return curr

	# endregion
	# region 実体参照

	@property
	@override
	def entity_at(self) -> CP[void]:
		"""Returns: 実体の先頭アドレス"""
		return self.__resolve_entity_at(len(self.__contexts) - 1)

	@property
	def _parent_entity_at(self) -> CP[void]:
		"""Returns: 実体の先頭アドレス(親)"""
		return self.__resolve_entity_at(len(self.__contexts) - 2)

	def __resolve_entity_at(self, index: int) -> CP[void]:
		"""Args: index: 参照インデックス Returns: 解決した実体の先頭アドレス

		Note:
			```
			* コンテキスト以外のリフレクションの状態に依存するのはNG
			* メソッドを分離することが可能な実装とすること
			* メソッドを分離していないのはリストの共有を簡略化すると言う1点のみ
			```
		"""
		context_type = self.__contexts[index].value.GetIndex()

		# ルート要素
		if index == 0:
			if context_type == ReflectionContext.Types.Method.value:
				return self.__contexts[index].value.Get(ReflectionContext.Method).entity.on.entity_at
			elif context_type == ReflectionContext.Types.JsonRoot.value:
				return self.__contexts[index].value.Get(ReflectionContext.JsonRoot).json.entity_at
			elif context_type == ReflectionContext.Types.JsonEntity.value:
				return self.__contexts[index].value.Get(ReflectionContext.JsonEntity).json.entity_at
			elif context_type == ReflectionContext.Types.ScalarEntity.value:
				return self.__contexts[index].value.Get(ReflectionContext.ScalarEntity).entity.entity_at
			elif context_type == ReflectionContext.Types.DTORoot.value:
				return CP(self.__contexts[index].value.Get(ReflectionContext.DTORoot).dto)
			else:
				return safe_obj(self.__contexts[0].value.Get(ReflectionContext.Root).obj)

		# 配列/連想配列
		if context_type == ReflectionContext.Types.Element.value:
			return self.__contexts[index].atom.element_at(self.__resolve_entity_at(index - 1), self.__contexts[index].value.Get(ReflectionContext.Element).index)
		elif context_type == ReflectionContext.Types.Key.value:
			return self.__contexts[index].atom.map_key_at(self.__resolve_entity_at(index - 1), self.__contexts[index].value.Get(ReflectionContext.Key).index)

		# 属性
		if context_type == ReflectionContext.Types.JsonAttr.value:
			return self.__contexts[index].atom.attr_at(CP(self.__contexts[index].value.Get(ReflectionContext.JsonAttr).json), self.__resolve_entity_at(index - 1))
		else:
			return self.__contexts[index].atom.attr_at(Atom.Contexts.Unders, self.__resolve_entity_at(index - 1))

	@override
	def unsafe_gc_internal(self) -> CP[UObject] | None:
		"""Returns: GC保護保証外の内部オブジェクト | None ※1

		Raises:
			NotAllowed: 関数のGC保護禁止 ※2
		Note:
			```
			※1 Noneの場合はGC保護不要
			※2 リフレクションの関数は使い捨て前提のため
			### 保護対象
			* オブジェクト型: UObjectは安全のため全て保護
			```
		"""
		if self.classification == Classifications.Function:
			raise Errors.NotAllowed(Reflection.unsafe_gc_internal, self)

		if self.classification == Classifications.Object:
			# オブジェクト
			return self.entity_at.down(UObject)
		else:
			# 関数の戻り値(スカラー/構造体)
			# プロパティーの実体参照
			# JSON
			# EntityScalar
			return None

	# endregion
	# region 実体操作

	@override
	def assign(self, value: CP[IReflection]) -> None:
		"""代入

		Args:
			value: 値
		Raises:
			NotAllowed: Mapのキー/Functionに対して実行
			IncompatibleConvertion: 型の互換性が無い
		"""
		if not self.__pass_restriction(Reflection.Restrictions.Assign):
			raise Errors.NotAllowed(Reflection.assign, self, value)
		elif not self.operation.assignable(value):
			raise Errors.IncompatibleConvertion(Reflection.assign, self, value)

		if self.classification == Classifications.Scalar:
			self.operation.assign_for_scalr(value)
		else:
			self._assign_unsafe(value.on.entity_at)

	@override
	def assign_object(self, obj: CP[UObject]) -> None:
		"""代入(オブジェクト)

		Args:
			obj: オブジェクト
		Raises:
			NotAllowed: オブジェクト型以外で実行
		Note:
			XXX 型の互換性は呼び出し側の責務とする
		"""
		if self.classification != Classifications.Object:
			raise Errors.NotAllowed(Reflection.assign_object, self)

		self._assign_unsafe(obj)

	def _assign_unsafe(self, value_at: CP[void]) -> None:
		"""代入(アンセーフ)

		Args:
			value_at: 値のアドレス
		Note:
			```
			### 注意点
			* このメソッドで型安全性は担保しないため、呼び出し側で必ず検証すること
			### 前提
			* UEのリフレクションの制限により、代入は基本的に親を経由しなければ成り立たたず、よってルート要素の書き換えは出来ない
			* 例外としてルート要素のスカラー型のみ直接代入を許容する
			### 結果への代入
			* XXX ServantServer内のレスポンス復元時のみ結果への代入を許容
			* @see FDev.Main.Core.Net.Servant.ServantServer.invoke_in_client
			```
		"""
		if not self.__assign_ok:
			raise Errors.NotAllowed(self._assign_unsafe, self)

		context_type = self._self_context.on.value.GetIndex()
		if context_type == ReflectionContext.Types.ScalarEntity.value:
			# スカラー(ルート要素)
			self.atom.apply_entity(CP(self._self_context.on.value.Get(ReflectionContext.ScalarEntity).entity), value_at)
		elif context_type == ReflectionContext.Types.Element.value:
			# 配列/連想配列
			self.atom.apply_to_element(self._parent_entity_at, self._self_context.on.value.Get(ReflectionContext.Element).index, value_at)
		elif context_type == ReflectionContext.Types.JsonAttr.value:
			# 属性/JSON
			self.atom.apply_to_attr(CP(self._self_context.on.value.Get(ReflectionContext.JsonAttr).json), self._parent_entity_at, value_at)
		else:
			# 属性/結果
			self.atom.apply_to_attr(Atom.Contexts.Unders, self._parent_entity_at, value_at)

	@property
	def __assign_ok(self) -> bool:
		"""Returns: True = 代入条件OK Note: 関数の戻り値の保護が主目的"""
		if self.__contexts[0].value.GetIndex() == ReflectionContext.Types.Method.value:
			return not self.__contexts[0].value.Get(ReflectionContext.Method).entity.on.read_only

		return True

	# endregion
	# region シリアライズ

	@override
	@Embed.allow_override
	def to_json(self) -> CSP[JsonEntry]:
		"""JSONシリアライズ

		Returns:
			JSONエントリー
		"""
		dump = Json.new_object()
		json = Json(dump.addr)
		for index in range(self.length):
			under = self.under_at(index)
			json.apply_of(self.key_at(index), under.on.to_json())

		return dump

	@override
	@Embed.allow_override
	def from_json(self, json: Json) -> None:
		"""JSONデシリアライズ

		Args:
			json: JSON
		"""
		for index in range(self.length):
			under = self.under_at(index)
			if json.has_key(self.key_at(index)):
				under.on.from_json(json[self.key_at(index)])

	@override
	@Embed.allow_override
	def to_crc(self) -> int:
		"""Returns: ハッシュ値(CRC32)"""
		if not self.__pass_restriction(Reflection.Restrictions.ToCrc):
			raise Errors.Never(Reflection.to_crc, self)

		writer = CRCHash()
		for index in range(self.length):
			writer.add_int(self.under_at(index).on.to_crc())

		return writer.to_crc()

	@override
	def serialize(self) -> str:
		"""Returns: JSON文字列"""
		dump = self.to_json()
		return Json(dump.addr).serialize()

	# endregion
	# region モジュール

	@property
	@override
	def operation(self) -> ReflectionOperationAdaptor[IReflection]:
		"""Returns: 演算モジュールアダプター(リフレクション)"""
		Reflection.__resolve_modules()
		if not Reflection.__Operation:
			raise Errors.Never(Reflection.operation, self)

		return ReflectionOperationAdaptor[IReflection](CP(self), Reflection.__Operation.addr)

	@classmethod
	def factory(cls) -> CP[IReflectionFactory]:
		"""Returns: リフレクションファクトリー"""
		Reflection.__resolve_modules()
		if not cls.__Factory:
			raise Errors.Never(cls.factory)

		return cls.__Factory.addr

	@classmethod
	def __resolve_modules(cls) -> None:
		"""依存モジュールを解決"""
		if not cls.__Factory:
			uclass = ClassDSN.from_module_path('FDev.Main.Core.Reflection.Reflection.Factory.ReflectionModule.ReflectionModuleFactory').resolve_class()
			modules = NewObject(IReflectionModuleFactory, uclass, uclass)
			cls.__Factory = modules.on.factory()
			cls.__Operation = modules.on.operation()

	# endregion
