// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxWebClient.h
 * @brief  VoicevoxWebClientモジュールヘッダーファイル
 * @author Yuuki Ogino
 */

#pragma once

#include "Modules/ModuleManager.h"


/**
 * @class FVoicevoxWebClientModule
 * @brief VoicevoxWebClientモジュールクラス
 */
class FVoicevoxWebClientModule final : public IModuleInterface
{
public:

	/**
	 * @brief StartupModule
	 */
	virtual void StartupModule() override;

	/**
	 * @brief ShutdownModule
	 */	
	virtual void ShutdownModule() override;
	
};
