// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxWebClientSubsystem.h
 * @brief VOICEVOXのWeb Client Subsystemヘッダーファイル
 * @author Yuuki Ogino
 */
#pragma once

#include "Subsystems/VoicevoxWebApiSubsystem.h"
#include "VoicevoxWebClientSubsystem.generated.h"

//------------------------------------------------------------------------
// class
//------------------------------------------------------------------------

/**
 * @class UVoicevoxWebClientSubsystem
 * @brief VOICEVOX COREのWeb Client Subsystem
 */
UCLASS(MinimalAPI)
class UVoicevoxWebClientSubsystem final : public UVoicevoxWebApiSubsystem 
{
	GENERATED_BODY()
protected:
	
	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------
	
public:

	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------
private:
	//--------------------------------
	// コンストラクタ
	//--------------------------------
	
	/**
	 * @brief コンストラクタ
	 */
	UVoicevoxWebClientSubsystem():UVoicevoxWebApiSubsystem(
	{
		{VoicevoxWebApi::Audio_Query, TEXT("/audio_query")},
	}){}

public:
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
	// VOICEVOX CORE Property関連
	//--------------------------------
	
	/**
	 * @fn
	 *  VOICEVOX CORE名取得
	 * @brief VOICEVOX COREの名前取得
	 * @return VOICEVOX COREの名前取得
	 */
	virtual FString GetVoicevoxCoreName() override;
};
