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

};
