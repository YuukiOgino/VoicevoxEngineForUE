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

/**
 * @class UVoicevoxWebApiSubsystem
 * @brief VOICEVOXのWeb APIを実行する基礎Subsystemクラス
 */
UCLASS(Abstract, MinimalAPI)
class UVoicevoxWebApiSubsystem : public UVoicevoxApiSubsystem
{
	GENERATED_BODY()
};

DECLARE_LOG_CATEGORY_EXTERN(LogVoicevoxWebApi, Log, All);
