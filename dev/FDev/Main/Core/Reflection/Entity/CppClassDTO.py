from tranp.app.compatible.cpp.cvar import CP, CSP, CWP
from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.Object import GenStruct
from UE5.CoreUObject.UObject.ObjectMacros import USTRUCT

from compatible.lang.ood import OOD
from FDev.Main.Core.Lang.Convertion import safe_shared
from FDev.Main.Core.Reflection.Entity.ICppClass import ICppClass


@Embed.struct
@Embed.alias('F', prefix=True)
@Embed.ignore(GenStruct)
@USTRUCT()
class CppClassDTO(GenStruct):
	"""C++クラスDTO

	Note:
		```
		### 留意事項
		* データ転送が主目的。主にリフレクションの引数としての利用を想定
		* インスタンスを保持したり、実体以外の情報を得ようとすることは禁止
		```
	"""

	__weak_entity: CWP[ICppClass]

	def __init__(self) -> None:
		"""インスタンスを生成"""
		# XXX TWeakPtrはnullptrと比較できないため、Unbound初期化で代用
		self.__weak_entity: CWP[ICppClass]

	@Embed.pure
	@Embed.alias(OOD.ToString.__name__)
	def __repr__(self) -> str:
		"""Returns: シリアライズ表現"""
		return '<CppClassDTO: {dsn}>'.format(dsn=safe_shared(self.__weak_entity.shared).on.ToString())

	@classmethod
	def wrap(cls, entity: CSP[ICppClass]) -> 'CppClassDTO':
		"""インスタンスを生成

		Args:
			entity: 実体
		"""
		instance = cls()
		instance.__weak_entity = entity.weak
		return instance

	@property
	@Embed.pure
	def available(self) -> bool:
		"""Returns: True = 有効"""
		return self.__weak_entity.available

	@property
	@Embed.pure
	def safe_addr(self) -> CP[ICppClass]:
		"""Returns: 有効なアドレス"""
		return safe_shared(self.__weak_entity.shared).addr

	@Embed.pure
	def strong_of[T: ICppClass](self, var_type: type[T]) -> CSP[T]:
		"""Returns: 強参照"""
		return safe_shared(self.__weak_entity.shared).down(var_type)
