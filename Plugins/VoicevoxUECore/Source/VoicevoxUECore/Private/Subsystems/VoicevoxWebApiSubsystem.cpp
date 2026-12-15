// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief VOICEVOXのWeb APIを実行する基礎Subsystem CPPファイル
 * @author Yuuki Ogino
 */

#include "Subsystems/VoicevoxWebApiSubsystem.h"
#include "HttpModule.h"
#include "Interfaces/IHttpResponse.h"

DEFINE_LOG_CATEGORY(LogVoicevoxWebApi);

//--------------------------------
// 通信設定関連
//--------------------------------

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

//--------------------------------
// サーバー通信関連
//--------------------------------
	
/**
 * @brief サーバー通信を実施
 */
void UVoicevoxWebApiSubsystem::Send(const VoicevoxWebApi Api, const EVoicevoxRequestVerb Verb, const FString& Query, const FResponsesCallback& Callback) const
{
	Send(Api, Verb, Query, TEXT(""), Callback);
}

/**
 * @brief サーバー通信を実施
 */
void UVoicevoxWebApiSubsystem::Send(const VoicevoxWebApi Api, const EVoicevoxRequestVerb Verb, const FString& Query, const FString& Body, FResponsesCallback Callback) const
{
	const FString ApiName = *ApiNameMap.Find(Api);
	if (ApiName.IsEmpty())
	{
		Callback(404, TEXT(""));
		return;
	}
	
	const FString Url = FString::Printf(TEXT("%s%s"), *BaseUrl, *ApiName);
	
	const TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
	Request->SetVerb(StaticEnum<EVoicevoxRequestVerb>()->GetNameStringByValue(static_cast<int64>(Verb)));
	Request->SetTimeout(TimeoutSecs);
	
	if (Query.IsEmpty())
	{
		Request->SetURL(Url);
	}
	else
	{
		// 以下二つはクエリパラメータ前にUUIDを付ける必要があるので、フォーマットを変更（UUIDはQueryに含める）
		if (Api == VoicevoxWebApi::User_Dict_Word_Put || Api == VoicevoxWebApi::User_Dict_Word_Delete)
		{
			const FString UrlAndQuery = FString::Printf(TEXT("%s%s"), *Url , *Query);
			Request->SetURL(UrlAndQuery);
		}
		else
		{
			const FString UrlAndQuery = FString::Printf(TEXT("%s?%s"), *Url , *Query);
			Request->SetURL(UrlAndQuery);
		}
	}
	
	// Bodyがあれば含める
	if (!Body.IsEmpty())
	{
		if (Api == VoicevoxWebApi::Setting_Post)
		{
			Request->SetHeader(TEXT("Content-Type"), TEXT("application/x-www-form-urlencoded"));
		}
		else
		{
			Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
		}
		
		Request->SetContentAsString(Body);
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
		
		// バリデートエラーの場合はJSONをログに表示(実験機能は404で返ってくるので特例処置)
		if  (Code == 422 || Code == 404)
		{
			UE_LOG(LogVoicevoxWebApi, Error, TEXT("ResponseCode : %d"), Code);
			UE_LOG(LogVoicevoxWebApi, Error, TEXT("%s"), *Json);
		}
		
		Callback(Code, Json);
	});
	
	Request->ProcessRequest();
}

/**
 * @brief サーバー通信を実施（バイナリデータ取得）
 */
void UVoicevoxWebApiSubsystem::Send(const VoicevoxWebApi Api, const EVoicevoxRequestVerb Verb, const FString& Query, const FString& Body, FResponsesWavCallback Callback) const
{
	const FString ApiName = *ApiNameMap.Find(Api);
	if (ApiName.IsEmpty())
	{
		Callback(404, {}, TEXT(""));
		return;
	}
	
	const FString Url = FString::Printf(TEXT("%s%s"), *BaseUrl, *ApiName);
	
	const TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
	Request->SetVerb(StaticEnum<EVoicevoxRequestVerb>()->GetNameStringByValue(static_cast<int64>(Verb)));
	Request->SetTimeout(TimeoutSecs);
	
	if (Query.IsEmpty())
	{
		Request->SetURL(Url);
	}
	else
	{
		const FString UrlAndQuery = FString::Printf(TEXT("%s?%s"), *Url , *Query);
		Request->SetURL(UrlAndQuery);
	}
	
	// Bodyがあれば含める
	if (!Body.IsEmpty())
	{
		Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
		Request->SetContentAsString(Body);
	}
	
	Request->OnProcessRequestComplete().BindLambda( [Callback, this](const FHttpRequestPtr& HttpRequest, const FHttpResponsePtr& HttpResponse, const bool bSucceeded)
	{
		FString Json = ""; 
		TArray<uint8> Bytes {};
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
			
			Json = HttpResponse->GetContentAsString();
			UE_LOG(LogVoicevoxWebApi, Error, TEXT("ResponseCode : %d"), Code);
		}
			
		// バリデートエラーの場合はJSONをログに表示(実験機能は404で返ってくるので特例処置)
		if  (Code == 422 || Code == 404)
		{
			Json = HttpResponse->GetContentAsString();
			UE_LOG(LogVoicevoxWebApi, Error, TEXT("ResponseCode : %d"), Code);
			UE_LOG(LogVoicevoxWebApi, Error, TEXT("%s"), *Json);
		}
		else if (Code == 200)
		{
			Bytes = HttpResponse->GetContent();
		}
			
		Callback(Code, Bytes, Json);
	});
	
	Request->ProcessRequest();
}

/**
 * @brief HTTPページ表示
 */
void UVoicevoxWebApiSubsystem::LaunchURL(const VoicevoxWebApi Api) const
{
	const FString ApiName = *ApiNameMap.Find(Api);
	if (ApiName.IsEmpty())
	{
		return;
	}
	
	const FString Url = FString::Printf(TEXT("%s%s"), *BaseUrl, *ApiName);
	FPlatformProcess::LaunchURL(*Url, nullptr, nullptr);
}
