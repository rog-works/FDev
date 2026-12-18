from typing import Annotated, override

from tranp.app.compatible.cpp.classes import void
from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed

from compatible.lang.error import Errors
from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Lang.Json.Json import Json
from FDev.Main.Core.Lang.Json.JsonParser import JsonEntryTypes
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.AtomConst import AtomInquiries, AtomTypes
from FDev.Main.Core.Reflection.Atom.Atoms import Atoms
from FDev.Main.Core.Reflection.Atom.AtomTrait import AtomTrait
from FDev.Main.Core.Reflection.ClassDSN import ClassDSN


class AtomTraitJson(AtomTrait):
	"""型情報トレイト(JSON)"""

	@property
	@override
	def atom_type(self) -> AtomTypes:
		return AtomTypes.Json

	# region 一般

	@override
	def classification(self, atom: Annotated[Atom, Embed.immutable]) -> Classifications:
		return Json.to_classification(atom.origin_json_type)

	@override
	def scalar(self, atom: Annotated[Atom, Embed.immutable]) -> Scalars:
		return Json.to_scalar(atom.origin_json_type)

	@override
	def type_name(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		return Json.to_type_name(atom.origin_json_type)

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
		if other.classification == Classifications.Scalar:
			# スカラー: 同型
			return atom.scalar == other.scalar
		elif other.trait.on.atom_type == AtomTypes.TypeStruct:
			# 対型情報: JSONのみ XXX このケースでは、必ずis_same経由になるため、代入される可能性は無視して良い
			return other.origin_utype == Json.StaticStruct()

		# 対JSON
		# XXX Array/Objectは比較コストが高い割に、大抵一致しないため比較しない
		# XXX assign/is_sameどちらの場合でも不許可とする
		raise Errors.IncompatibleConvertion(AtomTraitJson.is_same_strict, atom, other)

	# endregion
	# region 一般(クラス/構造体)

	@override
	def class_dsn(self, atom: Annotated[Atom, Embed.immutable]) -> str:
		if atom.origin_json_type != JsonEntryTypes.Object:
			raise Errors.NotAllowed(AtomTraitJson.class_dsn, atom)

		return ClassDSN.from_type(Json.StaticStruct()).dsn

	@override
	def is_a(self, atom: Annotated[Atom, Embed.immutable], base: Annotated[Atom, Embed.immutable]) -> bool:
		if atom.origin_json_type != JsonEntryTypes.Array and atom.origin_json_type != JsonEntryTypes.Object:
			raise Errors.NotAllowed(AtomTraitJson.class_dsn, atom)

		# XXX baseはTypeStruct以外ほぼあり得ないので限定的に判定
		# XXX あくまでも構造体として型を比較するため、シグネチャーは考慮しない
		return base.origin_utype == Json.StaticStruct()

	# endregion
	# region スキーマ

	@override
	def length(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json]) -> int:
		if atom.origin_json_type != JsonEntryTypes.Array and atom.origin_json_type != JsonEntryTypes.Object:
			raise Errors.NotAllowed(AtomTraitJson.length, atom)

		return context.on.length

	@override
	def key_at(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], index: int) -> str:
		if atom.origin_json_type != JsonEntryTypes.Array and atom.origin_json_type != JsonEntryTypes.Object:
			raise Errors.NotAllowed(AtomTraitJson.key_at, atom)

		return context.on.key_at(index)

	@override
	def has_key(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], key: str) -> bool:
		if atom.origin_json_type != JsonEntryTypes.Array and atom.origin_json_type != JsonEntryTypes.Object:
			raise Errors.NotAllowed(AtomTraitJson.has_key, atom)

		return context.on.has_key(key)

	@override
	def under_at(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], index: int) -> Annotated[Atom, Embed.immutable]:
		if atom.origin_json_type != JsonEntryTypes.Array and atom.origin_json_type != JsonEntryTypes.Object:
			raise Errors.NotAllowed(AtomTraitJson.under_at, atom)

		return Atoms.from_json(context.on.at(index))

	@override
	def under_of(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], name: str) -> Annotated[Atom, Embed.immutable]:
		if atom.origin_json_type != JsonEntryTypes.Array and atom.origin_json_type != JsonEntryTypes.Object:
			raise Errors.NotAllowed(AtomTraitJson.under_of, atom)

		return Atoms.from_json(context.on.by(name))

	# endregion
	# region 属性参照・更新(親=クラス/構造体)

	@override
	def attr_at(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], object_at: CP[void], traversable: bool = True) -> CP[void]:
		return context.on.entity_at

	@override
	def apply_to_attr(self, atom: Annotated[Atom, Embed.immutable], context: CP[Json], object_at: CP[void], value_at: CP[void]) -> None:
		if context.on.is_bool:
			context.on.set_value(value_at.down(bool).raw)
		elif context.on.is_int:
			context.on.set_value(value_at.down(int).raw)
		elif context.on.is_float:
			context.on.set_value(value_at.down(float).raw)
		elif context.on.is_string:
			context.on.set_value(value_at.down(str).raw)
		else:
			# FIXME value_atの型が特定出来ない以上、Jsonと断定することも出来ず、結果何も出来ない
			# FIXME 対応するにはvoid*をラップした型安全なアドレス型を実装するより他ない
			raise Errors.NotAllowed(AtomTraitJson.apply_to_attr, atom)

	# endregion
