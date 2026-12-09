// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief VOICEVOX Engine OSSのAPIを実行する基礎Subsystem CPPファイル
 * @author Yuuki Ogino
 */
#include "Subsystems/VoicevoxEngineOssSubsystem.h"
#include "JsonObjectConverter.h"
#include "PlatformHttp.h"
#include "Utilities/VoicevoxJsonObjectConverter.h"

void UVoicevoxEngineOssSubsystem::GetAudioQuery(const VoicevoxStyleId StyleId, const FString& Message, const bool bKana)
{
	FVoicevoxAudioQuery AudioQuery {};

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
				VoicevoxShowHttpErrorResultMessage(JsonString);
				break;
			}
			default:
				break;
		}
	});
}

/**
 * @brief エラー結果をメッセージに変換して通知
 */
void UVoicevoxEngineOssSubsystem::VoicevoxShowHttpErrorResultMessage(const FString& JsonString) const
{
	const FHTTPValidationError ValidationError = FVoicevoxJsonObjectConverter::JsonObjectConverterToValidationError(JsonString);
	ReceiveValidationErrorDelegate.ExecuteIfBound(ValidationError);
}
