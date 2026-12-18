from typing import override

from tranp.app.compatible.cpp.cvar import CP, CSP

from compatible.lang.error import Errors
from FDev.Main.Const.TypeConst import Scalars
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Lang.Json.JsonEntry import JsonEntry
from FDev.Main.Core.Lang.String import String
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionScalar import ReflectionScalar
from FDev.Main.Core.Reflection.Reflection.IReflection import IReflection
from FDev.Main.Core.Reflection.Reflection.Reflection import Reflection


class ReflectionMap(Reflection):
	"""リフレクション(連想配列)"""

	# region 属性参照

	@property
	@override
	def length(self) -> int:
		"""Returns: 配下要素の数"""
		return self.atom.count_of_elements(self.entity_at)

	@override
	def has_key(self, name: str) -> bool:
		"""指定のシンボル名が存在するか判定

		Args:
			name: シンボル名
		Returns:
			True = 存在
		Note:
			```
			String型のキー: シンボル名/インデックス ※留意事項
			それ以外: インデックス
			### 留意事項
			* FIXME String型のキーの場合に数字を指定した場合、期待した結果にならない。しかし、それは数値型のキーにすれば良い。と言う仕切りで一旦不安全性は許容
			```
		"""
		if self.atom.under_at(Atom.Contexts.Unders, Atom.Keys.KeyAt).scalar != Scalars.String:
			index = int(name)
			return index >= 0 and index < self.length

		if String.is_number(name):
			index = int(name)
			return index >= 0 and index < self.length

		for i in range(self.length):
			if self.key_at(i) == name:
				return True

		return False

	@override
	def key_at(self, index: int) -> str:
		"""配下要素のシンボル名を取得

		Args:
			index: インデックス
		Returns:
			シンボル名
		"""
		if self.atom.under_at(Atom.Contexts.Unders, Atom.Keys.KeyAt).scalar == Scalars.String:
			return self.under_key_at(index).down(ReflectionScalar).on.get_string()
		else:
			return str(index)

	@override
	def under_of(self, name: str) -> CSP[IReflection]:
		"""配下要素のリフレクションを生成

		Args:
			name: シンボル名
		Returns:
			リフレクション
		Note:
			@see has_key
		"""
		if self.atom.under_at(Atom.Contexts.Unders, Atom.Keys.KeyAt).scalar != Scalars.String:
			return self.under_at(int(name))

		if String.is_number(name):
			return self.under_at(int(name))

		for i in range(self.length):
			if self.key_at(i) == name:
				return self.under_at(i)

		raise Errors.Never(ReflectionMap.under_of, self, name)

	@override
	def under_at(self, index: int) -> CSP[IReflection]:
		"""指定位置の配下要素のリフレクションを生成

		Args:
			index: インデックス
		Returns:
			リフレクション
		Note:
			```
			* FIXME TMapの仕様上、キーの並びは不定。故に期待する並びと異なる可能性がある
			* FIXME インデックス指定の場合、対応するキーが何であるかは、呼び出し側で考慮する必要がある点に注意
			```
		"""
		return Reflection.factory().on.new_element(CP(self), self.atom.under_at(Atom.Contexts.Unders, Atom.Keys.ValueAt), index)

	@override
	def unders(self) -> list[CSP[IReflection]]:
		"""全ての配下要素のリフレクションを生成

		Args:
			name: シンボル名
		Returns:
			リフレクションリスト
		"""
		return [self.under_at(i) for i in range(self.length)]

	# endregion
	# region 属性参照/キー・エントリー

	def under_key_at(self, index: int) -> CSP[IReflection]:
		"""キーのリフレクションを生成

		Args:
			index: インデックス
		Returns:
			リフレクション
		"""
		return Reflection.factory().on.new_key(CP(self), self.atom.under_at(Atom.Contexts.Unders, Atom.Keys.KeyAt), index)

	def under_keys(self) -> list[CSP[IReflection]]:
		"""全てのキーのリフレクションを生成

		Returns:
			リフレクション
		"""
		return [self.under_key_at(i) for i in range(self.length)]

	def under_entries(self) -> dict[CSP[IReflection], CSP[IReflection]]:
		"""全てのエントリーのリフレクションを生成

		Returns:
			リフレクション
		"""
		return {self.under_key_at(i): self.under_at(i) for i in range(self.length)}

	# endregion
	# region シリアライズ

	@override
	def to_json(self) -> CSP[JsonEntry]:
		"""JSONシリアライズ

		Returns:
			JSONエントリー
		Note:
			XXX String型のキーを必須要件とする。それ以外の型も対応出来なくはないが、出力形式が一般的なJSONの書式から外れ、必要以上に複雑になるため
		"""
		if self.atom.under_at(Atom.Contexts.Unders, Atom.Keys.KeyAt).scalar != Scalars.String:
			raise Errors.NotAllowed(ReflectionMap.to_json, self)

		dump = Json.new_object()
		json = Json(dump.addr)
		for i in range(self.length):
			key = self.under_key_at(i).down(ReflectionScalar)
			value = self.under_at(i)
			json.apply_of(key.on.get_string(), value.on.to_json())

		return dump

	@override
	def from_json(self, json: Json) -> None:
		"""JSONデシリアライズ

		Args:
			json: JSON
		Note:
			XXX @see _to_json_impl
		"""
		if self.atom.under_at(Atom.Contexts.Unders, Atom.Keys.KeyAt).scalar != Scalars.String:
			raise Errors.NotAllowed(ReflectionMap.from_json, self)

		self.atom.clear_elements(self.entity_at)
		for index in range(json.length):
			# XXX Mapのtype_explainはキー名の補完に利用
			add_index = self.atom.add_element(self.entity_at, add_explain=json.key_at(index))
			value = self.under_at(add_index)
			value.on.from_json(json.at(index))

	#endregion
