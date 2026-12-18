from typing import Annotated, Any, cast

from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomInquiries
from FDev.Main.Core.Reflection.Atom.AtomTrait import AtomTrait
from FDev.Main.Core.Reflection.TypeInspector import TypeInspector
from tranp.app.compatible.cpp.classes import void
from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.Templates.Casts import CastFieldChecked
from UE5.CoreUObject.UObject.Object import PropertyFlags_
from UE5.CoreUObject.UObject.UnrealType import ArrayProperty, MapProperty, ObjectProperty, ScriptArrayHelper, ScriptMapHelper


class AtomTraitPropBase(AtomTrait):
	"""型情報トレイト(プロパティー/基底)"""

	# region 一般

	def _its(self, atom: Annotated[Atom, Embed.immutable], inquiry: AtomInquiries) -> bool:
		if inquiry == AtomInquiries.Param:
			return TypeInspector.is_prop_param(atom.origin_prop)
		elif inquiry == AtomInquiries.Return:
			return TypeInspector.is_prop_return(atom.origin_prop)
		elif inquiry == AtomInquiries.Replicable:
			return atom.origin_prop.on.HasAnyPropertyFlags(PropertyFlags_.CPF_Net)
		else:
			return super().its(atom, inquiry)

	# endregion
	# region 属性参照・更新(親=クラス/構造体)

	def _attr_at_addr_traverse(self, atom: Annotated[Atom, Embed.immutable], object_at: CP[void]) -> CP[void]:
		return CastFieldChecked(ObjectProperty, atom.origin_prop).on.GetObjectPropertyValue_InContainer(object_at)

	def _attr_at(self, atom: Annotated[Atom, Embed.immutable], object_at: CP[void]) -> CP[void]:
		return atom.origin_prop.on.ContainerPtrToValuePtr(void, object_at)

	@Embed.python
	def _apply_to_attr_addr(self, atom: Annotated[Atom, Embed.immutable], object_at: CP[void], value_at: CP[void]) -> None:
		# XXX オリジンから属性名を補完できるのはAtomTraitProp系のみ。その他のオリジンではこのような特殊化は不要なため、そもそもこのメソッドを利用しない
		symbol = TypeInspector.to_definition_name_for_struct_prop(atom.origin_prop.on.GetAuthoredName())
		setattr(object_at.raw, symbol, value_at)

	@Embed.python
	def _apply_to_attr(self, atom: Annotated[Atom, Embed.immutable], object_at: CP[void], value_at: CP[void]) -> None:
		# XXX オリジンから属性名を補完できるのはAtomTraitProp系のみ。その他のオリジンではこのような特殊化は不要なため、そもそもこのメソッドを利用しない
		symbol = TypeInspector.to_definition_name_for_struct_prop(atom.origin_prop.on.GetAuthoredName())
		setattr(object_at.raw, symbol, value_at.raw)

	@Embed.alias(_apply_to_attr_addr.__name__)
	def _apply_to_attr_addr_cpp(self, atom: Annotated[Atom, Embed.immutable], object_at: CP[void], value_at: CP[void]) -> None:
		# XXX `void* value_at`は実体参照(`*value_at`)した上で代入されるため、ダブルポインターとして渡すことでアドレス値を更新する
		atom.origin_prop.on.CopyCompleteValue(self.attr_at(atom, Atom.Contexts.Unders, object_at, traversable=False), CP(value_at))

	@Embed.alias(_apply_to_attr.__name__)
	def _apply_to_attr_cpp(self, atom: Annotated[Atom, Embed.immutable], object_at: CP[void], value_at: CP[void]) -> None:
		atom.origin_prop.on.CopyCompleteValue(self.attr_at(atom, Atom.Contexts.Unders, object_at), value_at)

	# endregion
	# region 属性参照・更新(親=配列/連想配列)

	def _in_array(self, atom: Annotated[Atom, Embed.immutable]) -> bool:
		return atom.origin_prop.on.GetOwner(ArrayProperty) is not None

	def _element_at_in_array_addr_traverse(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int) -> CP[void]:
		return CastFieldChecked(ObjectProperty, atom.origin_prop).on.GetObjectPropertyValue_InContainer(self._element_at_in_array(atom, collection_at, index))

	def _element_at_in_array(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int) -> CP[void]:
		return ScriptArrayHelper(atom.origin_prop.on.GetOwnerChecked(ArrayProperty), collection_at).GetRawPtr(index)

	def _element_at_in_map_addr_traverse(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int) -> CP[void]:
		return CastFieldChecked(ObjectProperty, atom.origin_prop).on.GetObjectPropertyValue(self._element_at_in_map(atom, collection_at, index))

	def _element_at_in_map(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int) -> CP[void]:
		helper = ScriptMapHelper(atom.origin_prop.on.GetOwnerChecked(MapProperty), collection_at)
		return helper.GetValuePtr(helper.FindInternalIndex(index))

	def _map_key_at_addr(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int) -> CP[void]:
		return CastFieldChecked(ObjectProperty, atom.origin_prop).on.GetObjectPropertyValue(self._map_key_at(atom, collection_at, index))

	def _map_key_at(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int) -> CP[void]:
		helper = ScriptMapHelper(atom.origin_prop.on.GetOwnerChecked(MapProperty), collection_at)
		return helper.GetKeyPtr(helper.FindInternalIndex(index))

	@Embed.python
	def _apply_to_element_addr(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int, value_at: CP[void]) -> None:
		if self._in_array(atom):
			elements = cast(list[void], collection_at.raw)
			elements[index] = value_at
		else:
			entries = cast(dict[Any, void], collection_at.raw)
			key = list(entries.keys())[index]
			entries[key] = value_at

	@Embed.python
	def _apply_to_element(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int, value_at: CP[void]) -> None:
		if self._in_array(atom):
			elements = cast(list[void], collection_at.raw)
			elements[index] = value_at.raw
		else:
			entries = cast(dict[Any, void], collection_at.raw)
			key = list(entries.keys())[index]
			entries[key] = value_at.raw

	@Embed.alias(_apply_to_element_addr.__name__)
	def _apply_to_element_addr_cpp(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int, value_at: CP[void]) -> None:
		atom.origin_prop.on.CopyCompleteValue(self.element_at(atom, collection_at, index, traversable=False), CP(value_at))

	@Embed.alias(_apply_to_element.__name__)
	def _apply_to_element_cpp(self, atom: Annotated[Atom, Embed.immutable], collection_at: CP[void], index: int, value_at: CP[void]) -> None:
		atom.origin_prop.on.CopyCompleteValue(self.element_at(atom, collection_at, index), value_at)

	# endregion
