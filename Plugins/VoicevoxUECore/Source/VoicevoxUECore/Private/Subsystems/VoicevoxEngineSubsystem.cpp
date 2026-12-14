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
