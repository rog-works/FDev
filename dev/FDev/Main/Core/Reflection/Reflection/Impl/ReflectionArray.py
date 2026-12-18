from typing import override

from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Lang.Json.JsonEntry import JsonEntry
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Reflection.IReflection import IReflection
from FDev.Main.Core.Reflection.Reflection.Reflection import Reflection
from tranp.app.compatible.cpp.cvar import CP, CSP


class ReflectionArray(Reflection):
	"""リフレクション(リスト)"""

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
		"""
		index = int(name)
		return index >= 0 and index < self.length

	@override
	def key_at(self, index: int) -> str:
		"""配下要素のシンボル名を取得

		Args:
			index: インデックス
		Returns:
			シンボル名
		"""
		return str(index)

	@override
	def under_of(self, name: str) -> CSP[IReflection]:
		"""配下要素のリフレクションを生成

		Args:
			name: シンボル名
		Returns:
			リフレクション
		"""
		return Reflection.factory().on.new_element(CP(self), self.atom.under_at(Atom.Contexts.Unders, Atom.Keys.ValueAt), int(name))

	@override
	def under_at(self, index: int) -> CSP[IReflection]:
		"""指定位置の配下要素のリフレクションを生成

		Args:
			index: インデックス
		Returns:
			リフレクション
		"""
		return Reflection.factory().on.new_element(CP(self), self.atom.under_at(Atom.Contexts.Unders, Atom.Keys.ValueAt), index)

	@override
	def unders(self) -> list[CSP[IReflection]]:
		"""全ての配下要素のリフレクションを生成

		Args:
			name: シンボル名
		Returns:
			リフレクション
		"""
		return [self.under_at(i) for i in range(self.length)]

	# endregion
	# region シリアライズ

	@override
	def to_json(self) -> CSP[JsonEntry]:
		"""JSONシリアライズ

		Returns:
			JSONエントリー
		"""
		dump = Json.new_array()
		json = Json(dump.addr)
		for index in range(self.length):
			json.apply_at(index, self.under_at(index).on.to_json())

		return dump

	@override
	def from_json(self, json: Json) -> None:
		"""JSONデシリアライズ

		Args:
			json: JSON
		"""
		self.atom.clear_elements(self.entity_at)
		for json_under in json.entries:
			# XXX Arrayのadd_explainは現状利用目的が無いため空文字を指定
			add_index = self.atom.add_element(self.entity_at, add_explain='')
			self.under_at(add_index).on.from_json(json_under)

	#endregion
