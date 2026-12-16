// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief VOICEVOXのHTTP APIを実行する基礎Subsystem CPPファイル
 * @author Yuuki Ogino
 */

#include "Subsystems/VoicevoxHttpApiSubsystem.h"
#include "HttpModule.h"
#include "Interfaces/IHttpResponse.h"

DEFINE_LOG_CATEGORY(LogVoicevoxHttpApi);

//--------------------------------
// 通信設定関連
//--------------------------------

/**
 * @brief 使用するVOICEVOX COREバージョンをセットする
 */
void UVoicevoxHttpApiSubsystem::SetCoreVersion(const FString& Version)
{
	CoreVersion = Version;
}

/**
 * @brief タイムアウト秒数をセットする
 */
void UVoicevoxHttpApiSubsystem::SetTimeOut(const float Secs)
{
	TimeoutSecs = Secs;
}

//--------------------------------
// サーバー通信関連
//--------------------------------
	
/**
 * @brief サーバー通信を実施
 */
void UVoicevoxHttpApiSubsystem::Send(const EVoicevoxHttpApi Api, const EVoicevoxRequestVerb Verb, const FString& Query, const FResponsesCallback& Callback) const
{
	Send(Api, Verb, Query, TEXT(""), Callback);
}

/**
 * @brief サーバー通信を実施
 */
void UVoicevoxHttpApiSubsystem::Send(const EVoicevoxHttpApi Api, const EVoicevoxRequestVerb Verb, const FString& Query, const FString& Body, FResponsesCallback Callback) const
{
	const FString ApiName = *ApiNameMap.Find(Api);
	if (ApiName.IsEmpty())
	{
		const FString Name = StaticEnum<EVoicevoxHttpApi>()->GetNameStringByValue(static_cast<int64>(Api));
		const FString Message = FString::Printf(TEXT("No HTTP API : %s"), *Name);
		ShowHttpErrorMessage(Message);
		Callback(404, Message);
		return;
	}
	
	UE_LOG(LogVoicevoxHttpApi, Log, TEXT("Request HTTP API:%s"), *ApiName);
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
		if (Api == EVoicevoxHttpApi::User_Dict_Word_Put || Api == EVoicevoxHttpApi::User_Dict_Word_Delete)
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
		if (Api == EVoicevoxHttpApi::Setting_Post)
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
				ShowHttpErrorMessage(TEXT("Connection failed."));
				break;
			case EHttpRequestStatus::Failed:
				ShowHttpErrorMessage(TEXT("Failed."));
				break;
			default:
				break;
			}
			
			const FString Message = FString::Printf(TEXT("Failed ResponseCode : %d"), Code);
			ShowHttpErrorMessage(Message);
		}
		
		// バリデートエラーの場合はJSONをログに表示(実験機能は404で返ってくるので特例処置)
		if  (Code == 422 || Code == 404)
		{
			const FString Message = FString::Printf(TEXT("ResponseCode : %d"), Code);
			ShowHttpErrorMessage(Message);
			ShowHttpErrorMessage(Json);
		}
		
		Callback(Code, Json);
	});
	
	Request->ProcessRequest();
}

/**
 * @brief サーバー通信を実施（バイナリデータ取得）
 */
void UVoicevoxHttpApiSubsystem::Send(const EVoicevoxHttpApi Api, const EVoicevoxRequestVerb Verb, const FString& Query, const FString& Body, FResponsesWavCallback Callback) const
{
	const FString ApiName = *ApiNameMap.Find(Api);
	if (ApiName.IsEmpty())
	{
		const FString Name = StaticEnum<EVoicevoxHttpApi>()->GetNameStringByValue(static_cast<int64>(Api));
		const FString Message = FString::Printf(TEXT("No HTTP API : %s"), *Name);
		ShowHttpErrorMessage(Message);
		Callback(404, {}, Message);
		return;
	}
	
	UE_LOG(LogVoicevoxHttpApi, Log, TEXT("Request HTTP API:%s"), *ApiName);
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
				ShowHttpErrorMessage(TEXT("Connection failed."));
				break;
			case EHttpRequestStatus::Failed:
				ShowHttpErrorMessage(TEXT("Failed."));
				break;
			default:
				break;
			}
			
			Json = HttpResponse->GetContentAsString();
			const FString Message = FString::Printf(TEXT("Failed ResponseCode : %d"), Code);
			ShowHttpErrorMessage(Message);
		}
			
		// バリデートエラーの場合はJSONをログに表示(実験機能は404で返ってくるので特例処置)
		if  (Code == 422 || Code == 404)
		{
			Json = HttpResponse->GetContentAsString();
			const FString Message = FString::Printf(TEXT("ResponseCode : %d"), Code);
			ShowHttpErrorMessage(Message);
			ShowHttpErrorMessage(Json);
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
void UVoicevoxHttpApiSubsystem::LaunchURL(const EVoicevoxHttpApi Api) const
{
	const FString ApiName = *ApiNameMap.Find(Api);
	if (ApiName.IsEmpty())
	{
		return;
	}
	
	const FString Url = FString::Printf(TEXT("%s%s"), *BaseUrl, *ApiName);
	FPlatformProcess::LaunchURL(*Url, nullptr, nullptr);
}

/**
 * @brief 受信時に取得したエラーメッセージを表示
 * @param[in] MessageFormat : エラーメッセージのフォーマット
 */
void UVoicevoxHttpApiSubsystem::ShowHttpErrorMessage(const FString& MessageFormat)
{
	UE_LOG(LogVoicevoxHttpApi, Error, TEXT("%s"), *MessageFormat);
	const FColor Col = FColor::Red;
	const FVector2D Scl = FVector2D(1.0f, 1.0f);
	GEngine->AddOnScreenDebugMessage(-1, 3.0f, Col, *MessageFormat, true, Scl);
}
