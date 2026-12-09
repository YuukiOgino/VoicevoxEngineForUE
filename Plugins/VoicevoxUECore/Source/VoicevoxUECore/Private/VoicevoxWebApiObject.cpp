// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief  VOICEVOX Web APIへアクセスするSubsystemを管理し、各サーバーに通信するCPPファイル
 * @author Yuuki Ogino
 */

#include "VoicevoxWebApiObject.h"
#include "Subsystems/VoicevoxEngineOssSubsystem.h"

//----------------------------------------------------------------
// Function
//----------------------------------------------------------------

/**
 * @brief サブシステム管理オブジェクト初期化
 */
void UVoicevoxWebApiObject::Init()
{
#if (ENGINE_MAJOR_VERSION == 5 && ENGINE_MINOR_VERSION == 0)
	VoicevoxSubsystemCollection.Initialize(this);
#else
	if (!VoicevoxSubsystemCollection.IsInitialized())
	{
		VoicevoxSubsystemCollection.Initialize(this);
	}
#endif
	const UClass* BaseType = UVoicevoxEngineOssSubsystem::StaticClass();
	GetDerivedClasses(BaseType, SubsystemClasses, true);
}

/**
 * @brief サブシステム管理オブジェクト破棄
 */
void UVoicevoxWebApiObject::Shutdown()
{
	VoicevoxSubsystemCollection.Deinitialize();
	SubsystemClasses.Empty();
}

/**
 * @brief リファレンスオブジェクトをガベージコレクション対象外に登録
 */
void UVoicevoxWebApiObject::AddReferencedObjects(UObject* InThis, FReferenceCollector& Collector)
{
	UVoicevoxWebApiObject* This = CastChecked<UVoicevoxWebApiObject>(InThis);
#if (ENGINE_MAJOR_VERSION == 5 && ENGINE_MINOR_VERSION == 0)
	This->VoicevoxSubsystemCollection.AddReferencedObjects(Collector);
#else
	This->VoicevoxSubsystemCollection.AddReferencedObjects(This, Collector);
#endif
	UObject::AddReferencedObjects(This, Collector);
}

//--------------------------------
// VOICEVOX Web AudioQuery関連
//--------------------------------
	
/**
 * @brief AudioQuery を取得する。
 */
void UVoicevoxWebApiObject::GetAudioQuery(const VoicevoxStyleId StyleId, const FString& Message, const bool bEnableKatakanaEnglish)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->GetAudioQuery(StyleId, Message, bEnableKatakanaEnglish);
	}
}
	
/**
 * @brief 音声合成用のクエリをプリセットを用いて作成する
 * @param[in] PresetId プリセットID
 * @param[in] Message 音声データに変換するtextデータ
 * @param[in] bEnableKatakanaEnglish 辞書に登録されていない英単語を自然にカタカナ読みするか。 
 */
void UVoicevoxWebApiObject::GetAudioQueryFromPreset(const int PresetId, const FString& Message, const bool bEnableKatakanaEnglish)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->GetAudioQueryFromPreset(PresetId, Message, bEnableKatakanaEnglish);
	}
}