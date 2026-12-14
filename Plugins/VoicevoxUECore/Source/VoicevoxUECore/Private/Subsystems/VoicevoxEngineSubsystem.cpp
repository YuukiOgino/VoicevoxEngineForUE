// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief  各VOICEVOX EngineのWeb APIを呼び出すSubsystem CPPファイル
 * @author Yuuki Ogino
 */
#include "Subsystems/VoicevoxEngineSubsystem.h"

//--------------------------------
// override
//--------------------------------

/**
 * @brief Initialize
 */
void UVoicevoxEngineSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	const UClass* WebClass = UVoicevoxWebApiObject::StaticClass();
	WebInstance = NewObject<UVoicevoxWebApiObject>(this, WebClass);
}

/**
 * @brief Deinitialize
 */
void UVoicevoxEngineSubsystem::Deinitialize()
{
	Super::Deinitialize();
	
	WebInstance->Shutdown();
}

/**
 * @brief VoicevoxWebApiSubsystem管理インスタンスの初期化処理実行
 */
void UVoicevoxEngineSubsystem::WebInitialize() const
{
	WebInstance->Init();
}

	
//--------------------------------
// クエリ作成
//--------------------------------
	
/**
 * @brief 音声合成用のクエリを作成する
 */
void UVoicevoxEngineSubsystem::RequestAudioQuery(const int StyleId, const FString& Message, const bool bEnableKatakanaEnglish) const
{
	WebInstance->RequestAudioQuery(StyleId, Message, bEnableKatakanaEnglish);
}

void UVoicevoxEngineSubsystem::OnReceiveAudioQuery(FVoicevoxAudioQuery AudioQuery)
{
	ReceiveAudioQueryNativeDelegate.Broadcast(AudioQuery);
	ReceiveAudioQuery.Broadcast(AudioQuery);
}

void UVoicevoxEngineSubsystem::OnReceiveWav(TArray<uint8> WavData)
{
	ReceiveWavNativeDelegate.Broadcast(WavData);
}
