// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief VOICEVOX Engine OSSのAPIを実行する基礎Subsystem CPPファイル
 * @author Yuuki Ogino
 */
#include "Subsystems/VoicevoxEngineOssSubsystem.h"
#include "JsonObjectConverter.h"
#include "PlatformHttp.h"
#include "Utilities/VoicevoxJsonObjectConverter.h"

//--------------------------------
// クエリ作成
//--------------------------------
	
/**
 * @brief 音声合成用のクエリを作成する
 * @param[in] StyleId スタイルID
 * @param[in] Message 音声データに変換するtextデータ
 * @param[in] bKana aquestalk形式のkanaとしてテキストを解釈する
 */
void UVoicevoxEngineOssSubsystem::GetAudioQuery(const VoicevoxStyleId StyleId, const FString& Message, const bool bKana)
{

	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("text=%s&"), *FPlatformHttp::UrlEncode(Message));
	QueryString.Appendf(TEXT("speaker=%d&"), StyleId);
	QueryString.Appendf(TEXT("enable_katakana_english=%s"), bKana ? TEXT("true") : TEXT("false"));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	const FString Verb = TEXT("POST");
	
	Send(VoicevoxWebApi::Audio_Query, Verb, QueryString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				FVoicevoxAudioQuery Query;
				FJsonObjectConverter::JsonObjectStringToUStruct(JsonString, &Query);
				ReceiveAudioQueryDelegate.ExecuteIfBound(Query);
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
				break;
		}
	});
}

//--------------------------------	
// VOICEVOX Web Error関連
//--------------------------------

/**
 * @brief エラー結果を通知
 */
void UVoicevoxEngineOssSubsystem::VoicevoxErrorResultNotification(const FString& JsonString) const
{
	const FHTTPValidationError ValidationError = FVoicevoxJsonObjectConverter::JsonObjectConverterToValidationError(JsonString);
	ReceiveValidationErrorDelegate.ExecuteIfBound(ValidationError);
}
