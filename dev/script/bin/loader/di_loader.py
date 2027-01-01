import glob
import json
import os
from collections.abc import Callable
from typing import Any, Self, override

from tranp.app.lang.convertion import as_a
from tranp.app.lang.module import load_module

from compatible.helper.schema.json_serialize import to_json
from script.bin.loader.master_helper import MasterHelper
from script.bin.loader.master_loader import MasterLoader


class DILoader(MasterLoader):
	"""マスター(DI定義)"""

	@classmethod
	@override
	def domain(cls) -> str:
		"""Returns: ドメイン名"""
		return 'di'

	@classmethod
	@override
	def find_files(cls, root_dir: str, find_ext: str = '') -> list[str]:
		"""ルートディレクトリー配下のマスターデータを抽出

		Args:
			root_dir: ルートディレクトリー
			find_ext: 検索対象の拡張子 (default = '')
		Returns:
			パスリスト
		"""
		ext = find_ext if find_ext else 'json'
		return glob.glob(os.path.join(root_dir, f'*.{ext}'))

	@classmethod
	@override
	def _save_impl(cls, output_dir: str, filepaths: list[str], force: bool) -> None:
		"""マスターデータを出力

		Args:
			output_dir: 出力ディレクトリー
			filepaths: 入力データのファイルパスリスト
			force: True = 強制出力
		"""
		for filepath in filepaths:
			for master in DIMaster.load(filepath):
				if master.tag == 'app':
					with cls._open_app(output_dir, cls.domain()) as f:
						cls._write_json(master.data, f)
				else:
					with cls._open_test(output_dir, cls.domain()) as f:
						cls._write_json(master.data, f)


class DIMaster:
	"""マスターデータ(DI定義)"""

	@classmethod
	def load(cls, filepath: str) -> list[Self]:
		"""インスタンスを生成

		Args:
			filepath: ファイルパス
		Returns:
			インスタンス
		"""
		defs: list[dict[str, Any]] = json.loads(MasterHelper.load_file(filepath))
		return [cls(data) for data in defs]

	def __init__(self, data: dict[str, Any]) -> None:
		"""インスタンスを生成

		Args:
			data: データ
		"""
		self.tag = as_a(str, data['tag'])
		self.data = data

	def to_json(self) -> str:
		"""Returns: JSON"""
		return to_json(self.data)

	def pretty(self) -> str:
		"""Returns: フォーマット文字列"""
		return to_json(self.data, pretty=True)


class DIDefinition:
	"""定義データ(DI定義)"""

	@classmethod
	def load(cls, filepath: str) -> list[dict[str, Any]]:
		"""定義ファイルをロード

		Args:
			filepath: ファイルパス(定義データ)
		Returns:
			定義データ
		"""
		module_path = MasterHelper.to_module_path(filepath)
		func: Callable[[], Any] = load_module(module_path, 'export')
		return func()
