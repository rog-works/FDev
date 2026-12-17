from typing import override

from tranp.app.compatible.cpp.cvar import CSP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS

from App.Main.Core.Reflection.Reflection.Factory.IReflectionFactory import IReflectionFactory, IReflectionModuleFactory
from App.Main.Core.Reflection.Reflection.Factory.ReflectionFactory import ReflectionFactory
from App.Main.Core.Reflection.Reflection.IReflection import IReflection
from App.Main.Core.Reflection.Reflection.Operation.IReflectionOperation import IReflectionOperation
from App.Main.Core.Reflection.Reflection.Operation.ReflectionOperation import ReflectionOperation


@Embed.alias('U', prefix=True)
@UCLASS()
class ReflectionModuleFactory(IReflectionModuleFactory):
	"""リフレクションモジュールファクトリー"""

	@override
	def factory(self) -> CSP[IReflectionFactory]:
		"""Returns: リフレクションファクトリー"""
		return CSP.new(ReflectionFactory())

	@override
	def operation(self) -> CSP[IReflectionOperation[IReflection]]:
		"""Returns: 演算モジュール(リフレクション)"""
		return CSP.new(ReflectionOperation())
