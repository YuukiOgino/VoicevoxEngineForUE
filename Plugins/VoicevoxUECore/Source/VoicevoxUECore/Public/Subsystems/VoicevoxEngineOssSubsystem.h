// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxEngineOssSubsystem.h
 * @brief VOICEVOX Engine OSSのAPIを実行する基礎Subsystemヘッダーファイル
 * @author Yuuki Ogino
 */
#pragma once

#include "CoreMinimal.h"
#include "VoicevoxUEDefined.h"
#include "VoicevoxWebApiSubsystem.h"
#include "VoicevoxEngineOssSubsystem.generated.h"

DECLARE_DELEGATE_OneParam(ReceiveValidationError, FHTTPValidationError);
DECLARE_DELEGATE_OneParam(ReceiveAudioQuery, FVoicevoxAudioQuery);

/**
 * @class UVoicevoxEngineOssSubsystem
 * @brief VOICEVOX Engine OSSのAPIを実行する基礎Subsystemクラス
 */
UCLASS(Abstract, MinimalAPI)
class UVoicevoxEngineOssSubsystem : public UVoicevoxWebApiSubsystem
{
	GENERATED_BODY()
	
public:
	
	//! 
	ReceiveValidationError ReceiveValidationErrorDelegate;
	
	//!
	ReceiveAudioQuery ReceiveAudioQueryDelegate;
	
protected:
	
	/**
	 * @brief コンストラクタ
	 */
	explicit UVoicevoxEngineOssSubsystem(const TMap<VoicevoxWebApi, FString>& Overrides):UVoicevoxWebApiSubsystem(Overrides){}
	
public:
	
	/**
	 * @brief コンストラクタ
	 */
	UVoicevoxEngineOssSubsystem() = default;
	
	
	VOICEVOXUECORE_API virtual void GetAudioQuery(VoicevoxStyleId StyleId, const FString& Message, bool bKana) override;
	
protected:
	
	//--------------------------------	
	// VOICEVOX CORE Error関連
	//--------------------------------
	
	/**
	 * @brief エラー結果をメッセージに変換して通知
	 * @param [in] JsonString : サーバーから受け取ったエラーのJSON文字列
	 */
	VOICEVOXUECORE_API void VoicevoxShowHttpErrorResultMessage(const FString& JsonString) const;
};
