// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxLipSyncSubsystem.h
 * @brief  VOICEVOXで生成されたAudioQueryからリップシンク情報を取得するSubsystemヘッダーファイル
 * @author Yuuki Ogino
 */
#pragma once

#include "CoreMinimal.h"
#include "VoicevoxUEDefined.h"
#include "Subsystems/EngineSubsystem.h"
#include "VoicevoxLipSyncSubsystem.generated.h"

/**
 * @class UVoicevoxLipSyncSubsystem
 * @brief VOICEVOXで生成されたAudioQueryからリップシンク情報を取得するSubsystem
 */
UCLASS()
class VOICEVOXUECORE_API UVoicevoxLipSyncSubsystem : public UEngineSubsystem
{
	GENERATED_BODY()
	
	//----------------------------------------------------------------
	// Variable
	//----------------------------------------------------------------
	
	//! 母音に対するLipSyncのMap
	TMap<FString, ELipSyncVowelType> VowelMap;
	
public:
	
	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------
	
	//--------------------------------
	// override
	//--------------------------------
	
	/**
	 * @brief Initialize
	 */
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	//--------------------------------
	// VOICEVOX LipSync関連
	//--------------------------------
	
	/**
	 * @brief VOICEVOXで取得したAudioQuery元に、中品質なLipSyncに必要なデータリストを取得
	 * @param[in] AudioQuery AudioQuery構造体
	 * @param[in] bIsSimple 簡易のリップシンクで再生するか
	 * @return AudioQuery情報を元に生成した、中品質のLipSyncに必要なデータリスト
	 */
	TArray<FVoicevoxLipSync> GetLipSyncList(FVoicevoxAudioQuery AudioQuery, bool bIsSimple = false);
};
