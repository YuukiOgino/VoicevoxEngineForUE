// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief  VoicevoxWebClientモジュールCPPファイル
 * @author Yuuki Ogino
 */

#include "VoicevoxWebClient.h"
#include "Modules/ModuleManager.h"

#define LOCTEXT_NAMESPACE "FVoicevoxWebClientModule"

/**
 * @brief StartupModule
 */
void FVoicevoxWebClientModule::StartupModule() {}

/**
 * @brief ShutdownModule
 */
void FVoicevoxWebClientModule::ShutdownModule() {}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FVoicevoxWebClientModule, VoicevoxWebClient)
