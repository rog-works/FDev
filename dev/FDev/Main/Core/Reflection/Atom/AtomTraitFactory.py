from typing import override

from tranp.app.compatible.cpp.cvar import CSP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS

from compatible.lang.error import Errors
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomTypes
from FDev.Main.Core.Reflection.Atom.AtomTrait import AtomTrait, IAtomModuleFactory, IAtomTraitFactory
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitJson import AtomTraitJson
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropArray import AtomTraitPropArray
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropMap import AtomTraitPropMap
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropObject import AtomTraitPropObject
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropScalar import AtomTraitPropScalar
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropStruct import AtomTraitPropStruct
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitPropTypeVar import AtomTraitPropTypeVar
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitScalar import AtomTraitScalar
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitTypeFunction import AtomTraitTypeFunction
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitTypeObject import AtomTraitTypeObject
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitTypeStruct import AtomTraitTypeStruct
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitTypeTypeVar import AtomTraitTypeTypeVar


class AtomTraitFactory(IAtomTraitFactory):
	"""型情報トレイトファクトリー"""

	@override
	def create(self, atom_type: AtomTypes) -> CSP[AtomTrait]:
		"""型情報トレイトを生成

		Args:
			atom_type: 型情報種別
		Returns:
			型情報トレイト
		"""
		if atom_type == AtomTypes.TypeStruct:
			return CSP.new(AtomTraitTypeStruct())
		elif atom_type == AtomTypes.TypeObject:
			return CSP.new(AtomTraitTypeObject())
		elif atom_type == AtomTypes.TypeFunction:
			return CSP.new(AtomTraitTypeFunction())
		elif atom_type == AtomTypes.TypeTypeVar:
			return CSP.new(AtomTraitTypeTypeVar())
		elif atom_type == AtomTypes.PropScalar:
			return CSP.new(AtomTraitPropScalar())
		elif atom_type == AtomTypes.PropArray:
			return CSP.new(AtomTraitPropArray())
		elif atom_type == AtomTypes.PropMap:
			return CSP.new(AtomTraitPropMap())
		elif atom_type == AtomTypes.PropStruct:
			return CSP.new(AtomTraitPropStruct())
		elif atom_type == AtomTypes.PropObject:
			return CSP.new(AtomTraitPropObject())
		elif atom_type == AtomTypes.PropTypeVar:
			return CSP.new(AtomTraitPropTypeVar())
		elif atom_type == AtomTypes.Json:
			return CSP.new(AtomTraitJson())
		elif atom_type == AtomTypes.Scalar:
			return CSP.new(AtomTraitScalar())

		raise Errors.Never(AtomTraitFactory.create, atom_type)


@Embed.alias('U', prefix=True)
@UCLASS()
class AtomModuleFactory(IAtomModuleFactory):
	"""型情報モジュールファクトリー"""

	@override
	def factory(self) -> CSP[IAtomTraitFactory]:
		"""型情報トレイトファクトリーを生成

		Returns:
			型情報トレイトファクトリー
		"""
		return CSP.new(AtomTraitFactory())
