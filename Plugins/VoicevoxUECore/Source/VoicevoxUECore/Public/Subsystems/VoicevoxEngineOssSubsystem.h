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
	
	//--------------------------------
	// クエリ作成
	//--------------------------------
	
	/**
	 * @brief 音声合成用のクエリを作成する
	 * @param[in] StyleId スタイルID
	 * @param[in] Message 音声データに変換するtextデータ
	 * @param[in] bKana aquestalk形式のkanaとしてテキストを解釈する
	 */
	VOICEVOXUECORE_API virtual void GetAudioQuery(VoicevoxStyleId StyleId, const FString& Message, bool bKana) override;
	
protected:
	
	//--------------------------------	
	// VOICEVOX Web Error関連
	//--------------------------------
	
	/**
	 * @brief エラー結果を通知
	 * @param [in] JsonString : サーバーから受け取ったエラーのJSON文字列
	 */
	VOICEVOXUECORE_API void VoicevoxErrorResultNotification(const FString& JsonString) const;
};
