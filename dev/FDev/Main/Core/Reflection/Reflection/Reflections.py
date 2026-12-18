from typing import Annotated

from FDev.Main.Const.TypeConst import Classifications
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Lang.Json.JsonEntry import JsonEntry
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Entity.EntityScalar import EntityScalar
from FDev.Main.Core.Reflection.Entity.ICppClass import ICppClass
from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionFunction import ReflectionFunction
from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionObject import ReflectionObject
from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionTypeVar import ReflectionTypeVar
from FDev.Main.Core.Reflection.Reflection.IReflection import IReflection
from FDev.Main.Core.Reflection.Reflection.Reflection import Reflection
from tranp.app.compatible.cpp.cvar import CP, CSP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.Object import UClass, UObject


class Reflections:
	"""リフレクションプロバイダー

	Note:
		CSPの型変換コストを軽減するため、Object/TypeVar/Function以外はIReflectionで返却 ※具象型で返すことに実用性がないため
	"""

	@classmethod
	def from_object(cls, obj: CP[UObject]) -> CSP[ReflectionObject]:
		"""オブジェクトからリフレクションを生成

		Args:
			obj: オブジェクト
		Returns:
			リフレクション(オブジェクト)
		"""
		return Reflection.factory().on.from_object(obj).down(ReflectionObject)

	@classmethod
	def from_uclass(cls, uclass: CP[UClass]) -> CSP[ReflectionTypeVar]:
		"""クラスの型情報からリフレクションを生成

		Args:
			uclass: クラスの型情報
		Returns:
			リフレクション(タイプ変数)
		"""
		return Reflection.factory().on.from_uclass(uclass).down(ReflectionTypeVar)

	@classmethod
	def from_json(cls, json: Json) -> CSP[IReflection]:
		"""JSONからリフレクションを生成

		Args:
			json: JSON
		Returns:
			リフレクション(構造体)
		Raises:
			IncompatibleConvertion: スカラー型を指定
		"""
		return Reflection.factory().on.from_json(json)

	@classmethod
	def from_json_entity(cls, entity: CSP[JsonEntry]) -> CSP[IReflection]:
		"""JSONエントリーからリフレクションを生成

		Args:
			entity: JSONエントリー
		Returns:
			リフレクション(構造体)
		Raises:
			IncompatibleConvertion: スカラー型を指定
		"""
		return Reflection.factory().on.from_json_entity(entity)

	@classmethod
	def from_scalar(cls, entity: Annotated[EntityScalar, Embed.immutable]) -> CSP[IReflection]:
		"""スカラーからリフレクションを生成

		Args:
			entity: スカラー(実体) @immutable
		Returns:
			リフレクション(スカラー)
		"""
		return Reflection.factory().on.from_scalar(entity)

	@classmethod
	def from_cpp_class(cls, entity: CSP[ICppClass]) -> CSP[IReflection]:
		"""C++クラスからリフレクションを生成

		Args:
			entity: C++クラス
		Returns:
			リフレクション(構造体)
		"""
		return Reflection.factory().on.from_cpp_class(entity)

	@classmethod
	def for_method(cls, receiver: CP[UObject], method_name: str) -> CSP[ReflectionFunction]:
		"""レシーバーとメソッド名からリフレクション(関数)を生成

		Args:
			receiver: レシーバー
			method_name: メソッド名
		Returns:
			リフレクション(関数)
		"""
		return cls.from_object(receiver).on.invocation(method_name)

	@classmethod
	def for_static_method(cls, atom: Annotated[Atom, Embed.immutable]) -> CSP[ReflectionFunction]:
		"""型情報からリフレクション(関数)を生成

		Args:
			atom: 型情報(関数) @immutable
		Returns:
			リフレクション(関数)
		"""
		return Reflection.factory().on.new_static_method(atom).down(ReflectionFunction)

	@classmethod
	def restore(cls, json: Json, outer: CP[UObject] | None = None) -> CP[UObject]:
		"""JSONからインスタンスを復元

		Args:
			json: JSON
			outer: 管理オブジェクト (default = None)
		Returns:
			オブジェクト
		"""
		return Reflection.factory().on.restore(json, outer=outer)

	@classmethod
	def new_empty(cls) -> CSP[IReflection]:
		"""空のリフレクションを生成

		Returns:
			リフレクション
		Note:
			XXX 実体は空のスカラープロクシーであるため、本質的には空ではない点に注意
		"""
		return cls.from_scalar(EntityScalar.make_empty())

	@classmethod
	def new_bool(cls, value: bool) -> CSP[IReflection]:
		"""リフレクションを生成(bool)

		Args:
			value: 値
		Returns:
			リフレクション(スカラー)
		"""
		return cls.from_scalar(EntityScalar.make(bool, value))

	@classmethod
	def new_int(cls, value: int) -> CSP[IReflection]:
		"""リフレクションを生成(int)

		Args:
			value: 値
		Returns:
			リフレクション(スカラー)
		"""
		return cls.from_scalar(EntityScalar.make(int, value))

	@classmethod
	def new_float(cls, value: float) -> CSP[IReflection]:
		"""リフレクションを生成(float)

		Args:
			value: 値
		Returns:
			リフレクション(スカラー)
		"""
		return cls.from_scalar(EntityScalar.make(float, value))

	@classmethod
	def new_string(cls, value: str) -> CSP[IReflection]:
		"""リフレクションを生成(str)

		Args:
			value: 値
		Returns:
			リフレクション(スカラー)
		"""
		return cls.from_scalar(EntityScalar.make(str, value))

	@classmethod
	def restore_result(cls, atom: Annotated[Atom, Embed.immutable], json: Json) -> CSP[IReflection]:
		"""関数の戻り値を復元

		Args:
			atom: 型情報(関数) @immutable
			json: JSON
		Returns:
			リフレクション(戻り値)
		Note:
			@see FDev.Main.Core.Net.Servant.ServantServer.invoke_in_client
		"""
		# 関数のスキーマを利用するだけなら通常のメソッドでも実用上は問題ない XXX 濫用に当たるのでシグネチャーを検討
		calls = cls.for_static_method(atom)
		if calls.on.has_returns:
			calls.on.restore_result(json)
			return calls.on.result() 
		else:
			return cls.new_empty()

	@classmethod
	def actualize(cls, value: CSP[IReflection]) -> CSP[IReflection]:
		"""実体参照可能な状態までアンラップを試行する

		Args:
			value: リフレクション
		Returns:
			リフレクション
		Note:
			```
			### アンラップ対象
			* 関数/メソッド: () -> Entity > Entity
			```
		"""
		if value.on.classification == Classifications.Function:
			calls = value.down(ReflectionFunction)
			calls.on.invoke()
			if calls.on.has_returns:
				return cls.actualize(calls.on.result())
			else:
				return cls.new_empty()
		else:
			return value
