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
 */
void UVoicevoxEngineOssSubsystem::GetAudioQuery(const VoicevoxStyleId StyleId, const FString& Message, const bool bEnableKatakanaEnglish)
{

	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("text=%s&"), *FPlatformHttp::UrlEncode(Message));
	QueryString.Appendf(TEXT("speaker=%d&"), StyleId);
	QueryString.Appendf(TEXT("enable_katakana_english=%s"), bEnableKatakanaEnglish ? TEXT("true") : TEXT("false"));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	Send(VoicevoxWebApi::Audio_Query, EVoicevoxRequestVerb::POST, QueryString.ToString(), [this](const int Code, const FString& JsonString)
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

/**
 * @brief 音声合成用のクエリをプリセットを用いて作成する
 */
void UVoicevoxEngineOssSubsystem::GetAudioQueryFromPreset(const int PresetId, const FString& Message, const bool bEnableKatakanaEnglish)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("text=%s&"), *FPlatformHttp::UrlEncode(Message));
	QueryString.Appendf(TEXT("preset_id=%d&"), PresetId);
	QueryString.Appendf(TEXT("enable_katakana_english=%s"), bEnableKatakanaEnglish ? TEXT("true") : TEXT("false"));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	Send(VoicevoxWebApi::Audio_Query_From_Preset, EVoicevoxRequestVerb::POST, QueryString.ToString(), [this](const int Code, const FString& JsonString)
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
