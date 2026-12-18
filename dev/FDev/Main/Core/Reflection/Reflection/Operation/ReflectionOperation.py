from typing import Annotated, override

from tranp.app.compatible.cpp.classes import double, int64, uint8
from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from UE5.Core.UObject.NameTypes import Name, Text

from compatible.lang.error import Errors
from FDev.Main.Const.OpConst import OpConst
from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.Atoms import Atoms
from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionArray import ReflectionArray
from FDev.Main.Core.Reflection.Reflection.Impl.ReflectionScalar import ReflectionScalar
from FDev.Main.Core.Reflection.Reflection.IReflection import IReflection
from FDev.Main.Core.Reflection.Reflection.Operation.IReflectionOperation import IReflectionOperation
from FDev.Main.Core.VM.Operation.CompareOperation import CompareOperation


class ReflectionOperation(IReflectionOperation[IReflection]):
	"""演算モジュール(リフレクション)"""

	@override
	def logic(self, left: CP[IReflection], op: OpConst.Logic, right: CP[IReflection]) -> bool:
		"""論理演算

		Args:
			left: 左オペランド
			op: 論理演算子
			right: 右オペランド
		Returns:
			True = 真
		Raises:
			IncompatibleConvertion: 互換性のない型同士を比較
		"""
		if op == OpConst.Logic.And:
			return self.to_bool(left) and self.to_bool(right)
		else:
			return self.to_bool(left) or self.to_bool(right)

	@override
	def logic_not(self, operand: CP[IReflection]) -> bool:
		"""論理演算(否定)

		Args:
			operand: オペランド
		Returns:
			True = 真
		Raises:
			IncompatibleConvertion: 互換性のない型同士を比較
		"""
		return not self.to_bool(operand)

	@override
	def compare(self, left: CP[IReflection], op: OpConst.Compare, right: CP[IReflection]) -> bool:
		"""比較演算

		Args:
			left: 左オペランド
			op: 比較演算子
			right: 右オペランド
		Returns:
			True = 一致
		Raises:
			IncompatibleConvertion: 互換性のない型同士を比較
		"""
		if (left.on.classification == Classifications.Object and right.on.classification == Classifications.Object) \
		or (left.on.classification == Classifications.TypeVar and right.on.classification == Classifications.TypeVar):
			if op == OpConst.Compare.Equal:
				return left.on.entity_at == right.on.entity_at
			elif op == OpConst.Compare.NotEqual:
				return left.on.entity_at != right.on.entity_at
		elif left.on.scalar == Scalars.Boolean and right.on.scalar != Scalars.String:
			return CompareOperation.general(self.to_bool(left), op, self.to_bool(right))
		elif left.on.scalar == Scalars.Integer and right.on.scalar != Scalars.String:
			return CompareOperation.general(self.to_int(left), op, self.to_int(right))
		elif left.on.scalar == Scalars.Float and right.on.scalar != Scalars.String:
			return CompareOperation.general(self.to_float(left), op, self.to_float(right))
		elif left.on.scalar == Scalars.Double and right.on.scalar != Scalars.String:
			return CompareOperation.general(self.to_float(left), op, self.to_float(right))
		elif left.on.scalar == Scalars.String and right.on.scalar == Scalars.String:
			return CompareOperation.general(self.to_string(left), op, self.to_string(right))

		raise Errors.IncompatibleConvertion(ReflectionOperation.compare, left, op, right)

	@override
	def calc_number(self, left: CP[IReflection], op: OpConst.Airthmetic, right: CP[IReflection]) -> float:
		"""算術演算(数字)

		Args:
			left: 左オペランド
			op: 算術演算子
			right: 右オペランド
		Returns:
			演算結果
		Raises:
			IncompatibleConvertion: 互換性のない型同士を演算
		Note:
			```
			* 画一的に処理するため結果は全てfloatとする
			* 利用側で必要に応じてキャストすること
			```
		"""
		if op == OpConst.Airthmetic.Div or (left.on.scalar == Scalars.Float or left.on.scalar == Scalars.Double) or (right.on.scalar == Scalars.Float or right.on.scalar == Scalars.Double):
			return self.__calc_float(self.to_float(left), op, self.to_float(right))
		elif left.on.scalar == Scalars.Boolean or left.on.scalar == Scalars.Integer:
			return self.__calc_int(self.to_int(left), op, self.to_int(right))
		else:
			raise Errors.IncompatibleConvertion(ReflectionOperation.calc_number, left, op, right)

	def __calc_int(self, left: int, op: OpConst.Airthmetic, right: int) -> int:
		"""算術演算(int)

		Args:
			left: 左オペランド
			op: 算術演算子
			right: 右オペランド
		Returns:
			演算結果
		"""
		if op == OpConst.Airthmetic.Add:
			return left + right
		elif op == OpConst.Airthmetic.Sub:
			return left - right
		elif op == OpConst.Airthmetic.Mul:
			return left * right
		elif op == OpConst.Airthmetic.Div:
			return int(left / right)
		else:
			return left % right

	def __calc_float(self, left: float, op: OpConst.Airthmetic, right: float) -> float:
		"""算術演算(float)

		Args:
			left: 左オペランド
			op: 算術演算子
			right: 右オペランド
		Returns:
			演算結果
		"""
		if op == OpConst.Airthmetic.Add:
			return left + right
		elif op == OpConst.Airthmetic.Sub:
			return left - right
		elif op == OpConst.Airthmetic.Mul:
			return left * right
		elif op == OpConst.Airthmetic.Div:
			return left / right
		else:
			return left % right

	@override
	def calc_string(self, left: CP[IReflection], op: OpConst.Airthmetic, right: CP[IReflection]) -> str:
		"""算術演算(文字列)

		Args:
			left: 左オペランド
			op: 算術演算子
			right: 右オペランド
		Returns:
			演算結果
		Raises:
			IncompatibleConvertion: 互換性のない型同士を演算
		Note:
			str同士の文字連結のみサポート
		"""
		if right.on.scalar != Scalars.String or op != OpConst.Airthmetic.Add:
			raise Errors.IncompatibleConvertion(ReflectionOperation.calc_string, left, op, right)

		return self.to_string(left) + self.to_string(right)

	@override
	def to_bool(self, value: CP[IReflection]) -> bool:
		"""Args: value: 値 Returns: 変換後の値"""
		if value.on.classification == Classifications.Scalar:
			scalar_value = value.down(ReflectionScalar)
			if scalar_value.on.scalar == Scalars.Boolean:
				return scalar_value.on.get_bool()
			elif scalar_value.on.scalar == Scalars.Integer:
				return bool(scalar_value.on.get_int())
			elif scalar_value.on.scalar == Scalars.Float:
				return bool(scalar_value.on.get_float())
			elif scalar_value.on.scalar == Scalars.Double:
				return bool(scalar_value.on.get_double())
			elif scalar_value.on.scalar == Scalars.String:
				return len(scalar_value.on.get_string()) > 0
		elif value.on.classification == Classifications.Object:
			return True
		elif value.on.classification == Classifications.TypeVar:
			return True
		elif value.on.classification == Classifications.Array:
			return value.down(ReflectionArray).on.length > 0
		elif value.on.classification == Classifications.Map:
			return value.down(ReflectionArray).on.length > 0
		elif value.on.classification == Classifications.Struct and value.on.is_a(Atoms.from_type(Json.StaticStruct())):
			# Jsonのみプロパティーの有無を元に真偽値を判定
			return value.on.length > 0

		raise Errors.IncompatibleConvertion(ReflectionOperation.to_bool, value)

	@override
	def to_int(self, value: CP[IReflection]) -> int:
		"""Args: value: 値 Returns: 変換後の値"""
		scalar_value = value.down(ReflectionScalar)
		if scalar_value.on.scalar == Scalars.Boolean:
			return int(scalar_value.on.get_bool())
		elif scalar_value.on.scalar == Scalars.Integer:
			return scalar_value.on.get_int()
		elif scalar_value.on.scalar == Scalars.Float:
			return int(scalar_value.on.get_float())
		elif scalar_value.on.scalar == Scalars.Double:
			return int(scalar_value.on.get_double())
		elif scalar_value.on.scalar == Scalars.String:
			return int(scalar_value.on.get_string())
		else:
			raise Errors.IncompatibleConvertion(ReflectionOperation.to_int, value)

	@override
	def to_float(self, value: CP[IReflection]) -> float:
		"""Args: value: 値 Returns: 変換後の値"""
		scalar_value = value.down(ReflectionScalar)
		if scalar_value.on.scalar == Scalars.Boolean:
			return 1.0 if scalar_value.on.get_bool() else 0.0
		elif scalar_value.on.scalar == Scalars.Integer:
			return float(scalar_value.on.get_int())
		elif scalar_value.on.scalar == Scalars.Float:
			return scalar_value.on.get_float()
		elif scalar_value.on.scalar == Scalars.Double:
			return scalar_value.on.get_double()
		elif scalar_value.on.scalar == Scalars.String:
			return float(scalar_value.on.get_string())
		else:
			raise Errors.IncompatibleConvertion(ReflectionOperation.to_float, value)

	@override
	def to_string(self, value: CP[IReflection]) -> str:
		"""Args: value: 値 Returns: 変換後の値"""
		scalar_value = value.down(ReflectionScalar)
		if scalar_value.on.scalar == Scalars.Boolean:
			return 'true' if scalar_value.on.get_bool() else 'false'
		elif scalar_value.on.scalar == Scalars.Integer:
			return str(scalar_value.on.get_int())
		elif scalar_value.on.scalar == Scalars.Float:
			return str(scalar_value.on.get_float())
		elif scalar_value.on.scalar == Scalars.Double:
			return str(float(scalar_value.on.get_double()))
		elif scalar_value.on.scalar == Scalars.String:
			return scalar_value.on.get_string()
		else:
			raise Errors.IncompatibleConvertion(ReflectionOperation.to_string, value)

	@override
	def assignable(self, receiver: CP[IReflection], value: CP[IReflection]) -> bool:
		"""代入可否を判定

		Args:
			receiver: 代入先
			value: 値
		Returns:
			True = 代入出来る
		Note:
			```
			### 代入条件
			クラス: 同じか派生クラス
			スカラー: 数値型同士/文字列型同士
			タイプ変数: タイプ変数同士
			それ以外: 完全一致
			```
		"""
		if receiver.on.classification != value.on.classification:
			return False

		if receiver.on.classification == Classifications.Object:
			return value.on.is_a(receiver.on.atom)
		elif receiver.on.classification == Classifications.TypeVar:
			return True
		elif receiver.on.classification == Classifications.Array:
			return self.__assignable_for_collection(receiver, value)
		elif receiver.on.classification == Classifications.Map:
			return self.__assignable_for_collection(receiver, value)
		elif receiver.on.classification == Classifications.Scalar:
			return self.__assignable_for_scalar(receiver, value)
		else:
			return receiver.on.is_same(value)
		
	def __assignable_for_collection(self, receiver: CP[IReflection], value: CP[IReflection]) -> bool:
		"""代入可否を判定(配列/連想配列)

		Args:
			receiver: 代入先
			value: 値
		Returns:
			True = 代入出来る
		Note:
			XXX AtomTraitへ移設を検討
		"""
		receiver_value_atom: Annotated[Atom, Embed.immutable] = receiver.on.atom.under_at(Atom.Contexts.Unders, Atom.Keys.ValueAt)
		value_value_atom: Annotated[Atom, Embed.immutable] = value.on.atom.under_at(Atom.Contexts.Unders, Atom.Keys.ValueAt)
		if receiver_value_atom.classification != value_value_atom.classification:
			return False

		# XXX 配列の共変性を考慮する場合、完全一致が期待値なのでは？
		if receiver_value_atom.classification == Classifications.Object:
			return value_value_atom.is_a(receiver_value_atom)
		elif receiver_value_atom.classification == Classifications.TypeVar:
			return True
		else:
			return receiver.on.is_same(value)

	def __assignable_for_scalar(self, receiver: CP[IReflection], value: CP[IReflection]) -> bool:
		"""代入可否を判定(スカラー)

		Args:
			receiver: 代入先
			value: 値
		Returns:
			True = 代入出来る
		"""
		numerics = Embed.static(ReflectionOperation.__assignable_for_scalar, key='numerics').decl(lambda: [
			Scalars.Boolean,
			Scalars.Byte,
			Scalars.Integer,
			Scalars.Int64,
			Scalars.Float,
			Scalars.Double,
		])
		strings = Embed.static(ReflectionOperation.__assignable_for_scalar, key='strings').decl(lambda: [
			Scalars.String,
			Scalars.Name,
			Scalars.Text,
		])
		return (receiver.on.scalar in numerics and value.on.scalar in numerics) or (receiver.on.scalar in strings and value.on.scalar in strings)

	@override
	def assign_for_scalar(self, receiver: CP[IReflection], value: CP[IReflection]) -> None:
		"""代入(スカラー)

		Args:
			receiver: 代入先
			value: 値
		Raises:
			IncompatibleConvertion: 互換性のない代入
		"""
		if receiver.on.scalar == Scalars.Boolean:
			receiver.down(ReflectionScalar).on.set_bool(self.to_bool(value))
		elif receiver.on.scalar == Scalars.Byte:
			receiver.down(ReflectionScalar).on.set_byte(uint8(self.to_int(value)))
		elif receiver.on.scalar == Scalars.Integer:
			receiver.down(ReflectionScalar).on.set_int(self.to_int(value))
		elif receiver.on.scalar == Scalars.Int64:
			receiver.down(ReflectionScalar).on.set_int64(int64(self.to_int(value)))
		elif receiver.on.scalar == Scalars.Float:
			receiver.down(ReflectionScalar).on.set_float(self.to_float(value))
		elif receiver.on.scalar == Scalars.Double:
			receiver.down(ReflectionScalar).on.set_double(double(self.to_float(value)))
		elif receiver.on.scalar == Scalars.String:
			receiver.down(ReflectionScalar).on.set_string(self.to_string(value))
		elif receiver.on.scalar == Scalars.Name:
			receiver.down(ReflectionScalar).on.set_name(Name(self.to_string(value)))
		elif receiver.on.scalar == Scalars.Text:
			receiver.down(ReflectionScalar).on.set_text(Text.FromString(self.to_string(value)))
		else:
			raise Errors.IncompatibleConvertion(ReflectionOperation.assign_for_scalar, receiver, value)
