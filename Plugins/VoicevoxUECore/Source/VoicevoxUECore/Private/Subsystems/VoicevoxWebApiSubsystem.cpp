// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief VOICEVOXのWeb APIを実行する基礎Subsystem CPPファイル
 * @author Yuuki Ogino
 */

#include "Subsystems/VoicevoxWebApiSubsystem.h"
#include "HttpModule.h"
#include "JsonObjectConverter.h"
#include "PlatformHttp.h"
#include "Interfaces/IHttpResponse.h"

DEFINE_LOG_CATEGORY(LogVoicevoxWebApi);

/**
 * @brief 接続先のURLをセットする
 */
void UVoicevoxWebApiSubsystem::SetBaseUrl(const FString& NewBaseUrl)
{
	BaseUrl = NewBaseUrl;
}

/**
 * @brief 使用するVOICEVOX COREバージョンをセットする
 */
void UVoicevoxWebApiSubsystem::SetCoreVersion(const FString& Version)
{
	CoreVersion = Version;
}

/**
 * @brief タイムアウト秒数をセットする
 */
void UVoicevoxWebApiSubsystem::SetTimeOut(const float Secs)
{
	TimeoutSecs = Secs;
}

void UVoicevoxWebApiSubsystem::Send(const FString& Url, const FString& Verb, const FString& Body, FResponsesCallback Callback)
{
	const TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
	Request->SetVerb(Verb);
	Request->SetTimeout(TimeoutSecs);
	if (Body.IsEmpty())
	{
		Request->SetURL(Url);
	}
	else
	{
		const FString UrlAndQuery = FString::Printf(TEXT("%s?%s"), *Url , *Body);
		Request->SetURL(UrlAndQuery);
	}
	
	Request->OnProcessRequestComplete().BindLambda( [Callback](const FHttpRequestPtr& HttpRequest, const FHttpResponsePtr& HttpResponse, const bool bSucceeded)
	{
		const FString Json = HttpResponse->GetContentAsString();
		const int32 Code = HttpResponse->GetResponseCode();
		if (!bSucceeded)
		{
			switch (HttpRequest->GetStatus()) 
			{
				case EHttpRequestStatus::Failed_ConnectionError:
					UE_LOG(LogVoicevoxWebApi, Error, TEXT("Connection failed."));
					break;
				case EHttpRequestStatus::Failed:
					UE_LOG(LogVoicevoxWebApi, Error, TEXT("Failed."));
					break;
				default:
					break;
			}
			
			UE_LOG(LogVoicevoxWebApi, Error, TEXT("ResponseCode : %d"), Code);
		}
		
		Callback(Code, Json);
	});
	
	Request->ProcessRequest();
}

FVoicevoxAudioQuery UVoicevoxWebApiSubsystem::GetAudioQuery(const VoicevoxStyleId StyleId, const FString& Message, const bool bKana)
{
	FVoicevoxAudioQuery AudioQuery {};
	const FString ApiName = *ApiNameMap.Find(VoicevoxWebApi::Audio_Query);
	const FString Url = FString::Printf(TEXT("%s%s"), *BaseUrl, *ApiName);
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("text=%s&"), *FPlatformHttp::UrlEncode(Message));
	QueryString.Appendf(TEXT("speaker=%d&"), StyleId);
	QueryString.Appendf(TEXT("enable_katakana_english=%s"), bKana ? TEXT("true") : TEXT("false"));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	Send(Url, TEXT("POST"), QueryString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
		case 200:
		{
			FVoicevoxAudioQuery Query;
			FJsonObjectConverter::JsonObjectStringToUStruct(JsonString, &Query);
			break;
		}
		case 422:
			VoicevoxShowHttpErrorResultMessage(JsonString);
			break;
		default:
			break;
		}
	});
	
	return AudioQuery;
}

/**
 * @brief エラー結果をメッセージに変換して表示
 */
void UVoicevoxWebApiSubsystem::VoicevoxShowHttpErrorResultMessage(const FString& JsonString)
{
	
}
