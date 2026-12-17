from abc import ABCMeta, abstractmethod

from tranp.app.compatible.cpp.cvar import CP

from App.Main.Const.OpConst import OpConst


class IReflectionOperation[T](metaclass=ABCMeta):
	"""演算モジュール(インターフェイス)"""

	@abstractmethod
	def logic(self, left: CP[T], op: OpConst.Logic, right: CP[T]) -> bool:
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
		...

	@abstractmethod
	def logic_not(self, operand: CP[T]) -> bool:
		"""論理演算(否定)

		Args:
			operand: オペランド
		Returns:
			True = 真
		Raises:
			IncompatibleConvertion: 互換性のない型同士を比較
		"""
		...

	@abstractmethod
	def compare(self, left: CP[T], op: OpConst.Compare, right: CP[T]) -> bool:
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
		...

	@abstractmethod
	def calc_number(self, left: CP[T], op: OpConst.Airthmetic, right: CP[T]) -> float:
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
		...

	@abstractmethod
	def calc_string(self, left: CP[T], op: OpConst.Airthmetic, right: CP[T]) -> str:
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
		...

	@abstractmethod
	def to_bool(self, value: CP[T]) -> bool:
		"""Args: value: 値 Returns: 変換後の値"""
		...

	@abstractmethod
	def to_int(self, value: CP[T]) -> int:
		"""Args: value: 値 Returns: 変換後の値"""
		...

	@abstractmethod
	def to_float(self, value: CP[T]) -> float:
		"""Args: value: 値 Returns: 変換後の値"""
		...

	@abstractmethod
	def to_string(self, value: CP[T]) -> str:
		"""Args: value: 値 Returns: 変換後の値"""
		...

	@abstractmethod
	def assignable(self, receiver: CP[T], value: CP[T]) -> bool:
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
		...

	@abstractmethod
	def assign_for_scalar(self, receiver: CP[T], value: CP[T]) -> None:
		"""代入(スカラー)

		Args:
			receiver: 代入先
			value: 値
		Raises:
			IncompatibleConvertion: 互換性のない代入
		"""
		...


class ReflectionOperationAdaptor[T]:
	"""演算モジュールアダプター"""

	__receiver: CP[T]
	__operation: CP[IReflectionOperation[T]]

	def __init__(self, receiver: CP[T], operation: CP[IReflectionOperation[T]]) -> None:
		"""インスタンスを生成

		Args:
			receiver: レシーバー
			operation: 演算モジュール
		"""
		self.__receiver = receiver
		self.__operation = operation

	def logic(self, op: OpConst.Logic, right: CP[T]) -> bool:
		"""論理演算

		Args:
			op: 論理演算子
			right: 右オペランド
		Returns:
			True = 真
		Raises:
			IncompatibleConvertion: 互換性のない型同士を比較
		"""
		return self.__operation.on.logic(self.__receiver, op, right)

	def logic_not(self) -> bool:
		"""論理演算(否定)

		Args:
			operand: オペランド
		Returns:
			True = 真
		Raises:
			IncompatibleConvertion: 互換性のない型同士を比較
		"""
		return self.__operation.on.logic_not(self.__receiver)

	def compare(self, op: OpConst.Compare, right: CP[T]) -> bool:
		"""比較演算

		Args:
			op: 比較演算子
			right: 右オペランド
		Returns:
			True = 一致
		Raises:
			IncompatibleConvertion: 互換性のない型同士を比較
		"""
		return self.__operation.on.compare(self.__receiver, op, right)

	def calc_number(self, op: OpConst.Airthmetic, right: CP[T]) -> float:
		"""算術演算(数字)

		Args:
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
		return self.__operation.on.calc_number(self.__receiver, op, right)

	def calc_string(self, op: OpConst.Airthmetic, right: CP[T]) -> str:
		"""算術演算(文字列)

		Args:
			op: 算術演算子
			right: 右オペランド
		Returns:
			演算結果
		Raises:
			IncompatibleConvertion: 互換性のない型同士を演算
		Note:
			str同士の文字連結のみサポート
		"""
		return self.__operation.on.calc_string(self.__receiver, op, right)

	@property
	def to_bool(self) -> bool:
		"""Returns: 変換後の値"""
		return self.__operation.on.to_bool(self.__receiver)

	@property
	def to_int(self) -> int:
		"""Returns: 変換後の値"""
		return self.__operation.on.to_int(self.__receiver)

	@property
	def to_float(self) -> float:
		"""Returns: 変換後の値"""
		return self.__operation.on.to_float(self.__receiver)

	@property
	def to_string(self) -> str:
		"""Returns: 変換後の値"""
		return self.__operation.on.to_string(self.__receiver)

	def assignable(self, value: CP[T]) -> bool:
		"""代入可否を判定

		Args:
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
		return self.__operation.on.assignable(self.__receiver, value)

	def assign_for_scalr(self, value: CP[T]) -> None:
		"""代入(スカラー)

		Args:
			receiver: 代入先
			value: 値
		Raises:
			IncompatibleConvertion: 互換性のない代入
		"""
		return self.__operation.on.assign_for_scalar(self.__receiver, value)
