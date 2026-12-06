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
// VOICEVOX CORE Property関連
//--------------------------------


/**
 * @brief VOICEVOX COREの名前取得
 */
FString UVoicevoxWebClientSubsystem::GetVoicevoxCoreName()
{
	return VOICEVOX_CORE_NAME;
}