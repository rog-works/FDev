from compatible.lang.error import Errors
from FDev.Main.Const.OpConst import OpConst


class CompareOperation:
	"""比較演算モジュール"""

	@classmethod
	def general[T_Scalar: (bool, int, float, str)](cls, left: T_Scalar, op: OpConst.Compare, right: T_Scalar) -> bool:
		"""比較演算(一般)

		Args:
			left: 左オペランド
			op: 比較演算子
			right: 右オペランド
		Returns:
			True = 一致
		Raises:
			IncompatibleConvertion: 対象外の演算子を指定
		"""
		if op == OpConst.Compare.Equal:
			return left == right
		elif op == OpConst.Compare.NotEqual:
			return left != right
		elif op == OpConst.Compare.Less:
			return left < right
		elif op == OpConst.Compare.Greater:
			return left > right
		elif op == OpConst.Compare.LessEqual:
			return left <= right
		elif op == OpConst.Compare.GreaterEqual:
			return left >= right
		else:
			raise Errors.IncompatibleConvertion(cls.general)
