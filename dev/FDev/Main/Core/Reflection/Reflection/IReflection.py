from abc import ABCMeta, abstractmethod
from typing import Annotated, Protocol

from tranp.app.compatible.cpp.classes import void
from tranp.app.compatible.cpp.cvar import CP, CSP
from tranp.app.compatible.python.embed import Embed
from tranp.app.lang.annotation import duck_typed
from UE5.CoreUObject.UObject.Object import UObject

from compatible.lang.ood import OOD
from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Lang.Json.JsonEntry import JsonEntry
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomInquiries
from FDev.Main.Core.Reflection.Reflection.Operation.IReflectionOperation import ReflectionOperationAdaptor


class IReflection(metaclass=ABCMeta):
	"""リフレクション(インターフェイス)"""

	@Embed.allow_override
	def __py_destroy__(self) -> None:
		"""インスタンスを破棄"""
		...

	@abstractmethod
	@duck_typed(OOD.ToString)
	def ToString(self) -> str:
		"""Returns: 文字列表現"""
		...

	# region 型情報

	@property
	@abstractmethod
	def atom(self) -> Annotated[Atom, Embed.immutable]:
		"""Returns: 型情報 @immutable"""
		...

	@property
	@abstractmethod
	def type_name(self) -> str:
		"""Returns: 型の名前"""
		...

	@property
	@abstractmethod
	def classification(self) -> Classifications:
		"""Returns: 型の種別"""
		...

	@property
	@abstractmethod
	def scalar(self) -> Scalars:
		"""Returns: 値型の種別"""
		...

	@abstractmethod
	def its(self, inquiry: AtomInquiries) -> bool:
		"""問い合わせに該当する属性を保有するか判定

		Args:
			inquiry: 問い合わせ定数
		Returns:
			True = 保有
		"""
		...

	@abstractmethod
	def is_a(self, base: Annotated[Atom, Embed.immutable]) -> bool:
		"""指定の型と同じか派生クラスか判定

		Args:
			base: 期待する基底の型 @immutable
		Returns:
			True = 同じか派生クラス
		Raises:
			NotAllowed: 構造体/オブジェクト/タイプ変数型以外で使用
		"""
		...

	@abstractmethod
	def is_same(self, other: 'CP[IReflection]') -> bool:
		"""同一の型か判定

		Args:
			other: 比較対象
		Returns:
			True = 同一の型
		"""
		...

	# endregion
	# region シンボル情報

	@property
	@abstractmethod
	def is_root(self) -> bool:
		"""Returns: True = ルートオブジェクト"""
		...

	@property
	@abstractmethod
	def dsn(self) -> str:
		"""Returns: DSN"""
		...

	# endregion
	# region 属性参照

	@property
	@abstractmethod
	@duck_typed(OOD.length)
	def length(self) -> int:
		"""Returns: 配下要素の数"""
		...

	@abstractmethod
	def has_key(self, name: str) -> bool:
		"""指定のシンボル名が存在するか判定

		Args:
			name: シンボル名
		Returns:
			True = 存在
		"""
		...

	@abstractmethod
	def key_at(self, index: int) -> str:
		"""配下要素のシンボル名を取得

		Args:
			index: インデックス
		Returns:
			シンボル名
		"""
		...

	@abstractmethod
	def under_of(self, name: str) -> 'CSP[IReflection]':
		"""配下要素のリフレクションを生成

		Args:
			name: シンボル名
		Returns:
			リフレクション
		"""
		...

	@abstractmethod
	def under_at(self, index: int) -> 'CSP[IReflection]':
		"""指定位置の配下要素のリフレクションを生成

		Args:
			index: インデックス
		Returns:
			リフレクション
		"""
		...

	@abstractmethod
	def unders(self) -> 'list[CSP[IReflection]]':
		"""全ての配下要素のリフレクションを生成

		Args:
			name: シンボル名
		Returns:
			リフレクションリスト
		"""
		return []

	@abstractmethod
	def fetch(self, path: str) -> 'CSP[IReflection]':
		"""指定のパスに該当するエントリーを取得

		Args:
			path: JSONパス
		Returns:
			リフレクション
		Raises:
			InvalidArguments: 空のJSONパスを指定
		"""
		...

	# endregion
	# region 実体参照

	@property
	@abstractmethod
	def entity_at(self) -> CP[void]:
		"""Returns: 実体の先頭アドレス"""
		...

	# endregion
	# region 実体操作

	@abstractmethod
	def assign(self, value: 'CP[IReflection]') -> None:
		"""代入

		Args:
			value: 値
		Raises:
			NotAllowed: Mapのキー/Functionに対して実行
			IncompatibleConvertion: 型の互換性が無い
		"""
		...

	@abstractmethod
	def assign_object(self, obj: CP[UObject]) -> None:
		"""代入(オブジェクト)

		Args:
			obj: オブジェクト
		Raises:
			NotAllowed: オブジェクト型以外で実行
		"""
		...

	@abstractmethod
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
		...

	# endregion
	# region シリアライズ

	@abstractmethod
	def to_json(self) -> CSP[JsonEntry]:
		"""JSONシリアライズ

		Returns:
			JSONエントリー
		"""
		...

	@abstractmethod
	def from_json(self, json: Json) -> None:
		"""JSONデシリアライズ

		Args:
			json: JSON
		"""
		...

	@abstractmethod
	def to_crc(self) -> int:
		"""Returns: ハッシュ値(CRC32)"""
		...

	@abstractmethod
	@duck_typed(OOD.serialize)
	def serialize(self) -> str:
		"""Returns: JSON文字列"""
		...

	# endregion
	# region 演算

	@property
	@abstractmethod
	def operation(self) -> 'ReflectionOperationAdaptor[IReflection]':
		"""Returns: 演算モジュールアダプター(リフレクション)"""
		...

	# endregion


@Embed.python
class SerializationProtocol(Protocol):
	"""シリアライズプロトコル"""

	def to_json(self, json: Json) -> None:
		"""インスタンスをシリアライズ

		Args:
			json: JSON
		"""
		...

	def from_json(self, json: Json) -> None:
		"""インスタンスをデシリアライズ

		Args:
			json: JSON
		"""
		...
