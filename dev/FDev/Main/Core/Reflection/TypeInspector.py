from typing import Annotated

from tranp.app.compatible.cpp.classes import double, int64, uint8
from tranp.app.compatible.cpp.convertion import sizeof
from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from UE5.Core.Misc.App import App
from UE5.Core.UObject.NameTypes import Name, Text
from UE5.CoreUObject.Templates.Casts import Cast
from UE5.CoreUObject.UObject.Object import ClassCastFlags, ClassFlags_, FindPackage, Package, PropertyFlags_, UClass, UFunction, UStruct, to_obj_trait
from UE5.CoreUObject.UObject.UnrealType import FieldIterationFlags, FieldRange, Property

from FDev.Main.Const.FDevConst import FDevConst
from FDev.Main.Const.PackageConst import PackageConst
from FDev.Main.Const.ProjectConst import ProjectConst
from FDev.Main.Const.TypeConst import Classifications, Scalars
from FDev.Main.Core.Lang.DSN.DSN import DSN


class TypeInspector:
	"""型情報ヘルパー"""

	@classmethod
	def method_names(cls, uclass: CP[UClass]) -> list[str]:
		"""クラスの型情報からメソッド名リストを取得

		Args:
			uclass: クラスの型情報
		Returns:
			メソッド名リスト
		Note:
			並び順は不定である点に注意
		"""
		return [ufunc.on.GetName() for ufunc in cls.methods(uclass)]

	@classmethod
	def methods(cls, uclass: CP[UClass]) -> list[CP[UFunction]]:
		"""クラスの型情報からメソッドリストを取得

		Args:
			uclass: クラスの型情報
		Returns:
			メソッドリスト
		Note:
			並び順は不定である点に注意
		"""
		methods: list[CP[UFunction]] = []
		for in_uclass in cls.viewing_classes(uclass):
			methods.extend([ufunc for ufunc in FieldRange(UFunction, in_uclass, FieldIterationFlags.None_) if cls.allow_method(ufunc)])

		return methods

	@classmethod
	def props(cls, utype: CP[UStruct]) -> list[tuple[str, CP[Property]]]:
		"""型情報からプロパティー情報一覧を生成

		Args:
			utype: 型情報
		Returns:
			プロパティー情報一覧
		"""
		if Cast(UClass, utype):
			uclass = utype.down(UClass)
			props: list[tuple[str, CP[Property]]] = []
			for in_uclass in cls.viewing_classes(uclass):
				for prop in FieldRange(Property, in_uclass, FieldIterationFlags.None_):
					if cls.allow_prop_with_uclass(prop):
						props.append((prop.on.GetAuthoredName(), prop))

			return props
		elif Cast(UFunction, utype):
			return [(prop.on.GetAuthoredName(), prop) for prop in FieldRange(Property, utype, FieldIterationFlags.None_) if cls.allow_prop_with_ufunc(prop)]
		else:
			return [(prop.on.GetAuthoredName(), prop) for prop in FieldRange(Property, utype, FieldIterationFlags.None_) if cls.allow_prop_with_utype(prop)]

	@classmethod
	def viewing_classes(cls, uclass: CP[UClass]) -> list[CP[UClass]]:
		"""クラスチェーンを辿って参照可能なクラスリストを抽出

		Args:
			uclass: クラスの型情報
		Returns:
			クラスリスト
		Note:
			```
			### クラスの参照境界に関して
			* C++: プロジェクトの定数で設定したパッケージのみ対象
			* BP: 全て対象
			```
		"""
		boundary_packages = Embed.static(cls.viewing_classes).decl(lambda: cls.boundary_packages())
		chain: list[CP[UClass]] = []
		cursor = uclass
		while cursor:
			package = to_obj_trait(cursor).on.GetPackage()
			is_native = cursor.on.HasAnyClassFlags(ClassFlags_.CLASS_Native)
			in_boundary = package in boundary_packages
			if is_native and not in_boundary:
				break

			chain.append(cursor)
			cursor = cursor.on.GetSuperClass()

		return chain

	@classmethod
	def boundary_packages(cls) -> list[CP[Package]]:
		"""Returns: 境界パッケージリスト"""
		boundaries = [
			DSN.joined(PackageConst.Script, App.GetProjectName(), delimiter='/'),
			DSN.joined(PackageConst.Script, FDevConst.FDevRoot, delimiter='/'),
		]
		return [FindPackage(None, package_path.encode()) for package_path in boundaries]

	@classmethod
	def allow_method(cls, ufunc: CP[UFunction]) -> bool:
		"""Args: ufunc: 関数の型情報 Returns: True = 出力"""
		return not ufunc.on.GetName().startswith('__')

	@classmethod
	def allow_prop_with_utype(cls, prop: CP[Property]) -> bool:
		"""Args: prop: 構造体のプロパティー情報 Returns: True = 出力"""
		return not prop.on.GetAuthoredName().startswith('__')

	@classmethod
	def allow_prop_with_uclass(cls, prop: CP[Property]) -> bool:
		"""Args: prop: クラスのプロパティー情報 Returns: True = 出力

		Note:
			```
			* クラスに関してはパッケージでプロパティーの抽出を行うため、プロパティーフラグの考慮は基本的に不要
			### 要注意プロパティーフラグ
			* UE側で暗黙的に生成されるプロパティー (CPF_BlueprintVisible無し)
			* ローカル変数のプロパティー (CPF_Edit | CPF_BlueprintVisible)
			```
		"""
		return not prop.on.GetAuthoredName().startswith('__')

	@classmethod
	def allow_prop_with_ufunc(cls, prop: CP[Property]) -> bool:
		"""Args: prop: 関数のプロパティー情報 Returns: True = 出力"""
		allow_flags = PropertyFlags_.CPF_Parm | PropertyFlags_.CPF_ReturnParm | PropertyFlags_.CPF_OutParm
		return prop.on.HasAnyPropertyFlags(PropertyFlags_.CPF_Parm) and prop.on.HasAnyPropertyFlags(allow_flags)

	@classmethod
	def is_prop_param(cls, prop: CP[Property]) -> bool:
		"""Args: prop: 関数のプロパティー情報 Returns: True = 引数

		Note:
			```
			### プロパティーフラグの組み合わせ
			* 引数(C++): CPF_Parm | CPF_NoDestructor
			* 引数(BP): CPF_BlueprintVisible | CPF_BlueprintReadOnly | CPF_Parm | CPF_OutParm | CPF_ReferenceParm
			* ローカル変数: CPF_Edit | CPF_BlueprintVisible
			```
		"""
		return prop.on.HasAnyPropertyFlags(PropertyFlags_.CPF_Parm) and not prop.on.HasAnyPropertyFlags(PropertyFlags_.CPF_OutParm | PropertyFlags_.CPF_ReturnParm)

	@classmethod
	def is_prop_return(cls, prop: CP[Property]) -> bool:
		"""Args: prop: 関数のプロパティー情報 Returns: True = 戻り値

		Note:
			```
			### プロパティーフラグの組み合わせ
			* 戻り値(C++): CPF_Parm | CPF_OutParm | CPF_ReturnParm | CPF_NoDestructor
			* 戻り値(BP): CPF_Parm | CPF_OutParm
			```
		"""
		return not prop.on.HasAnyPropertyFlags(PropertyFlags_.CPF_BlueprintVisible) and prop.on.HasAnyPropertyFlags(PropertyFlags_.CPF_ReturnParm | PropertyFlags_.CPF_OutParm)

	@classmethod
	def prop_to_classfication(cls, prop: CP[Property]) -> Classifications:
		"""プロパティー情報から型の種別に変換

		Args:
			prop: プロパティー情報
		Returns:
			型の種別
		"""
		flags = prop.on.GetClass().on.GetCastFlags()
		if (flags & ClassCastFlags.CASTCLASS_FStructProperty) != 0:
			return Classifications.Struct
		elif (flags & ClassCastFlags.CASTCLASS_FObjectProperty) != 0:
			return Classifications.Object
		elif (flags & ClassCastFlags.CASTCLASS_FClassProperty) != 0:
			return Classifications.TypeVar
		elif (flags & ClassCastFlags.CASTCLASS_FArrayProperty) != 0:
			return Classifications.Array
		elif (flags & ClassCastFlags.CASTCLASS_FMapProperty) != 0:
			return Classifications.Map
		else:
			return Classifications.Scalar

	@classmethod
	def type_to_classfication(cls, utype: CP[UStruct]) -> Classifications:
		"""型情報から型の種別に変換

		Args:
			utype: 型情報
		Returns:
			型の種別
		"""
		if Cast(UFunction, utype):
			return Classifications.Function
		elif Cast(UClass, utype):
			return Classifications.Object
		else:
			return Classifications.Struct

	@classmethod
	def prop_to_scalar(cls, prop: CP[Property]) -> Scalars:
		"""プロパティー情報から値型の種別に変換

		Args:
			prop: プロパティー情報
		Returns:
			値型の種別
		"""
		flags = prop.on.GetClass().on.GetCastFlags()
		if (flags & ClassCastFlags.CASTCLASS_FBoolProperty) != 0:
			return Scalars.Boolean
		elif (flags & ClassCastFlags.CASTCLASS_FIntProperty) != 0:
			return Scalars.Integer
		elif (flags & ClassCastFlags.CASTCLASS_FUInt32Property) != 0:
			return Scalars.Integer
		elif (flags & ClassCastFlags.CASTCLASS_FFloatProperty) != 0:
			return Scalars.Float
		elif (flags & ClassCastFlags.CASTCLASS_FDoubleProperty) != 0:
			return Scalars.Double
		elif (flags & ClassCastFlags.CASTCLASS_FStrProperty) != 0:
			return Scalars.String
		elif (flags & ClassCastFlags.CASTCLASS_FInt64Property) != 0:
			return Scalars.Int64
		elif (flags & ClassCastFlags.CASTCLASS_FUInt64Property) != 0:
			return Scalars.Int64
		elif (flags & ClassCastFlags.CASTCLASS_FEnumProperty) != 0:
			return Scalars.Byte
		elif (flags & ClassCastFlags.CASTCLASS_FByteProperty) != 0:
			return Scalars.Byte
		elif (flags & ClassCastFlags.CASTCLASS_FInt8Property) != 0:
			return Scalars.Byte
		elif (flags & ClassCastFlags.CASTCLASS_FNameProperty) != 0:
			return Scalars.Name
		elif (flags & ClassCastFlags.CASTCLASS_FTextProperty) != 0:
			return Scalars.Text
		else:
			return Scalars.NoScalar

	@classmethod
	def to_definition_name_for_struct_prop(cls, name: str) -> str:
		"""定義上のプロパティー名に変換(構造体のプロパティー専用)

		Args:
			name: プロパティー名
		Returns:
			変換後の名前
		Note:
			BP上で定義した構造体のプロパティー名には競合回避用のハッシュ値が付与される @see FProperty.GetName
		"""
		if len(name) < 32 + 3:
			return name

		elems = name.split('_')
		if len(elems) < 3:
			return name

		elems.pop()
		elems.pop()
		return '_'.join(elems)

	@classmethod
	def to_classification_name(cls, classification: Classifications) -> Annotated[str, Embed.immutable]:
		"""型の種別の名前に変換

		Args:
			classification: 型の種別
		Returns:
			名前 @immutable
		"""
		classification_to_names = Embed.static(cls.to_classification_name).decl(lambda: {
			Classifications.Scalar: Classifications.Scalar.name,
			Classifications.Array: Classifications.Array.name,
			Classifications.Map: Classifications.Map.name,
			Classifications.Struct: Classifications.Struct.name,
			Classifications.Object: Classifications.Object.name,
			Classifications.Function: Classifications.Function.name,
			Classifications.TypeVar: Classifications.TypeVar.name,
		})
		return classification_to_names[classification]

	@classmethod
	def to_scalar_name(cls, scalar: Scalars) -> Annotated[str, Embed.immutable]:
		"""値型の種別の名前に変換

		Args:
			scalar: 値型の種別
		Returns:
			名前 @immutable
		"""
		scalar_to_names = Embed.static(cls.to_scalar_name).decl(lambda: {
			Scalars.Boolean: bool.__name__,
			Scalars.Byte: uint8.__name__,
			Scalars.Integer: int.__name__,
			Scalars.Int64: int64.__name__,
			Scalars.Float: float.__name__,
			Scalars.Double: double.__name__,
			Scalars.String: str.__name__,
			Scalars.Name: Name.__name__,
			Scalars.Text: Text.__name__,
		})
		return scalar_to_names[scalar]

	@classmethod
	def size_of_type(cls, utype: CP[UStruct]) -> int:
		"""型のサイズを取得

		Args:
			utype: 型情報
		Returns:
			型のサイズ
		"""
		return utype.on.GetStructureSize()

	@classmethod
	def size_of_collection(cls, classification: Classifications) -> int:
		"""コレクション型のサイズを取得

		Args:
			classification: 型の種別
		Returns:
			型のサイズ
		Note:
			```
			TArray: 16
			TMap: 80
			```
		"""
		if classification == Classifications.Array:
			return sizeof(list[int])
		else:
			return sizeof(dict[str, int])

	@classmethod
	def size_of_scalar(cls, scalar: Scalars) -> int:
		"""値型のサイズを取得

		Args:
			scalar: 値型の種別
		Returns:
			型のサイズ
		Note:
			```
			FString: 16
			FName: 12
			FText: 16
			FVector: 24
			FVector2f: 8
			FIntVector: 12
			FIntVector2: 8
			FRotator: 24
			FTransform: 96
			FQuat: 32
			```
		"""
		scalar_to_sizes = Embed.static(cls.size_of_scalar).decl(lambda: {
			Scalars.NoScalar: 0,
			Scalars.Boolean: sizeof(uint8),
			Scalars.Byte: sizeof(uint8),
			Scalars.Integer: sizeof(int),
			Scalars.Int64: sizeof(int64),
			Scalars.Float: sizeof(float),
			Scalars.Double: sizeof(double),
			Scalars.String: sizeof(str),
			Scalars.Name: sizeof(Name),
			Scalars.Text: sizeof(Text),
		})
		return scalar_to_sizes[scalar]
