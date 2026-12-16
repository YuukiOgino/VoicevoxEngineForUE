// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxSubsystemCollection.h
 * @brief VOICEVOX COREのネイティブAPI、VOICEVOX Web APIを参照するSubsystem管理ヘッダーファイル
 * @author Yuuki Ogino
 */

#pragma once

#include "VoicevoxHttpApiSubsystem.h"
#include "Subsystems/VoicevoxNativeCoreSubsystem.h"
#include "Subsystems/SubsystemCollection.h"

class UVoicevoxCoreApiObject;
class UVoicevoxWebApiObject;

/**
 * @class FVoicevoxSubsystemCollection
 * @brief VOICEVOX COREのネイティブAPIを参照するSubsystem管理クラス
 */
class FVoicevoxSubsystemCollection final : public FSubsystemCollectionBase
{
	
	//----------------------------------------------------------------
	// friend class
	//----------------------------------------------------------------
	
	friend class UVoicevoxCoreApiObject;

	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------
	
	/**
	 * @brief 指定したクラスのSubsystemを取得
	 * @param SubsystemClass 
	 * @return 指定したVOICEVOX CORE Subsystemクラス
	 */
	USubsystem* GetSubsystem(UClass* SubsystemClass) const
	{
		return GetSubsystemInternal(SubsystemClass);
	}
	
public:
	
	/**
	 * @brief コンストラクタ
	 */
	FVoicevoxSubsystemCollection() : FSubsystemCollectionBase(UVoicevoxNativeCoreSubsystem::StaticClass()) {}
};

/**
 * @class FVoicevoxWebSubsystemCollection 
 * @brief VOICEVOXのWeb APIを参照するSubsystem管理クラス
 */
class FVoicevoxWebSubsystemCollection final : public FSubsystemCollectionBase
{
	
	//----------------------------------------------------------------
	// friend class
	//----------------------------------------------------------------
	
	friend class UVoicevoxWebApiObject;

	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------
	
	/**
	 * @brief 指定したクラスのSubsystemを取得
	 * @param SubsystemClass 
	 * @return 指定したVOICEVOX CORE Subsystemクラス
	 */
	USubsystem* GetSubsystem(UClass* SubsystemClass) const
	{
		return GetSubsystemInternal(SubsystemClass);
	}
	
public:
	
	/**
	 * @brief コンストラクタ
	 */
	FVoicevoxWebSubsystemCollection() : FSubsystemCollectionBase(UVoicevoxHttpApiSubsystem::StaticClass()) {}
};