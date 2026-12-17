from enum import Enum

from tranp.app.compatible.python.embed import Embed


class OpConst:
	"""演算子"""

	class Logic(Enum):
		"""論理演算子"""
		And = 'and'
		Or = 'or'

	class Compare(Enum):
		"""比較演算子"""
		Equal = '=='
		NotEqual = '!='
		Less = '<'
		Greater = '>'
		LessEqual = '<='
		GreaterEqual = '>='
		In = 'in'
		NotIn = 'not in'
		Is = 'is'
		IsNot = 'is not'

	class Airthmetic(Enum):
		"""算術演算子"""
		Add = '+'
		Sub = '-'
		Mul = '*'
		Div = '/'
		Mod = '%'

	class Domains(Enum):
		"""演算カテゴリー"""
		Logic = 'logic'
		Compare = 'compare'
		Airthmetic = 'airthmetic'

	@classmethod
	def to_logic(cls, op_str: str) -> Logic:
		"""Args: op_str: 論理演算子(文字列) Returns: 論理演算子"""
		to_op = Embed.static(cls.to_logic).decl(lambda: {
			cls.Logic.And.value: cls.Logic.And,
			cls.Logic.Or.value: cls.Logic.Or,
		})
		return to_op[op_str]

	@classmethod
	def to_compare(cls, op_str: str) -> Compare:
		"""Args: op_str: 比較演算子(文字列) Returns: 比較演算子"""
		to_op = Embed.static(cls.to_compare).decl(lambda: {
			cls.Compare.Equal.value: cls.Compare.Equal,
			cls.Compare.NotEqual.value: cls.Compare.NotEqual,
			cls.Compare.Less.value: cls.Compare.Less,
			cls.Compare.Greater.value: cls.Compare.Greater,
			cls.Compare.LessEqual.value: cls.Compare.LessEqual,
			cls.Compare.GreaterEqual.value: cls.Compare.GreaterEqual,
			cls.Compare.In.value: cls.Compare.In,
			cls.Compare.NotIn.value: cls.Compare.NotIn,
			cls.Compare.Is.value: cls.Compare.Is,
			cls.Compare.IsNot.value: cls.Compare.IsNot,
		})
		return to_op[op_str]

	@classmethod
	def to_airthmetic(cls, op_str: str) -> Airthmetic:
		"""Args: op_str: 算術演算子(文字列) Returns: 算術演算子"""
		to_op = Embed.static(cls.to_airthmetic).decl(lambda: {
			cls.Airthmetic.Add.value: cls.Airthmetic.Add,
			cls.Airthmetic.Sub.value: cls.Airthmetic.Sub,
			cls.Airthmetic.Mul.value: cls.Airthmetic.Mul,
			cls.Airthmetic.Div.value: cls.Airthmetic.Div,
			cls.Airthmetic.Mod.value: cls.Airthmetic.Mod,
		})
		return to_op[op_str]
