// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief VOICEVOXのWeb APIを実行する基礎Subsystem CPPファイル
 * @author Yuuki Ogino
 */

#include "Subsystems/VoicevoxWebApiSubsystem.h"
#include "HttpModule.h"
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

void UVoicevoxWebApiSubsystem::Send(const VoicevoxWebApi Api, const FString& Verb, const FString& Body, FResponsesCallback Callback) const
{
	const FString ApiName = *ApiNameMap.Find(Api);
	if (ApiName.IsEmpty())
	{
		Callback(404, TEXT(""));
		return;
	}
	
	const FString Url = FString::Printf(TEXT("%s%s"), *BaseUrl, *ApiName);
	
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
	
	Request->OnProcessRequestComplete().BindLambda( [Callback, this](const FHttpRequestPtr& HttpRequest, const FHttpResponsePtr& HttpResponse, const bool bSucceeded)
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
		
		if  (Code == 422)
		{
			UE_LOG(LogVoicevoxWebApi, Error, TEXT("%s"), *Json);
		}
		
		Callback(Code, Json);
	});
	
	Request->ProcessRequest();
}


