from enum import Enum
from typing import Annotated, TypeAlias

from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Lang.Json.JsonEntry import JsonEntry
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Entity.CppClassDTO import CppClassDTO
from FDev.Main.Core.Reflection.Entity.EntityCalls import EntityCalls
from FDev.Main.Core.Reflection.Entity.EntityScalar import EntityScalar
from tranp.app.compatible.cpp.cvar import CP, CSP, CW
from tranp.app.compatible.python.embed import Embed
from UE5.Core.Misc.TVariant import TVariant
from UE5.CoreUObject.UObject.Object import UObject


class ReflectionContext:
	"""リフレクションのコンテキストを管理"""

	class Attr:
		"""コンテキスト(クラス/構造体の属性)

		Note:
			所属階層: $Root > ... > Attr
		"""
		...

	class Element:
		"""コンテキスト(配列/連想配列の値)

		Note:
			所属階層: $Root > ... > Attr > Element
		"""

		index: int

		def __init__(self, index: int) -> None:
			"""インスタンスを生成 Args: index: 要素インデックス"""
			self.index = index

	class Key:
		"""コンテキスト(連想配列の要素キー)

		Note:
			所属階層: $Root > ... > Attr > Key
		"""

		index: int

		def __init__(self, index: int) -> None:
			"""インスタンスを生成 Args: index: 要素インデックス"""
			self.index = index

	class Root:
		"""コンテキスト(ルート要素/オブジェクト)

		Note:
			* 所属階層: $Root
		"""

		obj: CW[UObject]

		def __init__(self, obj: CP[UObject]) -> None:
			"""インスタンスを生成 Args: obj: オブジェクト"""
			self.obj = CW(obj)

	class Method:
		"""コンテキスト(メソッド/スタティックメソッド)

		Note:
			* 所属階層: $Method
		"""

		receiver: CW[UObject]
		entity: CSP[EntityCalls]

		def __init__(self, receiver: CP[UObject], entity: CSP[EntityCalls]) -> None:
			"""インスタンスを生成 Args: entity: 関数コールの実体"""
			self.receiver = CW(receiver)
			self.entity = entity

	class Result:
		"""コンテキスト(関数の戻り値)

		Note:
			```
			* 所属階層: $Method > Result
			※メソッドを仮想的なルート要素として扱うことで関数コールの実体を保護
			```
		"""
		...

	class JsonAttr:
		"""コンテキスト(属性/JSON)

		Note:
			* 所属階層: $(Root | JsonRoot | JsonEntity) > JsonAttr
		"""

		json: Json

		def __init__(self, json: Json) -> None:
			"""インスタンスを生成 Args: json: JSON"""
			self.json = json

	class JsonRoot:
		"""コンテキスト(ルート要素/JSON)

		Note:
			* 所属階層: $JsonRoot
		"""

		json: Json

		def __init__(self, json: Json) -> None:
			"""インスタンスを生成 Args: json: JSON"""
			self.json = json

	class JsonEntity:
		"""コンテキスト(ルート要素/JSONエントリー)

		Note:
			* 所属階層: $JsonEntity
		"""

		json: Json
		entity: CSP[JsonEntry]

		def __init__(self, entity: CSP[JsonEntry]) -> None:
			"""インスタンスを生成 Args: entity: JSONエントリー"""
			self.json = Json(entity.addr)
			self.entity = entity

	class ScalarEntity:
		"""コンテキスト(ルート要素/スカラー)

		Note:
			* 所属階層: $ScalarEntity
		"""

		entity: EntityScalar

		def __init__(self, entity: Annotated[EntityScalar, Embed.immutable]) -> None:
			"""インスタンスを生成 Args: entity: スカラー(実体) @immutable"""
			self.entity = entity

	class DTORoot:
		"""コンテキスト(ルート要素/C++クラスDTO)

		Note:
			* 所属階層: $DTORoot
		"""

		dto: CppClassDTO

		def __init__(self, dto: Annotated[CppClassDTO, Embed.immutable]) -> None:
			"""インスタンスを生成 Args: dto: C++クラスDTO @immutable"""
			self.dto = dto

	class Types(Enum):
		"""コンテキスト種別"""
		Attr = 0
		Element = 1
		Key = 2
		Root = 3
		Method = 4
		Result = 5
		JsonAttr = 6
		JsonRoot = 7
		JsonEntity = 8
		ScalarEntity = 9
		DTORoot = 10

	Value: TypeAlias = TVariant[Attr, Element, Key, Root, Method, Result, JsonAttr, JsonRoot, JsonEntity, ScalarEntity, DTORoot]

	atom: Annotated[Atom, Embed.immutable]
	value: Value

	def __init__(self, atom: Annotated[Atom, Embed.immutable]) -> None:
		"""インスタンスを生成
		
		Args:
			atom: 型情報 @immutable
		"""
		self.atom = atom
		self.value = ReflectionContext.Value()

	@classmethod
	@Embed.python
	def make(cls, atom: Annotated[Atom, Embed.immutable]) -> 'ReflectionContext':
		"""インスタンスを生成

		Args:
			atom: 型情報 @immutable
		Returns:
			インスタンス
		"""
		instance = cls(atom)
		instance.value = cls.Value(cls.Attr, cls.Element, cls.Key, cls.Root, cls.Method, cls.Result, cls.JsonAttr, cls.JsonRoot, cls.JsonEntity, cls.ScalarEntity, cls.DTORoot)
		return instance

	@classmethod
	@Embed.alias(make.__name__)
	def make_cpp(cls, atom: Annotated[Atom, Embed.immutable]) -> 'ReflectionContext':
		"""インスタンスを生成

		Args:
			atom: 型情報 @immutable
		Returns:
			インスタンス
		"""
		instance = cls(atom)
		return instance

	@Embed.python
	def __repr__(self) -> str:
		"""Returns: シリアライズ表現"""
		return f'<{self.__class__.__name__}[{ReflectionContext.Types(self.value.GetIndex())}, {self.atom.type_name}]: @ {CP(self)}>'
