from typing import Annotated, override

from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomInquiries, AtomTypes
from FDev.Main.Core.Reflection.Atom.AtomTrait import AtomTrait
from FDev.Main.Core.Reflection.Entity.EntityScalar import EntityScalar
from FDev.Main.Core.Reflection.TypeInspector import TypeInspector
from tranp.app.compatible.cpp.classes import void
from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed


class AtomTraitScalar(AtomTrait):
	"""型情報トレイト(スカラー)"""

	@property
	@override
	def atom_type(self) -> AtomTypes:
		return AtomTypes.Scalar

	# region 一般

	@override
	def classification(self, atom: Annotated[Atom, Embed.immutable]) -> Classifications:
		return Classifications.Scalar

	@override
	def scalar(self, atom: Annotated[Atom, Embed.immutable]) -> Scalars:
		return atom.origin_scalar

	@override
	def type_name(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return TypeInspector.to_scalar_name(atom.scalar)

	@override
	def dsn(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return ''

	@override
	def its(self, atom: Annotated[Atom, Embed.immutable], inquiry: AtomInquiries) -> bool:
		# XXX 静的/一時データとして扱い、Reflection上のシリアライズは非推奨とする
		if inquiry == AtomInquiries.Replicable:
			return False
		else:
			return super().its(atom, inquiry)

	@override
	def is_same_strict(self, atom: Annotated[Atom, Embed.immutable], other: Annotated[Atom, Embed.immutable]) -> bool:
		return atom.scalar == other.scalar

	# endregion
	# region 属性更新(親=スカラー)

	@override
	def apply_entity(self, atom: Annotated[Atom, Embed.immutable], object_at: CP[void], value_at: CP[void]) -> None:
		if atom.scalar == Scalars.Boolean:
			object_at.down(EntityScalar).on.value.Set(bool, value_at.down(bool).raw)
		elif atom.scalar == Scalars.Integer:
			object_at.down(EntityScalar).on.value.Set(int, value_at.down(int).raw)
		elif atom.scalar == Scalars.Float:
			object_at.down(EntityScalar).on.value.Set(float, value_at.down(float).raw)
		elif atom.scalar == Scalars.String:
			object_at.down(EntityScalar).on.value.Set(str, value_at.down(str).raw)

	# endregion
