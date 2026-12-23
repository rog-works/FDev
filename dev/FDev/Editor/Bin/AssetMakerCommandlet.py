from enum import Enum
from typing import override

from tranp.app.compatible.cpp.cvar import CP
from tranp.app.compatible.python.embed import Embed
from tranp.app.lang.annotation import duck_typed
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS, UFUNCTION
from UE5.Engine.Commandlets.Commandlet import Commandlet

from compatible.lang.error import CoreError
from FDev.Editor.Asset.AssetMakerFactory import AssetMakerFactory
from FDev.Main.Core.Lang.DI.Locator import InjectionProtocol, Locator
from FDev.Main.Core.Logs import Logs


@Embed.python
class ArgKeys(Enum):
	"""引数のキー

	Attributes:
		Run: Commandletの起動引数
		Maker: アセットメーカー用
	"""
	Run = 'run'
	Maker = 'Maker'


@Embed.alias('U', prefix=True)
@UCLASS()
class AssetMakerCommandlet(Commandlet):
	"""コマンドランナー(アセット生成)"""

	__locator: CP[Locator] | None

	def __init__(self) -> None:
		"""インスタンスを生成"""
		super().__init__()
		self.__locator = None

	@duck_typed(InjectionProtocol.injection)
	@UFUNCTION()
	def injection(self, locator: CP[Locator]) -> None:
		"""依存を注入 @test"""
		self.__locator = locator

	@property
	def locator(self) -> CP[Locator]:
		"""Returns: ロケーター"""
		if self.__locator is None:
			self.__locator = AssetMakerFactory.new_locator(self.GetOuter())

		return self.__locator

	def parse_args(self, argv: str) -> tuple[bool, list[tuple[str, str]]]:
		"""コマンドライン引数をパース

		Args:
			argv: コマンドライン引数
		Returns:
			(True = 強制実行, 引数一覧)
		Note:
			```
			### 書式
			* 全文: '{実行ファイルパス}\\UnrealEditor-Cmd.exe {プロジェクトパス}.uproject -run=FDevAssetMakerCommandlet -Maker="{メーカータグ}: {ソースパス or all}, ..."'
			* サンプル(Maker): -Maker="mfs: all, mis: all, force"
			```
		"""
		blocks = argv.split('-')
		del blocks[0]
		args: list[tuple[str, str]] = []
		force = False
		for block in blocks:
			arg_pair = block.strip(' ').split('=')
			if not (len(arg_pair) == 2 and arg_pair[0] == ArgKeys.Maker.value):
				continue

			arg_value = arg_pair[1]
			# XXX 空白が含まれない場合、二重引用符が削除されてしまう仕様への対処
			if arg_value.startswith('\"') and arg_value.endswith('\"'):
				arg_value = arg_value[1:len(arg_value) - 1]

			pairs = arg_value.split(', ')
			for pair in pairs:
				elems = pair.split(': ')
				if len(elems) == 2:
					args.append((elems[0], elems[1]))
				elif elems[0] != 'force':
					args.append((elems[0], 'all'))
				else:
					force = True

		return force, args

	@override
	def Main(self, argv: str) -> int:
		"""エントリーポイント

		Args:
			argv: コマンドライン引数
		"""
		try:
			force, args = self.parse_args(argv)
			for tag, target in args:
				self.make_asset(tag, target, force)
		except CoreError as e:
			Logs.error(AssetMakerCommandlet.Main, e.message())
			raise

		return 0

	def make_asset(self, tag: str, target: str, force: bool) -> None:
		"""アセット生成

		Args:
			tag: モジュールタグ
			target: 処理対象(アセット名 or all)
			force: True = 強制実行
		"""
		maker = AssetMakerFactory.create(tag, self.locator)
		if target == 'all':
			maker.on.create_all(force)
		else:
			maker.on.create(target, force)
