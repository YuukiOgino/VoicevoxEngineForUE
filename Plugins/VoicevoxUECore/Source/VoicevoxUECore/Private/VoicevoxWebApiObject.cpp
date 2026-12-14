// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief  VOICEVOX Web APIへアクセスするSubsystemを管理し、各サーバーに通信するCPPファイル
 * @author Yuuki Ogino
 */

#include "VoicevoxWebApiObject.h"
#include "Subsystems/VoicevoxEngineOssSubsystem.h"
#include "Subsystems/VoicevoxEngineSubsystem.h"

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
	
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->ReceiveWavDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveWav);
		Subsystem->ReceiveAudioQueryDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveAudioQuery);
	}
}

/**
 * @brief サブシステム管理オブジェクト破棄
 */
void UVoicevoxWebApiObject::Shutdown()
{
	VoicevoxSubsystemCollection.Deinitialize();
	SubsystemClasses.Empty();
	
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->ReceiveWavDelegate.Unbind();
		Subsystem->ReceiveAudioQueryDelegate.Unbind();
	}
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
// クエリ作成
//--------------------------------
	
/**
 * @brief AudioQuery を取得する。
 */
void UVoicevoxWebApiObject::RequestAudioQuery(const VoicevoxStyleId StyleId, const FString& Message, const bool bEnableKatakanaEnglish)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestAudioQuery(StyleId, Message, bEnableKatakanaEnglish);
	}
}
	
/**
 * @brief 音声合成用のクエリをプリセットを用いて作成する
 */
void UVoicevoxWebApiObject::GetAudioQueryFromPreset(const int PresetId, const FString& Message, const bool bEnableKatakanaEnglish)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->GetAudioQueryFromPreset(PresetId, Message, bEnableKatakanaEnglish);
	}
}

/**
 * @brief 楽譜から歌唱音声合成用のクエリを作成する。
 */
void UVoicevoxWebApiObject::GetSingFrameAudioQuery(const FVoicevoxScore& Score, const VoicevoxStyleId StyleId)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->GetSingFrameAudioQuery(Score, StyleId);
	}
}

//--------------------------------
// クエリ編集
//--------------------------------
	
/**
 * @brief 日本語テキストから、AccentPhrase (アクセント句)の配列を生成する。 
 */
void UVoicevoxWebApiObject::GetAccentPhrases(const VoicevoxStyleId StyleId, const FString& Text, const bool bKana, const bool bEnableKatakanaEnglish)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->GetAccentPhrases(StyleId, Text, bKana, bEnableKatakanaEnglish);
	}
}

/**
 * @brief AccentPhraseの配列の指定パラメータを、特定の声で生成しなおす。
 */
void UVoicevoxWebApiObject::ReplaceMora(const EReplaceType ReplaceType, const TArray<FVoicevoxAccentPhrase>& AccentPhrases, const VoicevoxStyleId StyleId)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->ReplaceMora(ReplaceType, AccentPhrases, StyleId);
	}
}

/**
 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとのパラメーターを生成する。
 */
void UVoicevoxWebApiObject::CreateSingFrame(const ESingFrameType Type, const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, const VoicevoxStyleId StyleId)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->CreateSingFrame(Type, Score, FrameAudioQuery, StyleId);
	}
}

//--------------------------------
// 音声合成
//--------------------------------
	
/**
 * @brief AudioQueryを音声データに変換する。
 */
void UVoicevoxWebApiObject::RunSynthesis(const FVoicevoxAudioQuery& AudioQuery, const VoicevoxStyleId StyleId, const bool bEnableInterrogativeUpspeak)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RunSynthesis(AudioQuery, StyleId, bEnableInterrogativeUpspeak);
	}
}

/**
 * @brief AudioQueryを音声データに変換する。(キャンセル可能)
 */
void UVoicevoxWebApiObject::RunSynthesisCancellable(const FVoicevoxAudioQuery& AudioQuery, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RunSynthesisCancellable(AudioQuery, StyleId, bEnableInterrogativeUpspeak);
	}
}

/**
 * @brief 歌唱音声合成を行う。
 *
 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
 * @param [in] StyleId スタイルID
 */
void UVoicevoxWebApiObject::RunFrameSynthesis(const FVoicevoxFrameAudioQuery& FrameAudioQuery, VoicevoxStyleId StyleId)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RunFrameSynthesis(FrameAudioQuery, StyleId);
	}
}