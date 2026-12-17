// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxRegisteredUserDict.h
 * @brief  Voicevoxのユーザー辞書データを保存するための情報をまとめたヘッダーファイル
 * @author Yuuki Ogino
 */

#pragma once

#include "CoreMinimal.h"
#include "VoicevoxUEDefined.h"
#include "UObject/Object.h"
#include "VoicevoxRegisteredUserDict.generated.h"

/**
 * @classs UVoicevoxRegisteredUserDict
 * @brief Voicevoxのユーザー辞書を保存するためのクラス
 */
UCLASS(HideCategories=Object, BlueprintType)
class VOICEVOXUECORE_API UVoicevoxRegisteredUserDict : public UObject
{
	GENERATED_BODY()
public:
	//! RegisteredUserDictWord
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	TMap<FGuid, FVoicevoxRegisteredUserDictWord> RegisteredUserDictWordList;
};
