from typing import override

from tranp.app.compatible.cpp.cvar import CP, CSP
from UE5.CoreUObject.UObject.Object import UClass

from compatible.lang.error import Errors
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Lang.Json.JsonEntry import JsonEntry
from FDev.Main.Core.Reflection.ClassDSN import ClassDSN
from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionFunction import ReflectionFunction
from FDev.Main.Core.Reflection.Reflection.Reflection import Reflection


class ReflectionTypeVar(Reflection):
	"""リフレクション(タイプ変数)"""

	# region 実体参照

	@property
	def uclass(self) -> CP[UClass]:
		"""Returns: クラスの型情報"""
		return self.entity_at.down(UClass)

	# endregion
	# region シリアライズ

	@override
	def to_json(self) -> CSP[JsonEntry]:
		"""JSONシリアライズ

		Returns:
			JSONエントリー
		"""
		return Json.new_string(ClassDSN.from_type(self.uclass).dsn)

	@override
	def from_json(self, json: Json) -> None:
		"""JSONデシリアライズ

		Args:
			json: JSON
		"""
		uclass = ClassDSN.from_dsn(json.as_string).resolve_class()
		self._assign_unsafe(uclass)

	# endregion
	# region 関数コール

	def invocation(self, name: str) -> CSP[ReflectionFunction]:
		"""メソッドのリフレクションを生成

		Args:
			name: メソッド名
		Returns:
			リフレクション(関数/スタティックメソッド)
		Raises:
			NotAllowed: ルート要素以外で使用 ※静的に取得する用途に限定
		"""
		if not self.is_root:
			raise Errors.NotAllowed(ReflectionTypeVar.invocation, self, name)

		return Reflection.factory().on.new_static_method(self.atom.method_of(name)).down(ReflectionFunction)

	# endregion
