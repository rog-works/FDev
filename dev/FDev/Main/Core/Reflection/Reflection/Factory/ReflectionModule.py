from typing import override

from FDev.Main.Core.Reflection.Reflection.Factory.IReflectionFactory import IReflectionFactory, IReflectionModuleFactory
from FDev.Main.Core.Reflection.Reflection.Factory.ReflectionFactory import ReflectionFactory
from FDev.Main.Core.Reflection.Reflection.IReflection import IReflection
from FDev.Main.Core.Reflection.Reflection.Operation.IReflectionOperation import IReflectionOperation
from FDev.Main.Core.Reflection.Reflection.Operation.ReflectionOperation import ReflectionOperation
from tranp.app.compatible.cpp.cvar import CSP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS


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
