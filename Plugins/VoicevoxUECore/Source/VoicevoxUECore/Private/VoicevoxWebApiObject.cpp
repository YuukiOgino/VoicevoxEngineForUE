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
		Subsystem->ReceiveValidationErrorDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveValidationError);
		Subsystem->ReceiveParseKanaErrorDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveParseKanaError);
		Subsystem->ReceiveHttpStatusErrorDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveHttpStatusError);
		Subsystem->ReceiveAudioQueryDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveAudioQuery);
		Subsystem->ReceiveFrameAudioQueryDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveFrameAudioQuery);
		Subsystem->ReceiveAccentPhraseDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveAccentPhrase);
		Subsystem->ReceiveAccentPhraseReplaceDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveAccentPhraseReplace);
		Subsystem->ReceiveSingFrameDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveSingFrame);
		Subsystem->ReceiveWavDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveWav);
		Subsystem->ReceiveZipDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveZip);
		Subsystem->ReceiveMorphableTargetDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveMorphableTarget);
		Subsystem->ReceiveValidateKanaDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveValidateKana);
		Subsystem->ReceiveInitializeSpeakerDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveInitializeSpeaker);
		Subsystem->ReceiveIsInitializeSpeakerDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveIsInitializeSpeaker);
		Subsystem->ReceiveSupportedDevicesDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveSupportedDevices);
		Subsystem->ReceiveMetasDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveMetas);
		Subsystem->ReceiveSpeakerInfoDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveSpeakerInfo);
		Subsystem->ReceivePresetsDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceivePresets);
		Subsystem->ReceivePresetUpdateDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceivePresetUpdate);
		Subsystem->ReceivePresetDeleteDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceivePresetDelete);
		Subsystem->ReceiveVersionDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveVersion);
		Subsystem->ReceiveCoreVersionDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveCoreVersions);
		Subsystem->ReceiveEngineManifestDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveEngineManifest);
		Subsystem->ReceiveUserDictDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveUserDict);
		Subsystem->ReceiveUserDictWordDelegate.BindUObject(GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>(), &UVoicevoxEngineSubsystem::OnReceiveUserDictWord);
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
		Subsystem->ReceiveValidationErrorDelegate.Unbind();
		Subsystem->ReceiveParseKanaErrorDelegate.Unbind();
		Subsystem->ReceiveHttpStatusErrorDelegate.Unbind();
		Subsystem->ReceiveAudioQueryDelegate.Unbind();
		Subsystem->ReceiveFrameAudioQueryDelegate.Unbind();
		Subsystem->ReceiveAccentPhraseDelegate.Unbind();
		Subsystem->ReceiveAccentPhraseReplaceDelegate.Unbind();
		Subsystem->ReceiveSingFrameDelegate.Unbind();
		Subsystem->ReceiveWavDelegate.Unbind();
		Subsystem->ReceiveZipDelegate.Unbind();
		Subsystem->ReceiveMorphableTargetDelegate.Unbind();
		Subsystem->ReceiveValidateKanaDelegate.Unbind();
		Subsystem->ReceiveInitializeSpeakerDelegate.Unbind();
		Subsystem->ReceiveIsInitializeSpeakerDelegate.Unbind();
		Subsystem->ReceiveSupportedDevicesDelegate.Unbind();
		Subsystem->ReceivePresetsDelegate.Unbind();
		Subsystem->ReceivePresetUpdateDelegate.Unbind();
		Subsystem->ReceivePresetDeleteDelegate.Unbind();
		Subsystem->ReceiveMetasDelegate.Unbind();
		Subsystem->ReceiveSpeakerInfoDelegate.Unbind();
		Subsystem->ReceiveVersionDelegate.Unbind();
		Subsystem->ReceiveCoreVersionDelegate.Unbind();
		Subsystem->ReceiveEngineManifestDelegate.Unbind();
		Subsystem->ReceiveUserDictDelegate.Unbind();
		Subsystem->ReceiveUserDictWordDelegate.Unbind();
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
// 通信設定関連
//--------------------------------
	
/**
 * @brief 接続先のURLをセットする
 */
void UVoicevoxWebApiObject::SetBaseUrl(const FString& NewBaseUrl, const FString& EngineName)
{
	for (const auto Element : SubsystemClasses)
	{
		if (const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element)); 
			Subsystem->GetVoicevoxEngineName().Equals(EngineName, ESearchCase::CaseSensitive))
		{
			Subsystem->SetBaseUrl(NewBaseUrl);
		}
	}
}
	
/**
 * @brief 使用するVOICEVOX COREバージョンをセットする
 */
void UVoicevoxWebApiObject::SetCoreVersion(const FString& Version, const FString& EngineName)
{
	for (const auto Element : SubsystemClasses)
	{
		if (const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element)); 
			Subsystem->GetVoicevoxEngineName().Equals(EngineName, ESearchCase::CaseSensitive))
		{
			Subsystem->SetCoreVersion(Version);
		}
	}
}
	
/**
 * @brief タイムアウト秒数をセットする
 * @param Secs  : タイムアウト秒数（デフォルトは120秒）
 */
void UVoicevoxWebApiObject::SetTimeOut(const float Secs)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->SetTimeOut(Secs);
	}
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
void UVoicevoxWebApiObject::RequestAudioQueryFromPreset(const int PresetId, const FString& Message, const bool bEnableKatakanaEnglish)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestAudioQueryFromPreset(PresetId, Message, bEnableKatakanaEnglish);
	}
}

/**
 * @brief 楽譜から歌唱音声合成用のクエリを作成する。
 */
void UVoicevoxWebApiObject::RequestSingFrameAudioQuery(const FVoicevoxScore& Score, const VoicevoxStyleId StyleId)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestSingFrameAudioQuery(Score, StyleId);
	}
}

//--------------------------------
// クエリ編集
//--------------------------------
	
/**
 * @brief 日本語テキストから、AccentPhrase (アクセント句)の配列を生成する。 
 */
void UVoicevoxWebApiObject::RequestAccentPhrases(const VoicevoxStyleId StyleId, const FString& Text, const bool bKana, const bool bEnableKatakanaEnglish)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestAccentPhrases(StyleId, Text, bKana, bEnableKatakanaEnglish);
	}
}

/**
 * @brief AccentPhraseの配列の指定パラメータを、特定の声で生成しなおす。
 */
void UVoicevoxWebApiObject::RequestReplaceMora(const EReplaceType ReplaceType, const TArray<FVoicevoxAccentPhrase>& AccentPhrases, const VoicevoxStyleId StyleId)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestReplaceMora(ReplaceType, AccentPhrases, StyleId);
	}
}

/**
 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとのパラメーターを生成する。
 */
void UVoicevoxWebApiObject::RequestSingFrame(const ESingFrameType Type, const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, const VoicevoxStyleId StyleId)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestSingFrame(Type, Score, FrameAudioQuery, StyleId);
	}
}

//--------------------------------
// 音声合成
//--------------------------------
	
/**
 * @brief AudioQueryを音声データに変換する。
 */
void UVoicevoxWebApiObject::RequestSynthesis(const FVoicevoxAudioQuery& AudioQuery, const VoicevoxStyleId StyleId, const bool bEnableInterrogativeUpspeak)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestSynthesis(AudioQuery, StyleId, bEnableInterrogativeUpspeak);
	}
}

/**
 * @brief AudioQueryを音声データに変換する。(キャンセル可能)
 */
void UVoicevoxWebApiObject::RequestSynthesisCancellable(const FVoicevoxAudioQuery& AudioQuery, const VoicevoxStyleId StyleId, const bool bEnableInterrogativeUpspeak)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestSynthesisCancellable(AudioQuery, StyleId, bEnableInterrogativeUpspeak);
	}
}

/**
 * @brief 複数まとめて音声合成する
 */
void UVoicevoxWebApiObject::RequestMultiSynthesis(const TArray<FVoicevoxAudioQuery>& AudioQueryList, const VoicevoxStyleId StyleId, const bool bEnableInterrogativeUpspeak)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestMultiSynthesis(AudioQueryList, StyleId, bEnableInterrogativeUpspeak);
	}
}

/**
 * @brief ストリーミングで音声合成を実行
 */
void UVoicevoxWebApiObject::RequestStreamingSynthesis(const FVoicevoxAudioQuery& AudioQuery, const VoicevoxStyleId StyleId,
	const bool bEnableInterrogativeUpspeak, const float StartOffset, const float SegmentLength)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestStreamingSynthesis(AudioQuery, StyleId, bEnableInterrogativeUpspeak, StartOffset, SegmentLength);
	}
}

/**
 * @brief 歌唱音声合成を行う。
 */
void UVoicevoxWebApiObject::RequestFrameSynthesis(const FVoicevoxFrameAudioQuery& FrameAudioQuery, VoicevoxStyleId StyleId)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestFrameSynthesis(FrameAudioQuery, StyleId);
	}
}

/**
 * @brief 指定されたベーススタイルに対してエンジン内の各キャラクターがモーフィング機能を利用可能か取得
 */
void UVoicevoxWebApiObject::RequestMorphableTargets(const TArray<int>& StyleIds)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestMorphableTargets(StyleIds);
	}
}

/**
 * @brief 指定された2種類のスタイルで音声を合成、指定した割合でモーフィングした音声を取得
 */
void UVoicevoxWebApiObject::RequestSynthesisMorphing(const FVoicevoxAudioQuery& AudioQuery, const VoicevoxStyleId BaseSpeaker,
	const VoicevoxStyleId TargetSpeaker, const float MorphRate, const bool bEnableInterrogativeUpspeak)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestSynthesisMorphing(AudioQuery, BaseSpeaker, TargetSpeaker, MorphRate, bEnableInterrogativeUpspeak);
	}
}

//--------------------------------
// その他
//--------------------------------

/**
 * @brief base64エンコードされたwavデータを一纏めにし、wavファイルで取得
 */
void UVoicevoxWebApiObject::RequestConnectWaves(TArray<FString> WavDataBase64List)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestConnectWaves(WavDataBase64List);
	}
}

/**
 * @brief テキストがAquesTalk 風記法に従っているかどうかを判定します。
 */
void UVoicevoxWebApiObject::RequestValidateKana(const FString& Text)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestValidateKana(Text);
	}
}

/**
 * @brief 指定されたスタイルを初期化します。
 */
void UVoicevoxWebApiObject::RequestInitializeSpeaker(const VoicevoxStyleId StyleId, const bool bSkipReInit)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestInitializeSpeaker(StyleId, bSkipReInit);
	}
}

/**
 * @brief 指定されたスタイルが初期化されているかどうかを取得。
 */
void UVoicevoxWebApiObject::RequestIsInitializedSpeaker(const VoicevoxStyleId StyleId)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestIsInitializedSpeaker(StyleId);
	}
}

/**
 * @brief 対応デバイスの一覧を取得
 */
void UVoicevoxWebApiObject::RequestSupportedDevices()
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestSupportedDevices();
	}
}

/**
 * @brief エンジンが保持しているプリセットの設定を取得
 */
void UVoicevoxWebApiObject::RequestPresets()
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestPresets();
	}
}

/**
 * @brief 新しいプリセットを追加
 */
void UVoicevoxWebApiObject::RequestAddPreset(FVoicevoxPreset& Preset)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestAddPreset(Preset);
	}
}

/**
 * @brief 既存のプリセットを更新
 */
void UVoicevoxWebApiObject::RequestUpdatePreset(FVoicevoxPreset& Preset)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestUpdatePreset(Preset);
	}
}

/**
 * @brief 既存のプリセットを削除
 */
void UVoicevoxWebApiObject::RequestDeletePreset(const int ID)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestDeletePreset(ID);
	}
}

/**
 * @brief 喋れるキャラクターの情報の一覧を取得
 */
void UVoicevoxWebApiObject::RequestSpeakers()
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestSpeakers();
	}
}

/**
 * @brief UUID で指定された喋れるキャラクターの情報を取得
 */
void UVoicevoxWebApiObject::RequestSpeakerInfo(const FString& SpeakerUuid, const EVoicevoxResourceFormat Format)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestSpeakerInfo(SpeakerUuid, Format);
	}
}
	
/**
 * @brief 歌えるキャラクターの情報の一覧を取得
 */
void UVoicevoxWebApiObject::RequestSingers()
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestSingers();
	}
}

/**
 * @brief UUID で指定された歌えるキャラクターの情報を取得
 */
void UVoicevoxWebApiObject::RequestSingerInfo(const FString& SpeakerUuid, const EVoicevoxResourceFormat Format)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestSingerInfo(SpeakerUuid, Format);
	}
}

/**
 * @brief エンジンのバージョンを取得
 */
void UVoicevoxWebApiObject::RequestVersion()
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestVersion();
	}
}
	
/**
 * @brief 利用可能なコアのバージョン一覧を取得
 */
void UVoicevoxWebApiObject::RequestCoreVersions()
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestCoreVersions();
	}
}

/**
 * @brief エンジンマニフェストを取得
 */
void UVoicevoxWebApiObject::RequestEngineManifest()
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestEngineManifest();
	}
}	
	

/**
 * @brief ポータルページを返す。
 */
void UVoicevoxWebApiObject::RequestPortalPage()
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestPortalPage();
	}
}

//--------------------------------
// ユーザー辞書
//--------------------------------
	
/**
 * @brief ユーザー辞書に登録されている単語の一覧を取得する。
 */
void UVoicevoxWebApiObject::RequestUserDict()
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestUserDict();
	}
}

/**
 * @brief ユーザー辞書に単語を追加する。
 */
void UVoicevoxWebApiObject::RequestUserDictWord(const FVoicevoxCoreUserDictWord& Word)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestUserDictWord(Word);
	}
}
	
/**
 * @brief ユーザー辞書の単語を更新する。
 */
void UVoicevoxWebApiObject::RequestUserDictWordPut(const FGuid& WordUuid, const FVoicevoxCoreUserDictWord& Word)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestUserDictWordPut(WordUuid, Word);
	}
}

/**
 * @brief ユーザー辞書から単語を削除する。
 */
void UVoicevoxWebApiObject::RequestUserDictWordDelete(const FGuid& WordUuid)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestUserDictWordDelete(WordUuid);
	}
}
	
/**
 * @brief ユーザー辞書をインポートする。
 * @param [in] UserDict ユーザー辞書
 * @param [in] bOverride 重複したエントリがあった場合、上書きするかどうか
 */
void UVoicevoxWebApiObject::RequestImportUserDict(const TMap<FGuid, FVoicevoxRegisteredUserDictWord>& UserDict, const bool bOverride)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestImportUserDict(UserDict, bOverride);
	}
}

//--------------------------------
// 設定
//--------------------------------
	
/**
 * @brief 設定ページを取得する。
 */
void UVoicevoxWebApiObject::RequestSetting()
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestSetting();
	}
}

/**
 * @brief 設定を更新する。
 */
void UVoicevoxWebApiObject::RequestSettingPost(const EVoicevoxCorsPolicyMode Mode, const FString& AllowOrigin)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxEngineOssSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Subsystem->RequestSettingPost(Mode, AllowOrigin);
	}
}