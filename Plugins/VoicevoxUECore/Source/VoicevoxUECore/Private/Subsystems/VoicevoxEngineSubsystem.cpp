// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief  各VOICEVOX EngineのWeb APIを呼び出すSubsystem CPPファイル
 * @author Yuuki Ogino
 */
#include "Subsystems/VoicevoxEngineSubsystem.h"

//--------------------------------
// override
//--------------------------------

/**
 * @brief Initialize
 */
void UVoicevoxEngineSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	const UClass* WebClass = UVoicevoxWebApiObject::StaticClass();
	WebInstance = NewObject<UVoicevoxWebApiObject>(this, WebClass);
}

/**
 * @brief Deinitialize
 */
void UVoicevoxEngineSubsystem::Deinitialize()
{
	Super::Deinitialize();
	
	WebInstance->Shutdown();
}

/**
 * @brief VoicevoxWebApiSubsystem管理インスタンスの初期化処理実行
 */
void UVoicevoxEngineSubsystem::WebInitialize() const
{
	WebInstance->Init();
}

	
//--------------------------------
// クエリ作成
//--------------------------------
	
/**
 * @brief 音声合成用のクエリを作成する
 */
void UVoicevoxEngineSubsystem::RequestAudioQuery(const int StyleId, const FString& Message, const bool bEnableKatakanaEnglish) const
{
	WebInstance->RequestAudioQuery(StyleId, Message, bEnableKatakanaEnglish);
}

/**
 * @brief 音声合成用のクエリをプリセットを用いて作成する
 */
void UVoicevoxEngineSubsystem::RequestAudioQueryFromPreset(const int PresetId, const FString& Message, const bool bEnableKatakanaEnglish) const
{
	WebInstance->RequestAudioQueryFromPreset(PresetId, Message, bEnableKatakanaEnglish);
}

/**
 * @brief 楽譜から歌唱音声合成用のクエリを作成する。
 */
void UVoicevoxEngineSubsystem::RequestSingFrameAudioQuery(const FVoicevoxScore& Score, const int StyleId) const
{
	WebInstance->RequestSingFrameAudioQuery(Score, StyleId);
}

//--------------------------------
// クエリ編集
//--------------------------------

/**
 * @brief 日本語テキストから、AccentPhrase (アクセント句)の配列を生成する。
 */
void UVoicevoxEngineSubsystem::RequestAccentPhrases(const int StyleId, const FString& Text, const bool bKana, const bool bEnableKatakanaEnglish)
{
	WebInstance->RequestAccentPhrases(StyleId, Text, bKana, bEnableKatakanaEnglish);
}
	
/**
 * @brief AccentPhraseの配列の指定パラメータを、特定の声で生成しなおす。
 */
void UVoicevoxEngineSubsystem::RequestReplaceMora(const EReplaceType ReplaceType, const TArray<FVoicevoxAccentPhrase>& AccentPhrases, const int StyleId)
{
	WebInstance->RequestReplaceMora(ReplaceType, AccentPhrases, StyleId);
}
	
/**
 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとのパラメーターを生成する。
 */
void UVoicevoxEngineSubsystem::RequestSingFrame(const ESingFrameType Type, const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, const int StyleId)
{
	WebInstance->RequestSingFrame(Type, Score, FrameAudioQuery, StyleId);
}
	
//--------------------------------
// 音声合成
//--------------------------------

/**
 * @brief AudioQueryを音声データに変換する。
 */
void UVoicevoxEngineSubsystem::RequestSynthesis(const FVoicevoxAudioQuery& AudioQuery, const int StyleId, const bool bEnableInterrogativeUpspeak)
{
	WebInstance->RequestSynthesis(AudioQuery, StyleId, bEnableInterrogativeUpspeak);
}
	
/**
 * @brief AudioQueryを音声データに変換する。(キャンセル可能)
 */
void UVoicevoxEngineSubsystem::RequestSynthesisCancellable(const FVoicevoxAudioQuery& AudioQuery, const int StyleId, const bool bEnableInterrogativeUpspeak)
{
	WebInstance->RequestSynthesisCancellable(AudioQuery, StyleId, bEnableInterrogativeUpspeak);
}
	
/**
 * @brief 歌唱音声合成を行う。
 */
void UVoicevoxEngineSubsystem::RequestFrameSynthesis(const FVoicevoxFrameAudioQuery& FrameAudioQuery, const int StyleId)
{
	WebInstance->RequestFrameSynthesis(FrameAudioQuery, StyleId);
}

//--------------------------------
// 通信からのコールバック関数
//--------------------------------

void UVoicevoxEngineSubsystem::OnReceiveValidationError(FHTTPValidationError Error)
{
	ReceiveValidationErrorNative.Broadcast(Error);
	ReceiveValidationError.Broadcast(Error);
}

void UVoicevoxEngineSubsystem::OnReceiveParseKanaError(FParseKanaBadRequestCollapse Error)
{
	ReceiveParseKanaErrorNative.Broadcast(Error);
	ReceiveParseKanaError.Broadcast(Error);
}

void UVoicevoxEngineSubsystem::OnReceiveAudioQuery(FVoicevoxAudioQuery AudioQuery)
{
	ReceiveAudioQueryNative.Broadcast(AudioQuery);
	ReceiveAudioQuery.Broadcast(AudioQuery);
}

void UVoicevoxEngineSubsystem::OnReceiveFrameAudioQuery(FVoicevoxFrameAudioQuery FrameAudioQuery)
{
	ReceiveFrameAudioQueryNative.Broadcast(FrameAudioQuery);
	ReceiveFrameAudioQuery.Broadcast(FrameAudioQuery);
}

void UVoicevoxEngineSubsystem::OnReceiveAccentPhrase(TArray<FVoicevoxAccentPhrase> AccentPhrase)
{
	ReceiveAccentPhraseNative.Broadcast(AccentPhrase);
	ReceiveAccentPhrase.Broadcast(AccentPhrase);
}

void UVoicevoxEngineSubsystem::OnReceiveAccentPhraseReplace(EReplaceType Type,TArray<FVoicevoxAccentPhrase> AccentPhraseReplace)
{
	ReceiveAccentPhraseReplaceNative.Broadcast(Type,AccentPhraseReplace);
	ReceiveAccentPhraseReplace.Broadcast(Type,AccentPhraseReplace);
}

void UVoicevoxEngineSubsystem::OnReceiveSingFrame(ESingFrameType Type, TArray<float> SingFrame)
{
	ReceiveSingFrameNative.Broadcast(Type,SingFrame);
	ReceiveSingFrame.Broadcast(Type,SingFrame);
}

void UVoicevoxEngineSubsystem::OnReceiveWav(TArray<uint8> WavData)
{
	ReceiveWavNative.Broadcast(WavData);
}