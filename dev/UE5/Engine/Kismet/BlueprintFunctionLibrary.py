# @see Engine/Source/Runtime/Engine/Classes/Kismet/BlueprintFunctionLibrary.h

from tranp.app.compatible.python.embed import Embed
from UE5.CoreUObject.UObject.Object import UObject
from UE5.CoreUObject.UObject.ObjectMacros import UCLASS


@Embed.alias('U', prefix=True)
@UCLASS()
class BlueprintFunctionLibrary(UObject):
	"""関数ライブラリーの基底クラス"""
	...
