from typing import Annotated, ClassVar

from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Lang.Json.JsonParser import JsonEntryTypes
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomTypes
from FDev.Main.Core.Reflection.Atom.AtomTrait import AtomTrait, IAtomModuleFactory, IAtomTraitFactory
from FDev.Main.Core.Reflection.ClassDSN import ClassDSN
from FDev.Main.Core.Reflection.TypeInspector import TypeInspector
from tranp.app.compatible.cpp.cvar import CP, CSP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.Object import NewObject, UClass, UStruct
from UE5.CoreUObject.UObject.UnrealType import Property


class Atoms:
	"""Atomプロバイダー"""

	__TraitFactory: ClassVar[CSP[IAtomTraitFactory] | None] = None
	__TraitTypes: ClassVar[dict[CP[UStruct], CSP[AtomTrait]]] = {}
	__TraitProps: ClassVar[dict[CP[Property], CSP[AtomTrait]]] = {}
	__TraitSpecs: ClassVar[dict[AtomTypes, CSP[AtomTrait]]] = {}
	__AtomTypes: ClassVar[dict[CP[UStruct], CSP[Atom]]] = {}
	__AtomTypeVars: ClassVar[dict[CP[UClass], CSP[Atom]]] = {}
	__AtomProps: ClassVar[dict[CP[Property], CSP[Atom]]] = {}
	__AtomJsons: ClassVar[dict[JsonEntryTypes, CSP[Atom]]] = {}
	__AtomScalars: ClassVar[dict[Scalars, CSP[Atom]]] = {}

	@classmethod
	def from_type(cls, utype: CP[UStruct]) -> Annotated[Atom, Embed.immutable]:
		"""型情報からインスタンスを生成

		Args:
			utype: 型情報
		Returns:
			型情報(クラス・構造体・関数) @immutable
		"""
		if utype not in cls.__AtomTypes:
			cls.__AtomTypes[utype] = Atom.make_root(utype, cls.new_trait_type(utype))

		return cls.__AtomTypes[utype].raw

	@classmethod
	def from_type_var(cls, uclass: CP[UClass]) -> Annotated[Atom, Embed.immutable]:
		"""型情報からインスタンスを生成

		Args:
			uclass: 型情報
		Returns:
			型情報(タイプ変数) @immutable
		"""
		if uclass not in cls.__AtomTypeVars:
			cls.__AtomTypeVars[uclass] = Atom.make_root(uclass, cls.new_trait_spec(AtomTypes.TypeTypeVar))

		return cls.__AtomTypeVars[uclass].raw

	@classmethod
	def from_json(cls, json: Json) -> Annotated[Atom, Embed.immutable]:
		"""Jsonからインスタンスを生成

		Args:
			json: JSON
		Returns:
			型情報(JSON) @immutable
		"""
		if json.entry_type not in cls.__AtomJsons:
			cls.__AtomJsons[json.entry_type] = Atom.make_json(json.entry_type, cls.new_trait_spec(AtomTypes.Json))

		return cls.__AtomJsons[json.entry_type].raw

	@classmethod
	def from_scalar(cls, scalar: Scalars) -> Annotated[Atom, Embed.immutable]:
		"""値型の種別からインスタンスを生成

		Args:
			scalar: 値型の種別
		Returns:
			型情報(スカラー) @immutable
		"""
		if scalar not in cls.__AtomScalars:
			cls.__AtomScalars[scalar] = Atom.make_scalar(scalar, cls.new_trait_spec(AtomTypes.Scalar))

		return cls.__AtomScalars[scalar].raw

	@classmethod
	def for_under_prop(cls, prop: CP[Property]) -> Annotated[Atom, Embed.immutable]:
		"""配下要素のインスタンスを生成(プロパティー)

		Args:
			prop: プロパティー情報
		Returns:
			型情報(属性) @immutable
		"""
		if prop not in cls.__AtomProps:
			cls.__AtomProps[prop] = Atom.make_under_prop(prop, cls.new_trait_prop(prop))

		return cls.__AtomProps[prop].raw

	@classmethod
	def trait_factory(cls) -> CP[IAtomTraitFactory]:
		"""Returns: 型情報トレイトファクトリー"""
		if not cls.__TraitFactory:
			uclass = ClassDSN.from_module_path('FDev.Main.Core.Reflection.Atom.AtomTraitFactory.AtomModuleFactory').resolve_class()
			cls.__TraitFactory = NewObject(IAtomModuleFactory, uclass, uclass).on.factory()

		return cls.__TraitFactory.addr

	@classmethod
	def new_trait_type(cls, utype: CP[UStruct]) -> CP[AtomTrait]:
		"""型情報を生成

		Args:
			utype: クラス・構造体の型情報
		Returns:
			型情報トレイト
		"""
		if utype not in cls.__TraitTypes:
			to_atom_types = Embed.static(cls.new_trait_type).decl(lambda: {
				Classifications.Function: AtomTypes.TypeFunction,
				Classifications.Struct: AtomTypes.TypeStruct,
				Classifications.Object: AtomTypes.TypeObject,
			})
			classification = TypeInspector.type_to_classfication(utype)
			cls.__TraitTypes[utype] = cls.trait_factory().on.create(to_atom_types[classification])

		return cls.__TraitTypes[utype].addr

	@classmethod
	def new_trait_prop(cls, prop: CP[Property]) -> CP[AtomTrait]:
		"""型情報を生成

		Args:
			prop: プロパティー情報
		Returns:
			型情報トレイト
		"""
		if prop not in cls.__TraitProps:
			to_atom_types = Embed.static(cls.new_trait_prop).decl(lambda: {
				Classifications.Scalar: AtomTypes.PropScalar,
				Classifications.Array: AtomTypes.PropArray,
				Classifications.Map: AtomTypes.PropMap,
				Classifications.Struct: AtomTypes.PropStruct,
				Classifications.Object: AtomTypes.PropObject,
				Classifications.TypeVar: AtomTypes.PropTypeVar,
			})
			classification = TypeInspector.prop_to_classfication(prop)
			cls.__TraitProps[prop] = cls.trait_factory().on.create(to_atom_types[classification])

		return cls.__TraitProps[prop].addr

	@classmethod
	def new_trait_spec(cls, atom_type: AtomTypes) -> CP[AtomTrait]:
		"""型情報を生成

		Args:
			atom_type: 型情報種別
		Returns:
			型情報トレイト
		"""
		if atom_type not in cls.__TraitSpecs:
			cls.__TraitSpecs[atom_type] = cls.trait_factory().on.create(atom_type)

		return cls.__TraitSpecs[atom_type].addr
