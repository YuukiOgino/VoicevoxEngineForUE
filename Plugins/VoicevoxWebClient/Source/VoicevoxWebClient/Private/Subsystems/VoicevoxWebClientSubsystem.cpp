// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief VOICEVOXのWeb Client SubsystemCPPファイル
 * @author Yuuki Ogino
 */

#include "Subsystems/VoicevoxWebClientSubsystem.h"
#include "Misc/Paths.h"

//--------------------------------
// override
//--------------------------------
	
/**
 * @brief Initialize
 */
void UVoicevoxWebClientSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
}

/**
 * @brief Deinitialize
 */
void UVoicevoxWebClientSubsystem::Deinitialize()
{
	Super::Deinitialize();
}

//--------------------------------
// VOICEVOX Engine Property関連
//--------------------------------
	
/**
 * @brief VOICEVOX Engineの名前取得
 */
FString UVoicevoxWebClientSubsystem::GetVoicevoxEngineName()
{
	return VOICEVOX_ENGINE_NAME;
}