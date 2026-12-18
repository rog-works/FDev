# @see Engine/Source/Runtime/CoreUObject/Public/UObject/UnrealType.h

from collections.abc import Callable, Iterator
from enum import Enum
from typing import Annotated, Any, TypeVar, cast

from tranp.app.compatible.cpp.classes import double, int8, int64, uint8, uint32, uint64, void
from tranp.app.compatible.cpp.cvar import CP, CRef, CRefConst
from tranp.app.compatible.python.embed import Embed
from tranp.app.lang.annotation import deprecated
from tranp.app.lang.convertion import as_a
from tranp.app.lang.typehint import ClassTypehint, FunctionTypehint, ScalarTypehint, Typehint
from UE5.Core.UObject.NameTypes import Name, Text
from UE5.CoreUObject.UObject.Object import ClassCastFlags, Field, GenStruct, PropertyFlags, PropertyFlags_, StaticEnum, UClass, UEnum, UFunction, UObject, UStruct
from UE5.CoreUObject.UObject.ObjectMacros import Replicated, UEAnnoProperty

from compatible.lang.error import Errors

T_Field = TypeVar('T_Field', 'Property', UFunction)


@Embed.alias('E', prefix=True)
class FieldIterationFlags(Enum):
	"""フィールドイテレーレーターフラグ"""
	None_ = 0x00
	IncludeSuper = 0x01
	IncludeDeprecated = 0x02
	Default = 0x03


@deprecated
def FindFProperty(field_type: 'type[Property]', owner: CP[UStruct], name: Name | str, flags: FieldIterationFlags = FieldIterationFlags.Default) -> 'CP[Property] | None':
	"""型情報とプロパティー名を元にプロパティー情報を取得

	Args:
		field_type: フィールドの型 ※Property以外で利用する想定が無いため固定
		owner: 所有者の型情報
		name: プロパティー名
	Returns:
		プロパティー情報 | None
	Note:
		UE側のプロパティーを取得する目的で利用 @deprecated 未使用
	"""
	prop_name: str = name if isinstance(name, str) else name.ToString()
	prop_hint = ClassTypehint(owner.on.origin).self_vars()[prop_name]
	return CP(FieldRangeIterator.resolve_prop(owner, prop_hint, prop_name))


@Embed.alias('T', prefix=True)
def FieldRange(field_type: type[T_Field], utype: CP[UStruct], flags: FieldIterationFlags = FieldIterationFlags.Default) -> Iterator[CP[T_Field]]:
	"""指定のフィールドを列挙

	Args:
		field_type: 取得対象のフィールドの型 @python
		utype: 型情報
		flags: フィールドイテレーターフラグ (default = Default)
	Returns:
		イテレーター
	Note:
		XXX 実際はクラスである点に注意
	"""
	if field_type is UFunction:
		for field in FieldRangeIterator.range_for_func(utype.down(UClass)):
			yield field.down(field_type)
	elif isinstance(utype.raw, UFunction):
		for field in FieldRangeIterator.range_for_prop_func(utype.down(UFunction)):
			yield field.down(field_type)
	else:
		for field in FieldRangeIterator.range_for_prop(utype):
			yield field.down(field_type)


@Embed.python
class FieldRangeIterator:
	"""フィールドイテレーター @python"""

	@classmethod
	def range_for_func(cls, uclass: CP[UClass]) -> list[CP[UFunction]]:
		"""Args: uclass: 型情報 Returns: リスト(メソッド)"""
		hint = ClassTypehint(uclass.on.origin)
		ufuncs: list[CP[UFunction]] = []
		for name in hint.methods().keys():
			ufunc = uclass.on.FindFunctionByName(name, raised_no_embed=False)
			if ufunc is None:
				continue

			ufuncs.append(ufunc)

		return ufuncs

	@classmethod
	def range_for_prop_func(cls, ufunc: CP[UFunction]) -> list[CP[Field]]:
		"""Args: ufunc: 型情報 Returns: リスト(プロパティー/メソッド)"""
		if len(ufunc.on.props) == 0:
			func_hint = FunctionTypehint(ufunc.on.method)
			prop_hints = func_hint.params
			return_hint = func_hint.returns
			if not (isinstance(return_hint, ScalarTypehint) and return_hint.is_null):
				prop_hints['ReturnValue'] = return_hint

			props: list[CP[Field]] = [CP(cls.resolve_prop(ufunc, prop_hint, name)) for name, prop_hint in prop_hints.items()]
			ufunc.on.dirty_apply_props(props)

		return ufunc.on.props

	@classmethod
	def range_for_prop(cls, utype: CP[UStruct]) -> list[CP[Field]]:
		"""Args: utype: 型情報 Returns: リスト(プロパティー)"""
		if len(utype.on.props) == 0:
			prop_hints = ClassTypehint(utype.on.origin).self_vars()
			props: list[CP[Field]] = []
			for name, prop_hint in prop_hints.items():
				# XXX 厳密にはtuple[Any]だが、利用上は同じなので簡略化
				metadata = prop_hint.meta(list[Any])
				if metadata and [meta for meta in metadata if type(meta) is list]:
					props.append(CP(cls.resolve_prop(utype, prop_hint, name)))

			utype.on.dirty_apply_props(props)

		return utype.on.props

	@classmethod
	def resolve_prop(cls, owner: 'CP[UStruct | Property]', hint: Typehint, name: str) -> 'Property':
		"""タイプヒントからプロパティー情報を解決

		Args:
			owner: 所有者の型・プロパティー情報
			hint: プロパティーのタイプヒント
			name: プロパティー名
		Returns:
			プロパティー情報
		Raises:
			UnexpectedResult: プロパティーの解決に失敗
		Note:
			```
			### 変数の型に関して
			変数の型は大きく分けて2パターンのみ
			* クラス: ポインター型 (UObjectの派生クラスのみ)
			* 構造体: 実体型
			* その他: 実体型
			### 参照型
			参照型は戻り値用の引数にのみ付与される
			* 実体型: int&, FData&
			* ポインター型: UObj*&
			```
		"""
		actual_hint = hint
		actual_hint = as_a(ScalarTypehint, actual_hint).sub_types[0] if isinstance(actual_hint, ScalarTypehint) and actual_hint.is_union else actual_hint
		pure_hint = as_a(ClassTypehint, actual_hint).sub_types[0] if isinstance(actual_hint, ClassTypehint) and actual_hint.origin is CRef else actual_hint
		if isinstance(pure_hint, ScalarTypehint):
			if pure_hint.is_enum:
				return EnumProperty(owner, actual_hint, name)
			elif pure_hint.origin is bool:
				return BoolProperty(owner, actual_hint, name)
			elif issubclass(pure_hint.origin, float):
				if pure_hint.origin is double:
					return DoubleProperty(owner, actual_hint, name)
				else:
					return FloatProperty(owner, actual_hint, name)
			elif issubclass(pure_hint.origin, int):
				if pure_hint.origin is int8:
					return Int8Property(owner, actual_hint, name)
				elif pure_hint.origin is uint8:
					return ByteProperty(owner, actual_hint, name)
				elif pure_hint.origin is int64:
					return Int64Property(owner, actual_hint, name)
				elif pure_hint.origin is uint64:
					return UInt64Property(owner, actual_hint, name)
				elif pure_hint.origin is uint32:
					return UInt32Property(owner, actual_hint, name)
				else:
					return IntProperty(owner, actual_hint, name)
			elif pure_hint.origin is str:
				return StrProperty(owner, actual_hint, name)
			elif pure_hint.origin is list:
				return ArrayProperty(owner, actual_hint, name)
			elif pure_hint.origin is dict:
				return MapProperty(owner, actual_hint, name)
		elif isinstance(pure_hint, ClassTypehint):
			if pure_hint.origin is Name:
				return NameProperty(owner, actual_hint, name)
			elif pure_hint.origin is Text:
				return TextProperty(owner, actual_hint, name)
			elif pure_hint.origin is CP:
				if issubclass(pure_hint.sub_types[0].origin, UStruct):
					return ClassProperty(owner, actual_hint, name)
				else:
					return ObjectProperty(owner, actual_hint, name)
			else:
				return StructProperty(owner, actual_hint, name)

		raise Errors.UnexpectedResult(owner, hint, name)


@Embed.alias('F', prefix=True)
class FieldClass:
	"""プロパティーの型情報 @see Field.h"""

	origin: 'type[Property]'
	__CastFlags: uint64

	def __init__(self, origin: 'type[Property]') -> None:
		"""インスタンスを生成 @python

		Args:
			origin: プロパティーのクラス
		"""
		self.origin = origin
		self.__CastFlags = FieldClass.__to_cast_flag(origin)

	def GetName(self) -> str:
		"""Returns: プロパティーのクラス名 @python"""
		return self.origin.__name__

	def GetCastFlags(self) -> uint64:
		"""Returns: クラスキャストフラグ"""
		return self.__CastFlags

	@classmethod
	def __to_cast_flag(cls, origin: type[Any]) -> uint64:
		"""Args: origin: プロパティーのクラス Returns: クラスキャストフラグ @python"""
		to_cast_flag = Embed.static(cls.__to_cast_flag).decl(lambda: {
			BoolProperty: ClassCastFlags.CASTCLASS_FBoolProperty,
			Int8Property: ClassCastFlags.CASTCLASS_FInt8Property,
			ByteProperty: ClassCastFlags.CASTCLASS_FByteProperty,
			IntProperty: ClassCastFlags.CASTCLASS_FIntProperty,
			UInt32Property: ClassCastFlags.CASTCLASS_FUInt32Property,
			Int64Property: ClassCastFlags.CASTCLASS_FInt64Property,
			UInt64Property: ClassCastFlags.CASTCLASS_FUInt64Property,
			FloatProperty: ClassCastFlags.CASTCLASS_FFloatProperty,
			DoubleProperty: ClassCastFlags.CASTCLASS_FDoubleProperty,
			StrProperty: ClassCastFlags.CASTCLASS_FStrProperty,
			NameProperty: ClassCastFlags.CASTCLASS_FNameProperty,
			TextProperty: ClassCastFlags.CASTCLASS_FTextProperty,
			EnumProperty: ClassCastFlags.CASTCLASS_FEnumProperty,
			ArrayProperty: ClassCastFlags.CASTCLASS_FArrayProperty,
			MapProperty: ClassCastFlags.CASTCLASS_FMapProperty,
			StructProperty: ClassCastFlags.CASTCLASS_FStructProperty,
			ObjectProperty: ClassCastFlags.CASTCLASS_FObjectProperty,
			ClassProperty: ClassCastFlags.CASTCLASS_FClassProperty,
		})
		return to_cast_flag[origin]


@Embed.python
class PropertyFlagsBuilder:
	"""プロパティーフラグビルダー @python"""

	@classmethod
	def build(cls, owner: 'CP[UStruct | Property]', hint: Typehint, name: str) -> PropertyFlags:
		"""プロパティーフラグを生成

		Args:
			owner: 所有者の型・プロパティー情報
			hint: プロパティーのタイプヒント
			name: プロパティー名
		Returns:
			プロパティーフラグ
		"""
		if isinstance(owner.raw, UFunction):
			return cls.build_for_method(hint, name)
		else:
			return cls.build_for_prop(hint)

	@classmethod
	def build_for_method(cls, hint: Typehint, name: str) -> PropertyFlags:
		"""Args: hint: プロパティーのタイプヒント name: プロパティー名 Returns: プロパティーフラグ(メソッド)"""
		if name == 'ReturnValue' or (hint.origin is CRef or hint.origin is CRefConst):
			# 戻り値 ※参照は戻り値としてのみ利用される
			return PropertyFlags_.CPF_Parm | PropertyFlags_.CPF_ReturnParm
		else:
			# 引数
			return PropertyFlags_.CPF_Parm | PropertyFlags_.CPF_BlueprintVisible

	@classmethod
	def build_for_prop(cls, hint: Typehint) -> PropertyFlags:
		"""Args: hint: プロパティーのタイプヒント Returns: プロパティーフラグ(メンバー変数)"""
		to_flag: dict[type[UEAnnoProperty], PropertyFlags] = {
			Replicated: PropertyFlags_.CPF_Net,
		}
		flags = PropertyFlags_.CPF_BlueprintVisible
		metadata = hint.meta(list[Any])
		if not metadata:
			return flags

		meta_annos = [cast(list[type[UEAnnoProperty]], meta) for meta in metadata if type(meta) is list]
		prop_annos = meta_annos[0] if meta_annos else []
		for prop_class, flag in to_flag.items():
			if prop_class in prop_annos:
				flags |= flag

		return flags


@Embed.python
class PropertyInstantiator:
	"""プロパティーの実体ファクトリー @python"""

	@classmethod
	def new(cls, hint: Typehint) -> Any:
		"""タイプヒントを基に実体を生成

		Args:
			hint: タイプヒント
		Returns:
			実体
		"""
		if isinstance(hint, ScalarTypehint) and hint.is_enum:
			return cls.new_enum(hint)
		elif isinstance(hint, ScalarTypehint) and hint.is_union:
			if not callable(hint.sub_types[0].raw):
				raise Errors.Never(hint.sub_types[0].raw)

			return hint.sub_types[0].raw()
		elif isinstance(hint, ClassTypehint) and hint.origin is CP:
			return cls.new_addr(hint.sub_types[0])
		elif isinstance(hint, ClassTypehint) and hint.origin is CRef:
			return cls.new_ref(hint.sub_types[0])
		else:
			if not callable(hint.raw):
				raise Errors.Never(hint.raw)

			return hint.raw()

	@classmethod
	def new_enum(cls, hint: Typehint) -> Enum:
		"""Args: hint: タイプヒント Returns: 実体(Enum)"""
		# Enumの先頭の定義を初期値として代用
		return list(hint.origin.__iter__())[0]

	@classmethod
	def new_addr(cls, hint: Typehint) -> CP[Any]:
		"""Args: hint: タイプヒント Returns: 実体(オブジェクト)"""
		if not issubclass(as_a(ClassTypehint, hint).raw, UObject):
			raise Errors.Never(hint.raw)

		# アドレス型の実体化は不要なため省略 FIXME CPはNull安全型だが、例外的に許容
		return CP(None)

	@classmethod
	def new_ref(cls, hint: Typehint) -> CRef[Any]:
		"""Args: hint: タイプヒント Returns: 実体(オブジェクト/スカラー)"""
		if hint.origin is CP:
			if isinstance(hint, ClassTypehint) and not issubclass(as_a(ClassTypehint, hint.sub_types[0]).raw, UObject):
				raise Errors.Never(hint.sub_types[0].raw)

			# アドレス型の実体化は不要なため省略 FIXME CPはNull安全型だが、例外的に許容
			return CRef(CP(None))
		else:
			ctor = as_a(ScalarTypehint, hint).origin
			return CRef(ctor())


@Embed.alias('F', prefix=True)
class Property(Field):
	"""プロパティー情報

	Note:
		```
		* 構造体・クラス: メンバー変数
		* 関数: パラメーター・戻り値
		```
	"""

	Owner: 'CP[UStruct | Property]'
	__FieldClass: CP[FieldClass]
	_hint: Typehint
	_name: str
	_flags: PropertyFlags

	def __init__(self, owner: 'CP[UStruct | Property]', hint: Typehint, name: str) -> None:
		"""インスタンスを生成

		Args:
			owner: 所有者の型・プロパティー情報
			hint: プロパティーのタイプヒント @python
			name: プロパティー名 @python
		"""
		self.Owner = owner
		self.__FieldClass = CP(FieldClass(self.__class__))
		# @python
		self._hint = hint
		self._name = name
		self._flags = PropertyFlagsBuilder.build(owner, hint, name)

	@Embed.python
	def new(self) -> Any:
		"""プロパティーの実体を生成

		Returns:
			プロパティーの実体
		Note:
			```
			* テスト以外で利用しないこと
			* UEのリフレクションの仕様に則り、引数なしでインスタンス化が出来る前提
			```
		"""
		return PropertyInstantiator.new(self._hint)

	@Embed.python
	def new_sub_types(self) -> list[Any]:
		"""サブタイプの実体を取得

		Returns:
			サブタイプの実体
		Note:
			@see new
		"""
		if not isinstance(self._hint, ScalarTypehint):
			raise Errors.Never(self._hint)

		return [PropertyInstantiator.new(hint) for hint in as_a(ScalarTypehint, self._hint).sub_types]

	@deprecated
	def GetOffset_ForDebug(self) -> int:
		"""プロパティーまでのアドレスのオフセットを取得(デバッグ用)

		Returns:
			アドレスのオフセット
		Note:
			XXX デバッグ用なので基本的に使用しないこと
		"""
		return 0

	def GetClass(self) -> CP[FieldClass]:
		"""Returns: CP[FieldClass]: プロパティーの型情報"""
		return self.__FieldClass

	def GetOwner[T](self, owner_type: type[T]) -> CP[T] | None:
		"""Returns: 所有者(型情報/プロパティー) | None"""
		return self.Owner.down(owner_type) if type(self.Owner.raw) is owner_type else None

	def GetOwnerChecked[T](self, owner_type: type[T]) -> CP[T]:
		"""Returns: 所有者(型情報/プロパティー)"""
		if self.Owner.raw.__class__ is not owner_type:
			raise Errors.IncompatibleConvertion(self.Owner.raw, owner_type)

		return self.Owner.down(owner_type)

	def GetOwnerStruct(self) -> CP[UStruct] | None:
		"""Returns: 所有者(構造体の型情報) | None"""
		return self.Owner.down(UStruct) if type(self.Owner.raw) is UStruct else None

	def GetOwnerClass(self) -> CP[UClass] | None:
		"""Returns: 所有者(クラスの型情報) | None"""
		return self.Owner.down(UClass) if type(self.Owner.raw) is UClass else None

	# XXX 未使用 @see Field.h FField def GetName(self) -> str: ...
	# XXX 未使用 @see Field.h FField def GetFullName(self) -> str: ...

	def GetPathName(self) -> str:
		"""str: DSN @python @see Field.h FField"""
		# XXX どの程度正しいか未確認
		return f'{self.Owner.on.GetPathName()}:{self.GetAuthoredName()}'

	# @deprecated エディターと実行ファイルで結果が異なるため使用はNG
	# def GetName(self) -> str: ...

	def GetAuthoredName(self) -> str:
		"""プロパティー名

		Returns:
			名前
		Note:
			```
			### GetNameとの相違点
			* 基本的に同じだが、GetAuthoredNameはビルドの種類に拘らず一定
			### GetNameCPPとの相違点
			* 確認する限り違いは特に無いようだが、GetNameCPPはdeprecatedのためこちらを使用
			### 構造体のプロパティー名に関して
			* BP上で定義した構造体のプロパティー名には競合回避用のハッシュ値が付与される
			* Pythonでは構造体のプロパティー名に一律付与
			* 書式: '{name}_{index}_{hash}'
			* 例: 'name_0_12345678901234567890123456789012'
			```
		"""
		if type(self.Owner.raw) is UStruct:
			return f'{self._name}_0_12345678901234567890123456789012'
		else:
			return self._name

	# @deprecated
	# def GetCPPType(self) -> str:
	# 	"""C++上の型名

	# 	Returns:
	# 		名前
	# 	Note:
	# 		```
	# 		* 一貫性が無く非常に扱いにくいのでデバッグ用途以外での使用はNG
	# 		### 一貫性について
	# 		* UE特有の接頭辞(F/U/Aなど)が、状況により付いたり付かなかったりする
	# 		* C言語特有の型修飾(*/&など)や、ジェネリックのサブタイプが付く
	# 		```
	# 	"""
	# 	return Symbolizer.to_symbol(self._hint)

	def HasAnyPropertyFlags(self, flags: PropertyFlags) -> bool:
		"""指定のプロパティーフラグを所有するか判定

		Args:
			flags: プロパティーフラグ
		Returns:
			True = 所有
		"""
		return (int(self._flags) & int(flags)) != 0

	def ContainerPtrToValuePtr[T](self, returned_type: type[T], entity_at: CP[void]) -> CP[T]:
		"""所有者のインスタンスのアドレスからプロパティーのアドレスを取得

		Args:
			returned_type: 返却型
			entity_at: 所有者のインスタンスの実体アドレス
		Returns:
			プロパティーの実体アドレス
		Note:
			```
			### 実体型のパターン
			* ポインター参照: UObjectの派生クラス (例: UObject*&)
			* 実体参照: その他の型 (例: Struct&/int&/str&/...)
			* ポインター: UObjectの派生クラス (例: UObject*)
			* 実体: その他の型 (例: Struct/int/str/...)
			```
		Examples:
			```python
			def prop_at(actor: CP[Actor], prop: CP[Property]) -> CP[void]:
				return prop.on.ContainerPtrToValuePtr(void, actor)
			```
		"""
		value = getattr(entity_at.raw, self._name)
		if isinstance(value, CRef) and isinstance(value.raw, CP):
			return value.raw
		elif isinstance(value, CRef):
			return value.addr
		elif isinstance(value, CP):
			return value
		else:
			return CP(value)

	def InitializeValue(self, prop_at: CP[void]) -> None:
		"""プロパティーの実体を初期化する(実質的なコンストラクター実行)

		Args:
			prop_at: プロパティーの実体アドレス
		"""
		prop_at.on.__init__()

	def CopyCompleteValue(self, prop_at: CP[void], value_at: CP[void]) -> None:
		"""プロパティーの値を更新

		Args:
			prop_at: プロパティーの実体アドレス
			value_at: 更新値の実体アドレス
		Note:
			Pythonでは実体を渡されると何もできないため実装は不要
		"""
		raise Errors.Never(self, prop_at, value_at)

	def DestroyValue(self, prop_at: CP[void]) -> None:
		"""プロパティーの実体をリリースする(実質的なデストラクター実行)

		Args:
			prop_at: プロパティーの実体アドレス
		"""
		if hasattr(prop_at.on, '__py_destroy__'):
			cast(Callable, getattr(prop_at.on, '__py_destroy__'))()

	# XXX エディター専用 @see Field.h FField def GetMetaDataMap(self) -> CPConst[dict[Name, str]]: ...
	# XXX 未使用 def SerializeItem(self, slot: StructuredArchive.Slot, entity_at: CP[void], defaults: CPConst[void] | None) -> None: ...


@Embed.alias('F', prefix=True)
class BoolProperty(Property):
	"""プロパティー情報(bool)"""


@Embed.alias('F', prefix=True)
class NumericProperty(Property):
	"""プロパティー情報(数値:基底)"""


@Embed.alias('F', prefix=True)
class Int8Property(NumericProperty): ...
@Embed.alias('F', prefix=True)
class ByteProperty(NumericProperty): ...
# XXX 未使用 class Int16Property(NumericProperty): ...
# XXX 未使用 class UInt16Property(NumericProperty): ...
@Embed.alias('F', prefix=True)
class IntProperty(NumericProperty): ...
@Embed.alias('F', prefix=True)
class UInt32Property(NumericProperty): ...
@Embed.alias('F', prefix=True)
class Int64Property(NumericProperty): ...
@Embed.alias('F', prefix=True)
class UInt64Property(NumericProperty): ...
@Embed.alias('F', prefix=True)
class FloatProperty(NumericProperty): ...
@Embed.alias('F', prefix=True)
class DoubleProperty(NumericProperty): ...


@Embed.alias('F', prefix=True)
class StrProperty(Property):
	"""プロパティー情報(文字列)"""


@Embed.alias('F', prefix=True)
class NameProperty(Property):
	"""プロパティー情報(Name)"""


@Embed.alias('F', prefix=True)
class ArrayProperty(Property):
	"""プロパティー情報(リスト)"""

	Inner: CP[Property]

	def __init__(self, owner: CP[UStruct | Property], hint: Typehint, name: str) -> None:
		"""インスタンスを生成

		Args:
			owner: 所有者の型・プロパティー情報
			hint: プロパティーのタイプヒント @python
			name: プロパティー名 @python
		"""
		super().__init__(owner, hint, name)
		actual_hint = as_a(ScalarTypehint, hint)
		self.Inner = CP(FieldRangeIterator.resolve_prop(CP(self), actual_hint.sub_types[0], 'Inner'))


@Embed.alias('F', prefix=True)
class MapProperty(Property):
	"""プロパティー情報(連想配列)"""

	KeyProp: CP[Property]
	ValueProp: CP[Property]

	def __init__(self, owner: CP[UStruct | Property], hint: Typehint, name: str) -> None:
		"""インスタンスを生成

		Args:
			owner: 所有者の型・プロパティー情報
			hint: プロパティーのタイプヒント @python
			name: プロパティー名 @python
		"""
		super().__init__(owner, hint, name)
		actual_hint = as_a(ScalarTypehint, hint)
		self.KeyProp = CP(FieldRangeIterator.resolve_prop(CP(self), actual_hint.sub_types[0], 'Key'))
		self.ValueProp = CP(FieldRangeIterator.resolve_prop(CP(self), actual_hint.sub_types[1], 'Value'))


@Embed.alias('F', prefix=True)
class StructProperty(Property):
	"""プロパティー情報(構造体)"""

	Struct: CP[UStruct]

	def __init__(self, owner: CP[UStruct | Property], hint: Typehint, name: str) -> None:
		"""インスタンスを生成

		Args:
			owner: 所有者の型・プロパティー情報
			hint: プロパティーのタイプヒント @python
			name: プロパティー名 @python
		"""
		super().__init__(owner, hint, name)
		actual_hint = as_a(ClassTypehint, hint)
		self.Struct = cast(type[GenStruct], actual_hint.origin).StaticStruct()

	# XXX 未使用 def FindInnerPropertyInstance(self, name: Name | str, entity_at: CP[void], out_prop: CRef[CP[void]], out_data: CRef[CP[void]]) -> bool: ...


@Embed.alias('F', prefix=True)
class ObjectProperty(Property):
	"""プロパティー情報(オブジェクト)"""

	PropertyClass: CP[UClass]

	def __init__(self, owner: CP[UStruct | Property], hint: Typehint, name: str) -> None:
		"""インスタンスを生成

		Args:
			owner: 所有者の型・プロパティー情報
			hint: プロパティーのタイプヒント @python
			name: プロパティー名 @python
		"""
		super().__init__(owner, hint, name)
		# ### 期待値 @see _resolve_prop
		# 1. CP[AnyClass]
		# 2. CRef[CP[AnyClass]] ※出力用の引数のみ
		actual_hint = as_a(ClassTypehint, hint)
		pure_hint = as_a(ClassTypehint, actual_hint.sub_types[0]) if actual_hint.origin is CRef else actual_hint
		actual_origin = cast(type[UObject], pure_hint.sub_types[0].raw) 
		self.PropertyClass = actual_origin.StaticClass()

	def GetObjectPropertyValue_InContainer(self, entity_at: Annotated[CP[void], Embed.immutable]) -> CP[void]:
		"""所有者のインスタンス/要素のアドレスからプロパティーのアドレスを取得

		Args:
			entity_at: 所有者のインスタンス/要素の実体アドレス @immutable
		Returns:
			プロパティーの実体アドレス
		Note:
			```
			* C++では返却するアドレスがContainerPtrToValuePtrとは異なる
			* ContainerPtrToValuePtr: アドレス変数の先頭アドレス
			* GetObjectPropertyValue_InContainer: UObjectの先頭アドレス
			```
		Exapmles:
		```python
			# オブジェクトの場合
			value_at = CastFieldChecked(ObjectProperty, prop).on.GetObjectPropertyValue_InContainer(owner_obj_at)

			# オブジェクト配列の場合
			array_prop = CastFieldChecked(ArrayProperty, prop)
			in_obj_prop = CastFieldChecked(ObjectProperty, array_prop.on.Inner)
			array_at = array_prop.on.ContainerPtrToValuePtr(void, owner_obj_at)
			array_helper = ScriptArrayHelper(array_prop, array_at)
			for i in range(array_helper.Num()):
				raw_at = array_helper.GetRawPtr(i)
				value_at = in_obj_prop.on.GetObjectPropertyValue_InContainer(raw_at)
		```
		"""
		# XXX 配列の場合はGetRawPtrによって既に実体へ参照が移動しているため何もせずに返却 @python
		if isinstance(self.Owner.raw, ArrayProperty):
			return entity_at
		else:
			return self.ContainerPtrToValuePtr(void, entity_at)

	def GetObjectPropertyValue(self, entity_at: Annotated[CP[void], Embed.immutable]) -> CP[void]:
		"""連想配列の要素のアドレスからプロパティーのアドレスを取得

		Args:
			entity_at: 要素の実体アドレス @immutable
		Returns:
			プロパティーの実体アドレス
		Note:
			```
			* XXX このメソッドは連想配列の要素専用
			* XXX 何故このような一貫性の無い実装になっているかは不明
			```
		Exapmles:
		```python
			# オブジェクトの連想配列の場合
			map_prop = CastFieldChecked(MapProperty, prop)
			in_obj_prop = CastFieldChecked(ObjectProperty, map_prop.on.ValueProp)
			map_at = map_prop.on.ContainerPtrToValuePtr(void, owner_obj_at)
			map_helper = ScriptMapHelper(map_prop, map_at)
			for i in range(map_helper.Num()):
				raw_at = map_helper.GetValuePtr(i)
				value_at = in_obj_prop.on.GetObjectPropertyValue(raw_at)
		```
		"""
		# XXX 連想配列の場合はGetValuePtrによって既に実体へ参照が移動しているため何もせずに返却 @python
		if not isinstance(self.Owner.raw, MapProperty):
			raise Errors.Never(self.Owner.raw)

		return entity_at


@Embed.alias('F', prefix=True)
class ClassProperty(ObjectProperty):
	"""プロパティー情報(クラス)"""
	...


@Embed.alias('F', prefix=True)
class EnumProperty(Property):
	"""プロパティー情報(Enum) @see EnumProperty.h"""

	def GetEnum(self) -> CP[UEnum]:
		"""Returns: Enumの型情報"""
		return StaticEnum(self._hint.origin)


@Embed.alias('F', prefix=True)
class TextProperty(Property):
	"""プロパティー情報(Text) @see TextProperty.h"""


@Embed.alias('F', prefix=True)
class ScriptArrayHelper:
	"""リスト操作ヘルパー"""

	_prop: CP[ArrayProperty]
	_entity: list[Any]

	def __init__(self, prop: CP[ArrayProperty], entity_at: CP[void]) -> None:
		"""インスタンスを生成
	
		Args:
			prop: プロパティー情報
			entity_at: 実体アドレス
		"""
		# @python
		self._prop = prop
		self._entity = cast(list[Any], entity_at.raw)

	def Num(self) -> int:
		"""int: 要素数"""
		return len(self._entity)

	def GetRawPtr(self, index: int) -> CP[void]:
		"""指定インデックスの要素のアドレスを取得

		Args:
			index: インデックス
		Returns:
			要素のアドレス
		"""
		value = self._entity[index]
		return value if type(value) is CP else CP(value)

	def AddValue(self) -> int:
		"""要素を追加

		Returns:
			追加したインデックス
		"""
		value = self._prop.on.new_sub_types()[0]
		self._entity.append(value)
		return len(self._entity) - 1

	def RemoveValues(self, index: int, count: int = 1) -> None:
		"""要素を削除

		Args:
			index: 削除開始インデックス
			count: 削除数 (default = 1)
		"""
		for _ in range(count):
			del self._entity[index]

	def EmptyValues(self) -> None:
		"""要素を全て削除"""
		self._entity.clear()


@Embed.alias('F', prefix=True)
class ScriptMapHelper:
	"""連想配列操作ヘルパー

	Note:
		```
		### 注意点
		* 状態を更新するとRehashによりインデックスは再計算される
		* 内部インデックスは不連続で歯抜けになるため、必ず論理インデックスから内部インデックスへの変換が必要
		### インデックスについて
		* 内部インデックス: 確保領域におけるインデックス
		* 論理インデックス: 連続的なインデックス(通常のインデックス)
		```
	"""

	_prop: CP[MapProperty]
	_entity: dict[Any, Any]

	def __init__(self, prop: CP[MapProperty], entity_at: CP[void]) -> None:
		"""インスタンスを生成
	
		Args:
			prop: プロパティー情報
			entity_at: 実体アドレス
		"""
		# @python
		self._prop = prop
		self._entity = cast(dict[Any, Any], entity_at.raw)

	def Num(self) -> int:
		"""int: 有効な要素数"""
		return len(self._entity)

	def GetMaxIndex(self) -> int:
		"""int: 確保した領域の要素数"""
		return len(self._entity)

	def IsValidIndex(self, internal_index: int) -> int:
		"""有効なインデックスか判定

		Args:
			internal_index: 内部インデックス
		Returns:
			True = 有効
		"""
		return internal_index >= 0 and internal_index < self.GetMaxIndex()

	def GetKeyPtr(self, internal_index: int) -> CP[void]:
		"""指定インデックスのアドレスを取得(キー)

		Args:
			internal_index: 内部インデックス
		Returns:
			アドレス(キー)
		"""
		key = list(self._entity.keys())[internal_index]
		return key if type(key) is CP else CP(key)

	def GetValuePtr(self, internal_index: int) -> CP[void]:
		"""指定インデックスのアドレスを取得(値)

		Args:
			internal_index: 内部インデックス
		Returns:
			アドレス(値)
		"""
		value = list(self._entity.values())[internal_index]
		return value if type(value) is CP else CP(value)

	def FindInternalIndex(self, logical_index: int) -> int:
		"""インデックス変換(論理 -> 内部)

		Args:
			logical_index: 論理インデックス
		Returns:
			内部インデックス
		Note:
			Pythonでは考慮不要なのでそのまま返却
		"""
		return logical_index

	def FindLogicalIndex(self, internal_index: int) -> int:
		"""インデックス変換(内部 -> 論理)

		Args:
			internal_index: 内部インデックス
		Returns:
			論理インデックス
		Note:
			Pythonでは考慮不要なのでそのまま返却
		"""
		return internal_index
	
	def FindMapIndexWithKey(self, key_at: CP[void]) -> int:
		"""指定のキーが一致する内部インデックスを取得

		Args:
			key_at: キーのアドレス
		Returns:
			内部インデックス
		"""
		for i, key in enumerate(self._entity.keys()):
			if key_at.raw == key:
				return i

		raise Errors.Never(key_at)

	def FindOrAdd(self, key_at: CP[void]) -> CP[void]:
		"""指定のキーが一致する要素を検索し、存在しなければ追加

		Args:
			key_at: キーのアドレス
		Returns:
			値のアドレス
		"""
		elems = self._prop.on.new_sub_types()
		value = elems[1]
		self._entity[key_at.raw] = value
		self.Rehash()
		return CP(value)

	def EmptyValues(self) -> None:
		"""要素を全て削除"""
		self._entity.clear()

	@deprecated
	def Rehash(self) -> None:
		"""エントリーのハッシュを再構築 Note: FindOrAddを推奨"""
		...
