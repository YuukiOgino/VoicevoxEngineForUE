// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxEngineSubsystem.h
 * @brief  各VOICEVOX EngineのWeb APIを呼び出すSubsystemヘッダーファイル
 * @author Yuuki Ogino
 */
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/EngineSubsystem.h"
#include "VoicevoxWebApiObject.h"
#include "VoicevoxEngineSubsystem.generated.h"

//----------------------------------------------------------------
// DELEGATE
//----------------------------------------------------------------

DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveValidationErrorNative, FHTTPValidationError);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveParseKanaErrorNative, FParseKanaBadRequestCollapse);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveAudioQueryNative, FVoicevoxAudioQuery);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveFrameAudioQueryNative, FVoicevoxFrameAudioQuery);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveAccentPhraseNative,TArray<FVoicevoxAccentPhrase>);
DECLARE_MULTICAST_DELEGATE_TwoParams(FReceiveAccentPhraseReplaceNative, EReplaceType,TArray<FVoicevoxAccentPhrase>);
DECLARE_MULTICAST_DELEGATE_TwoParams(FReceiveSingFrameNative, ESingFrameType, TArray<float>);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveWavNative, TArray<uint8>);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveAudioQuery, FVoicevoxAudioQuery, AudioQuery);

//----------------------------------------------------------------
// class
//----------------------------------------------------------------

class UVoicevoxWebApiObject;

/**
 * @class UVoicevoxEngineSubsystem
 * @brief 各VOICEVOX EngineのAPIを呼び出すEngineSubsystemクラス
 */
UCLASS()
class VOICEVOXUECORE_API UVoicevoxEngineSubsystem : public UEngineSubsystem
{
	GENERATED_BODY()
	
	//----------------------------------------------------------------
	// friend class
	//----------------------------------------------------------------
	
	friend class UVoicevoxWebApiObject;
	
	//----------------------------------------------------------------
	// Variable
	//----------------------------------------------------------------	
	
	//! VoicevoxNativeCoreSubsystem管理インスタンス 
	UPROPERTY()
	TObjectPtr<UVoicevoxWebApiObject> WebInstance;
	
public:

	//--------------------------------
	// デリゲート
	//--------------------------------
	
	//! バリデーションエラーデリゲート(c++)
	FReceiveValidationErrorNative ReceiveValidationErrorNativeDelegate;
	
	//! 読み仮名パース失敗エラーデリゲート(c++)
	FReceiveParseKanaErrorNative ReceiveParseKanaErrorNativeDelegate;
	
	//! AudioQuery取得デリゲート(c++)
	FReceiveAudioQueryNative ReceiveAudioQueryNativeDelegate;
	
	//! FrameAudioQuery取得デリゲート(c++)
	FReceiveFrameAudioQueryNative ReceiveFrameAudioQueryNativeDelegate;
	
	//! AccentPhrase取得デリゲート(c++)
	FReceiveAccentPhraseNative ReceiveAccentPhraseNativeDelegate;
	
	//! AccentPhrase変換値取得デリゲート(c++)
	FReceiveAccentPhraseReplaceNative ReceiveAccentPhraseReplaceNativeDelegate;
	
	//! フレームごとのパラメーター取得デリゲート(c++)
	FReceiveSingFrameNative ReceiveSingFrameNativeDelegate;
	
	//! Wavファイル取得デリゲート(c++)
	FReceiveWavNative ReceiveWavNativeDelegate;
	
	//! AudioQuery取得デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveAudioQuery ReceiveAudioQuery;
	
	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------
	
	//--------------------------------
	// Subsystem管理インスタンス初期化
	//--------------------------------
	
	/**
	 * @brief VoicevoxWebApiSubsystem管理インスタンスの初期化処理実行
	 */
	void WebInitialize() const;
	
	//--------------------------------
	// override
	//--------------------------------
	
	/**
	 * @brief Initialize
	 */
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/**
	 * @brief Deinitialize
	 */
	virtual void Deinitialize() override;
	
	//--------------------------------
	// クエリ作成
	//--------------------------------
	
	/**
	 * @brief 音声合成用のクエリを作成する
	 * @param[in] StyleId スタイルID
	 * @param[in] Message 音声データに変換するtextデータ
	 * @param[in] bEnableKatakanaEnglish 辞書に登録されていない英単語を自然にカタカナ読みするか。 
	 */
	UFUNCTION(BlueprintCallable, Category = "VOICEVOX", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestAudioQuery"))
	void RequestAudioQuery(int StyleId, const FString& Message, bool bEnableKatakanaEnglish=true) const;
	
	//--------------------------------
	// 通信からのコールバック関数
	//--------------------------------
	
	UFUNCTION()
	void OnReceiveAudioQuery(FVoicevoxAudioQuery AudioQuery);
	
	UFUNCTION()
	void OnReceiveWav(TArray<uint8> WavData);

};
