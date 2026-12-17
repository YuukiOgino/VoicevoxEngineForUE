// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxQuery.h
 * @brief  Voicevox関連のデータを保存するための情報をまとめたヘッダーファイル
 * @author Yuuki Ogino
 */
#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "VoicevoxUEDefined.h"
#include "VoicevoxQuery.generated.h"

/**
 * @classs UVoicevoxQuery
 * @brief Voicevoxで生成されるクエリ情報を保存するためのクラス
 */
UCLASS(HideCategories=Object, BlueprintType, EditInlineNew)
class VOICEVOXUECORE_API UVoicevoxQuery : public UObject
{
	GENERATED_BODY()
public:
	//! AudioQuery
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FVoicevoxAudioQuery VoicevoxAudioQuery;

	//! スタイルID
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	int32 StyleId = 3;

	//! 入力したテキスト
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString Text;

	/**
	 * @brief 読み方テキスト
	 * @details 入力したテキストが正しい読み方をしない場合があるので、読み方がおかしい場合はYomikataTextに全角ひらがな、もしくは全角カタカナで手動で入力し、YomikataTextの値を元にAudioQueryを再度生成してください
	 * @code
	 *		UVoicevoxQuery*　assets;
	 *		assets->VoicevoxAudioQuery = GEngine->GetEngineSubsystem<UVoicevoxCoreSubsystem>()->GetAudioQuery(assets->SpeakerType, assets->YomikataText, false)
	 *　@endcode
	 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString YomikataText;
};
