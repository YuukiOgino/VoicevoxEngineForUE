// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxWebApiSubsystem.h
 * @brief VOICEVOXのWeb APIを実行する基礎Subsystemヘッダーファイル
 * @author Yuuki Ogino
 */

#pragma once

#include "CoreMinimal.h"
#include "VoicevoxApiSubsystem.h"
#include "UObject/Object.h"
#include "VoicevoxWebApiSubsystem.generated.h"

using FResponsesCallback = TFunction<void(const int, const FString&)>;

/**
 * @class UVoicevoxWebApiSubsystem
 * @brief VOICEVOXのWeb APIを実行する基礎Subsystemクラス
 */
UCLASS(Abstract, MinimalAPI)
class UVoicevoxWebApiSubsystem : public UVoicevoxApiSubsystem
{
	GENERATED_BODY()
	
	//! 接続先のURL
	FString BaseUrl = TEXT("http://127.0.0.1:50021/");
	
	//! API名のMap
	const TMap<VoicevoxWebApi, FString> ApiNameMap;

protected:
	
	static TMap<VoicevoxWebApi, FString> CreateMap(const TMap<VoicevoxWebApi, FString>& Overrides)
	{
		TMap<VoicevoxWebApi, FString> Result = {};

		for (const auto& Pair : Overrides)
		{
			Result.Add(Pair.Key, Pair.Value);
		}

		return Result;
	}
	
	explicit UVoicevoxWebApiSubsystem(const TMap<VoicevoxWebApi, FString>& Overrides) : ApiNameMap(CreateMap(Overrides)) {}
	
private:
	
	/**
	 * @brief コンストラクタ
	 */
	UVoicevoxWebApiSubsystem():ApiNameMap({}){}
	
	void Send(const FString& Url, const FString& Verb, const FString& Body, FResponsesCallback Callback);
	
public:
	
	/**
	 * @brief 接続先のURLをセットする
	 * @param NewBaseUrl : 接続先のURL（デフォルトはhttp://127.0.0.1:50021/）
	 */
	void SetBaseUrl(const FString& NewBaseUrl);
	
	
	VOICEVOXUECORE_API virtual FVoicevoxAudioQuery GetAudioQuery(VoicevoxStyleId StyleId, const FString& Message, bool bKana) override;
	
protected:
	//--------------------------------	
	// VOICEVOX CORE Error関連
	//--------------------------------
	
	/**
	 * @brief エラー結果をメッセージに変換して表示
	 * @param [in] JsonString : サーバーから受け取ったエラーのJSON文字列
	 */
	VOICEVOXUECORE_API void VoicevoxShowHttpErrorResultMessage(const FString& JsonString);
};

DECLARE_LOG_CATEGORY_EXTERN(LogVoicevoxWebApi, Log, All);
