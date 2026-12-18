from typing import Annotated

from FDev.Main.Core.Lang.Convertion import safe_addr
from FDev.Main.Core.Reflection.Atom.Atom import Atom
from FDev.Main.Core.Reflection.Atom.Trait.AtomTraitTypeFunction import AtomTraitTypeFunction
from tranp.app.compatible.cpp.classes import void
from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from UE5.Core.HAL.UnrealMemory import Memory
from UE5.CoreUObject.Templates.Casts import Cast
from UE5.CoreUObject.UObject.Object import UFunction


class EntityCalls:
	"""関数コールの実体プロクシー(引数・戻り値を管理)

	Note:
		```
		### read_onlyに関して
		* リフレクション経由の代入を禁止する目的で利用
		* このクラスにおいては特に何も影響しない
		```
	"""

	@Embed.python
	class Body:
		"""擬態オブジェクト @python"""
		...

	atom: Annotated[Atom, Embed.immutable]
	read_only: bool
	__body_at: CP[void]

	def __init__(self, atom: Annotated[Atom, Embed.immutable]) -> None:
		"""インスタンスを生成

		Args:
			Atom: 型情報 @immutable
		"""
		self.atom = atom
		self.read_only = False
		self.__body_at = EntityCalls.make_body(atom)

	@Embed.python
	def __del__(self) -> None:
		"""インスタンスを破棄"""
		self.__py_destroy__()

	def __py_destroy__(self) -> None:
		"""インスタンスを破棄"""
		if self.__body_at is None:
			return

		atom_trait = self.atom.trait.down(AtomTraitTypeFunction)
		for key, attr in atom_trait.on.returns(self.atom):
			attr.origin_prop.on.DestroyValue(attr.attr_at(Atom.Contexts.Params, self.entity_at, traversable=False))

		for key, attr in atom_trait.on.params(self.atom):
			attr.origin_prop.on.DestroyValue(attr.attr_at(Atom.Contexts.Params, self.entity_at, traversable=False))

		Memory.Free(self.__body_at)

	@Embed.ignore()
	def __py_copy__(self, other: Annotated['EntityCalls', Embed.immutable]) -> None:
		"""コピーコンストラクター @ignore"""
		...

	@classmethod
	@Embed.python
	def make_body(cls, atom: Annotated[Atom, Embed.immutable]) -> CP[void]:
		"""実体を生成

		Args:
			Atom: 型情報 @immutable
		Returns:
			実体の先頭アドレス
		"""
		atom_trait = atom.trait.down(AtomTraitTypeFunction)
		body = EntityCalls.Body()
		for key, attr in atom_trait.on.params(atom):
			setattr(body, key, attr.origin_prop.on.new())

		for key, attr in atom_trait.on.returns(atom):
			setattr(body, key, attr.origin_prop.on.new())

		return CP(body)

	@classmethod
	@Embed.alias(make_body.__name__)
	def make_body_cpp(cls, atom: Annotated[Atom, Embed.immutable]) -> CP[void]:
		"""実体を生成 @cpp

		Args:
			Atom: 型情報 @immutable
		Returns:
			実体の先頭アドレス
		"""
		utype = atom.origin_utype
		size = utype.on.GetStructureSize()
		if Cast(UFunction, utype):
			size = utype.as_a(UFunction).on.ParmsSize

		body_at = Memory.Malloc(size)
		Memory.Memzero(body_at, size)

		atom_trait = atom.trait.down(AtomTraitTypeFunction)
		for key, attr in atom_trait.on.params(atom):
			attr.origin_prop.on.InitializeValue(attr.attr_at(Atom.Contexts.Params, body_at, traversable=False))

		for key, attr in atom_trait.on.returns(atom):
			attr.origin_prop.on.InitializeValue(attr.attr_at(Atom.Contexts.Params, body_at, traversable=False))

		return body_at

	@property
	def entity_at(self) -> CP[void]:
		"""Returns: 実体の先頭アドレス"""
		return safe_addr(self.__body_at)
