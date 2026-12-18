# @see Engine/Source/Runtime/CoreUObject/Public/Templates/Casts.h

from typing import Any

from tranp.app.compatible.cpp.cvar import CP
from tranp.app.lang.annotation import deprecated
from UE5.CoreUObject.UObject.Object import UObject
from UE5.CoreUObject.UObject.UnrealType import Property

from compatible.lang.error import Errors


def Cast[T_Obj: UObject](to_class: type[T_Obj], value: CP[Any]) -> CP[T_Obj] | None:
	"""UObjectを派生クラスにキャスト。実行時型を検証し、不正な変換の場合はnullを返す

	Args:
		to_class: 変換後のクラス
		value: インスタンス ※Anyにすることでcastを抑制
	Returns:
		キャスト後のインスタンス
	Note:
		checkf/if等の条件式以外で使用しないことを推奨
	"""
	return value if isinstance(value.raw, to_class) else None


@deprecated
def CastChecked[T_Obj: UObject](to_class: type[T_Obj], value: CP[UObject]) -> CP[T_Obj]:
	"""UObjectを派生クラスにキャスト。実行時型を検証し、不正な変換の場合はアサーションを出力

	Args:
		to_class: 変換後のクラス
		value: インスタンス
	Returns:
		キャスト後のインスタンス
	Raises:
		IncompatibleConvertion: 不正な変換先を指定
	Note:
		@deprecated 未使用。CP.as_aを推奨
	"""
	casted = Cast(to_class, value)
	if casted is not None:
		return casted

	raise Errors.IncompatibleConvertion(value.raw, to_class)


def CastField[T_Prop: Property](to_class: type[T_Prop], value: CP[Any]) -> CP[T_Prop] | None:
	"""FPropertyを派生クラスにキャスト。実行時型を検証し、不正な変換の場合はnullを返す

	Args:
		to_class: 変換後のクラス
		value: インスタンス ※Anyにすることでcastを抑制
	Returns:
		キャスト後のインスタンス
	Note:
		checkf/if等の条件式以外で使用しないことを推奨
	"""
	return value if isinstance(value.raw, to_class) else None


def CastFieldChecked[T_Prop: Property](to_class: type[T_Prop], value: CP[Property]) -> CP[T_Prop]:
	"""FPropertyを派生クラスにキャスト。実行時型を検証し、不正な変換の場合はアサーションを出力

	Args:
		to_class: 変換後のクラス
		value: インスタンス
	Returns:
		キャスト後のインスタンス
	Raises:
		IncompatibleConvertion: 不正な変換先を指定
	"""
	casted = CastField(to_class, value)
	if casted is not None:
		return casted

	raise Errors.IncompatibleConvertion(value.raw, to_class)
