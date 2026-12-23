from types import MethodType
from typing import Annotated, ClassVar

from tranp.app.compatible.cpp.cvar import CP, CSP
from tranp.app.compatible.python.embed import Embed
from UE5.Core.Misc.App import App
from UE5.CoreUObject.Templates.Casts import Cast
from UE5.CoreUObject.UObject.Object import SoftObjectPath, SoftObjectPtr, UClass, UFunction, UObject, UStruct

from compatible.lang.error import Errors
from compatible.lang.ood import OOD
from FDev.Main.Const.FDevConst import FDevConst
from FDev.Main.Const.PackageConst import PackageConst
from FDev.Main.Const.ProjectConst import ProjectConst
from FDev.Main.Core.Lang.Convertion import safe_addr
from FDev.Main.Core.Lang.DSN.DSN import DSN


class ClassDSN:
	"""クラス(構造体・クラス・関数)のDSNを管理

	Note:
		```
		### 書式
		* '{module_path or asset_path}#{type_name}.{method_name}'
		### 例
		* Python: 'App.Main.App.Actor.MyActor#MyActor.func'
		* C++: '/Script/MyProject#MyActor.func'
		* BP: '/Game/actor#BPActor.func'
		### プロジェクト名の補完ルール
		* 'App.Main': '{ProjectName}'
		* 'App.Editor': '{ProjectName}Editor'
		* 'UMG': 'UMG'
		```
	"""

	__FromDSNs: ClassVar[dict[str, 'CSP[ClassDSN]']] = {}
	__FromUTypes: ClassVar[dict[CP[UStruct], 'CSP[ClassDSN]']] = {}
	__FromModulePaths: ClassVar[dict[str, 'CSP[ClassDSN]']] = {}
	__HashToUTypes: ClassVar[dict[int, CP[UStruct]]] = {}

	dsn: str
	__hash: int

	def __init__(self, dsn: str) -> None:
		"""インスタンスを初期化

		Args:
			dsn: DSN
		"""
		self.dsn = dsn
		self.__hash = hash(dsn)

	@Embed.pure
	@Embed.alias(OOD.ToString.__name__)
	def __repr__(self) -> str:
		"""Returns: シリアライズ表現"""
		return '<ClassDSN: \"{dsn}\">'.format(dsn=self.dsn)

	# region ファクトリー

	@classmethod
	def from_dsn(cls, dsn: str) -> Annotated['ClassDSN', Embed.immutable]:
		"""Args: dsn: DSN Returns: インスタンス @immutable"""
		if dsn not in ClassDSN.__FromDSNs:
			ClassDSN.__FromDSNs[dsn] = CSP.new(cls(dsn))

		return ClassDSN.__FromDSNs[dsn].raw

	@classmethod
	@Embed.python
	def from_type(cls, utype: CP[UStruct]) -> Annotated['ClassDSN', Embed.immutable]:
		"""Args: utype: 型情報 Returns: インスタンス @immutable"""
		if utype not in cls.__FromUTypes:
			_, type_name = ClassDSN.break_path_name(utype.on.GetPathName())
			if Cast(UFunction, utype):
				cls.__FromUTypes[utype] = CSP.new(cls(cls.joined(utype.on.origin.__module__, type_name, utype.on.GetName())))
			else:
				cls.__FromUTypes[utype] = CSP.new(cls(cls.joined(utype.on.origin.__module__, type_name)))

		return cls.__FromUTypes[utype].raw

	@classmethod
	@Embed.alias(from_type.__name__)
	def from_type_cpp(cls, utype: CP[UStruct]) -> Annotated['ClassDSN', Embed.immutable]:
		"""Args: utype: 型情報 Returns: インスタンス @immutable"""
		if utype not in cls.__FromUTypes:
			asset_path, type_name = ClassDSN.break_path_name(utype.on.GetPathName())
			if Cast(UFunction, utype):
				cls.__FromUTypes[utype] = CSP.new(cls(cls.joined(asset_path, type_name, utype.on.GetName())))
			else:
				cls.__FromUTypes[utype] = CSP.new(cls(cls.joined(asset_path, type_name)))

		return cls.__FromUTypes[utype].raw

	@classmethod
	def from_module_path(cls, module_path: str) -> Annotated['ClassDSN', Embed.immutable]:
		"""Args: module_path: モジュールパス Returns: インスタンス @immutable"""
		if module_path not in cls.__FromModulePaths:
			cls.__FromModulePaths[module_path] = CSP.new(cls(cls.joined(DSN.pad_right(module_path, 1), DSN.last(module_path))))

		return cls.__FromModulePaths[module_path].raw

	# endregion
	# region ファクトリー/Python専用

	@classmethod
	@Embed.python
	def type_of(cls, obj_type: type[UObject]) -> 'ClassDSN':
		"""Args: obj_type: 型 Returns: インスタンス Note: @python"""
		return cls.from_type(obj_type.StaticClass())

	@classmethod
	@Embed.python
	def method_of(cls, obj_type: type[UObject], method: MethodType) -> 'ClassDSN':
		"""Args: ufunc: 関数の型情報 Returns: インスタンス Note: @python"""
		ufunc = safe_addr(obj_type.StaticClass().on.FindFunctionByName(method.__name__))
		_, type_name = ClassDSN.break_path_name(ufunc.on.GetPathName())
		return cls(cls.joined(ufunc.on.origin.__module__, type_name, ufunc.on.GetName()))

	@classmethod
	@Embed.python
	def from_asset_src(cls, asset_src: str) -> 'ClassDSN':
		"""Args: asset_src: アセット相対パス(プロジェクト用) Returns: インスタンス Note: @python"""
		dir_path = DSN.pad_right(asset_src, 1, '/')
		asset_path = DSN.joined(PackageConst.Game, dir_path, '/')
		type_name = DSN.last(asset_src, '/')
		return cls(cls.joined(asset_path, type_name))

	@classmethod
	@Embed.python
	def from_asset_path(cls, asset_path: str) -> 'ClassDSN':
		"""Args: asset_src: アセットパス(外部モジュール用) Returns: インスタンス Note: @python"""
		asset_path_ = DSN.pad_right(asset_path, 1, '/')
		type_name = DSN.last(asset_path, '/')
		return cls(cls.joined(asset_path_, type_name))

	# endregion
	# region タイプ解決

	@Embed.pure
	@Embed.python
	def resolve_type(self) -> CP[UStruct]:
		"""Returns: 型情報 Note: XXX DSNと直接関連がない機能だが、分けるのも無駄手間なため一旦この実装とする"""
		if self.__hash not in ClassDSN.__HashToUTypes:
			module_path = self.dsn.split('#')[0]
			asset_path, type_name, method_name = ClassDSN.break_dsn(self.dsn)
			resolver = SoftObjectPtr[UStruct](SoftObjectPath(self.build_ue_class_path(asset_path, type_name, method_name)))
			utype = resolver.LoadSynchronous(module_path, type_name, method_name)
			if not utype:
				raise Errors.NotFound(ClassDSN.resolve_type, self)

			ClassDSN.__HashToUTypes[self.__hash] = utype

		return ClassDSN.__HashToUTypes[self.__hash]

	@Embed.pure
	@Embed.alias(resolve_type.__name__)
	def resolve_type_cpp(self) -> CP[UStruct]:
		"""@see resolve_type"""
		if self.__hash not in ClassDSN.__HashToUTypes:
			asset_path, type_name, method_name = ClassDSN.break_dsn(self.dsn)
			resolver = SoftObjectPtr[UStruct](SoftObjectPath(ClassDSN.build_ue_class_path(asset_path, type_name, method_name)))
			utype = resolver.LoadSynchronous()
			if not utype:
				raise Errors.NotFound(ClassDSN.resolve_type, self)

			ClassDSN.__HashToUTypes[self.__hash] = utype

		return ClassDSN.__HashToUTypes[self.__hash]

	@Embed.pure
	def resolve_class(self) -> CP[UClass]:
		"""Returns: クラスの型情報 Note: @see resolve_type"""
		return self.resolve_type().as_a(UClass)

	# endregion
	# region DSN操作

	@classmethod
	def break_dsn(cls, dsn: str) -> tuple[str, str, str]:
		"""Args: dsn: DSN Returns: (アセットパス, 型名, メソッド名)"""
		begin_type = dsn.find('#')
		begin_method = dsn.find('.', begin_type + 1)
		asset_path = dsn[:begin_type]
		type_name = dsn[begin_type + 1:begin_method] if begin_method > 0 else dsn[begin_type + 1:]
		method_name = dsn[begin_method + 1:] if begin_method > 0 else ''
		if asset_path.startswith('/'):
			return asset_path, type_name, method_name
		elif asset_path.startswith(ProjectConst.AppMain):
			return DSN.joined(PackageConst.Script, App.GetProjectName(), '/'), type_name, method_name
		elif asset_path.startswith(ProjectConst.AppRoot):
			return DSN.joined(PackageConst.Script, DSN.joined(App.GetProjectName(), DSN.pick(asset_path, 1), ''), '/'), type_name, method_name
		elif asset_path.startswith(FDevConst.FDevMain):
			return DSN.joined(PackageConst.Script, FDevConst.FDevMain, '/'), type_name, method_name
		elif asset_path.startswith(FDevConst.FDevRoot):
			return DSN.joined(PackageConst.Script, DSN.joined(FDevConst.FDevRoot, DSN.pick(asset_path, 1), ''), '/'), type_name, method_name
		else:
			return DSN.joined(PackageConst.Script, DSN.pick(asset_path, 1), '/'), type_name, method_name

	@classmethod
	def break_path_name(cls, path_name: str) -> tuple[str, str]:
		"""Args: path_name: 型情報のDSN Returns: (アセットパス, 型名)"""
		if path_name.startswith(PackageConst.Script):
			begin_project = path_name.rfind('/')
			begin_type = path_name.find('.', begin_project)
			begin_method = path_name.find(':', begin_type)
			if begin_method > 0:
				return path_name[:begin_type], path_name[begin_type + 1:begin_method]
			else:
				return path_name[:begin_type], path_name[begin_type + 1:]
		else:
			begin_type = path_name.rfind('/')
			end_type = path_name.find('.', begin_type)
			return path_name[:begin_type], path_name[begin_type + 1:end_type]

	@classmethod
	def joined(cls, module_path: str, type_name: str, method_name: str = '') -> str:
		"""各要素を結合してDSNを生成

		Args:
			module_path: モジュールパス
			type_name: 型の名前
			method_name: メソッド名 (default = '')
		Returns:
			DSN
		"""
		if len(method_name) > 0:
			return '{module}#{type}.{method}'.format(module=module_path, type=type_name, method=method_name)
		else:
			return '{module}#{type}'.format(module=module_path, type=type_name)

	@classmethod
	def build_ue_class_path(cls, asset_path: str, type_name: str, method_name: str) -> str:
		"""クラスのアセットパスを生成

		Args:
			asset_path: アセットパス
			type_name: 型の名前
			method_name: メソッド名 (default = '')
		Returns:
			クラスのアセットパス
		"""
		if asset_path.startswith(FDevConst.FDevScript):
			if len(method_name) > 0:
				return "Class '{asset}.{fdev}{type}:{method}'".format(asset=asset_path, fdev=FDevConst.FDevRoot, type=type_name, method=method_name)
			else:
				return "Class '{asset}.{fdev}{type}'".format(asset=asset_path, fdev=FDevConst.FDevRoot, type=type_name)
		elif asset_path.startswith(PackageConst.Script):
			if len(method_name) > 0:
				return "Class '{asset}.{type}:{method}'".format(asset=asset_path, type=type_name, method=method_name)
			else:
				return "Class '{asset}.{type}'".format(asset=asset_path, type=type_name)
		else:
			if len(method_name) > 0:
				return "Class '{asset}/{type}_C:{method}'".format(asset=asset_path, type=DSN.joined(type_name, type_name), method=method_name)
			else:
				return "Class '{asset}/{type}_C'".format(asset=asset_path, type=DSN.joined(type_name, type_name))

	# endregion
