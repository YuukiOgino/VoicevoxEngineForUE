// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief VOICEVOXのWeb APIを実行する基礎Subsystem CPPファイル
 * @author Yuuki Ogino
 */

#include "Subsystems/VoicevoxWebApiSubsystem.h"
#include "HttpModule.h"
#include "JsonObjectConverter.h"
#include "Interfaces/IHttpResponse.h"

DEFINE_LOG_CATEGORY(LogVoicevoxWebApi);

/**
 * @brief 接続先のURLをセットする
 */
void UVoicevoxWebApiSubsystem::SetBaseUrl(const FString& NewBaseUrl)
{
	BaseUrl = NewBaseUrl;
}


void UVoicevoxWebApiSubsystem::Send(const FString& Url, const FString& Verb, const FString& Body, FResponsesCallback Callback)
{
	TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
	Request->SetVerb(Verb);
	Request->SetURL(Url);
	Request->SetTimeout(120.f);
	if (!Body.IsEmpty())
	{
		Request->SetHeader(TEXT("Content-Type"), TEXT("application/json")); 
		Request->SetContentAsString(Body);
	}
	
	Request->OnProcessRequestComplete().BindLambda( [Callback](const FHttpRequestPtr& HttpRequest, const FHttpResponsePtr& HttpResponse, const bool bSucceeded)
	{
		FString Json = HttpResponse->GetContentAsString();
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

FVoicevoxAudioQuery UVoicevoxWebApiSubsystem::GetAudioQuery(VoicevoxStyleId StyleId, const FString& Message, bool bKana)
{
	FVoicevoxAudioQuery AudioQuery {};
	const FString ApiName = *ApiNameMap.Find(VoicevoxWebApi::Audio_Query);
	FString Url = FString::Printf(TEXT("%s%s"), *BaseUrl , *ApiName);
	const TSharedRef<FJsonObject> Json = MakeShared<FJsonObject>();
	Json->SetStringField(TEXT("text"), Message);
	Json->SetNumberField(TEXT("speaker"), StyleId);
	Json->SetBoolField(TEXT("enable_katakana_english"), bKana);
	Json->SetStringField(TEXT("core_version"), TEXT("0.16.4"));
	FString OutJsonString;
	const auto Writer = TJsonWriterFactory<>::Create(&OutJsonString);
	FJsonSerializer::Serialize(Json, Writer);
	
	Send(Url, TEXT("POST"), OutJsonString, [this, &AudioQuery](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
		case 200:
			{
				FJsonObjectConverter::JsonObjectStringToUStruct(JsonString, &AudioQuery);
			}
			break;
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
