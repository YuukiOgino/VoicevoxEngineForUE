// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief  各VOICEVOX EngineのHTTP APIを呼び出すSubsystem CPPファイル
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

//--------------------------------
// Subsystem管理インスタンス初期化
//--------------------------------

/**
 * @brief VoicevoxWebApiSubsystem管理インスタンスの初期化処理実行
 */
void UVoicevoxEngineSubsystem::WebInitialize() const
{
	WebInstance->Init();
}

//--------------------------------
// 通信設定関連
//--------------------------------
	
/**
 * @brief 接続先のURLをセットする
 */
void UVoicevoxEngineSubsystem::SetBaseUrl(const FString& NewBaseUrl, const FString& EngineName) const
{
	WebInstance->SetBaseUrl(NewBaseUrl, EngineName);
}
	
/**
 * @brief 使用するVOICEVOX COREバージョンをセットする
 */
void UVoicevoxEngineSubsystem::SetCoreVersion(const FString& Version, const FString& EngineName) const
{
	WebInstance->SetCoreVersion(Version, EngineName);
}
	
/**
 * @brief タイムアウト秒数をセットする
 */
void UVoicevoxEngineSubsystem::SetTimeOut(const float Secs) const
{
	WebInstance->SetTimeOut(Secs);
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
void UVoicevoxEngineSubsystem::RequestAccentPhrases(const int StyleId, const FString& Text, const bool bKana, const bool bEnableKatakanaEnglish) const
{
	WebInstance->RequestAccentPhrases(StyleId, Text, bKana, bEnableKatakanaEnglish);
}
	
/**
 * @brief AccentPhraseの配列の指定パラメータを、特定の声で生成しなおす。
 */
void UVoicevoxEngineSubsystem::RequestReplaceMora(const EReplaceType ReplaceType, const TArray<FVoicevoxAccentPhrase>& AccentPhrases, const int StyleId) const
{
	WebInstance->RequestReplaceMora(ReplaceType, AccentPhrases, StyleId);
}
	
/**
 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとのパラメーターを生成する。
 */
void UVoicevoxEngineSubsystem::RequestSingFrame(const ESingFrameType Type, const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, const int StyleId) const
{
	WebInstance->RequestSingFrame(Type, Score, FrameAudioQuery, StyleId);
}
	
//--------------------------------
// 音声合成
//--------------------------------

/**
 * @brief AudioQueryを音声データに変換する。
 */
void UVoicevoxEngineSubsystem::RequestSynthesis(const FVoicevoxAudioQuery& AudioQuery, const int StyleId, const bool bEnableInterrogativeUpspeak) const
{
	WebInstance->RequestSynthesis(AudioQuery, StyleId, bEnableInterrogativeUpspeak);
}
	
/**
 * @brief AudioQueryを音声データに変換する。(キャンセル可能)
 */
void UVoicevoxEngineSubsystem::RequestSynthesisCancellable(const FVoicevoxAudioQuery& AudioQuery, const int StyleId, const bool bEnableInterrogativeUpspeak) const
{
	WebInstance->RequestSynthesisCancellable(AudioQuery, StyleId, bEnableInterrogativeUpspeak);
}

/**
 * @brief 複数まとめて音声合成する
 */
void UVoicevoxEngineSubsystem::RequestMultiSynthesis(const TArray<FVoicevoxAudioQuery>& AudioQueryList, const VoicevoxStyleId StyleId, const bool bEnableInterrogativeUpspeak) const
{
	WebInstance->RequestMultiSynthesis(AudioQueryList, StyleId, bEnableInterrogativeUpspeak);
}

/**
 * @brief ストリーミングで音声合成を実行
 */
void UVoicevoxEngineSubsystem::RequestStreamingSynthesis(const FVoicevoxAudioQuery& AudioQuery, const VoicevoxStyleId StyleId,
	const bool bEnableInterrogativeUpspeak, const float StartOffset, const float SegmentLength) const
{
	WebInstance->RequestStreamingSynthesis(AudioQuery, StyleId, bEnableInterrogativeUpspeak, StartOffset, SegmentLength);
}
	
/**
 * @brief 歌唱音声合成を行う。
 */
void UVoicevoxEngineSubsystem::RequestFrameSynthesis(const FVoicevoxFrameAudioQuery& FrameAudioQuery, const int StyleId) const
{
	WebInstance->RequestFrameSynthesis(FrameAudioQuery, StyleId);
}

/**
 * @brief 指定されたベーススタイルに対してエンジン内の各キャラクターがモーフィング機能を利用可能か取得
 */
void UVoicevoxEngineSubsystem::RequestMorphableTargets(const TArray<int>& StyleIds) const
{
	WebInstance->RequestMorphableTargets(StyleIds);
}

/**
 * @brief 指定された2種類のスタイルで音声を合成、指定した割合でモーフィングした音声を取得
 */
void UVoicevoxEngineSubsystem::RequestSynthesisMorphing(const FVoicevoxAudioQuery& AudioQuery, const int BaseSpeaker,
	const int TargetSpeaker, const float MorphRate, const bool bEnableInterrogativeUpspeak) const
{
	WebInstance->RequestSynthesisMorphing(AudioQuery, BaseSpeaker, TargetSpeaker, MorphRate, bEnableInterrogativeUpspeak);
}

//--------------------------------
// その他
//--------------------------------

/**
 * @brief base64エンコードされたwavデータを一纏めにし、wavファイルで取得
 */
void UVoicevoxEngineSubsystem::RequestConnectWaves(TArray<TArray<uint8>> WavDataList) const
{
	// VOICEVOX ENGINE側にはBase64文字列で送る必要があるので変換
	TArray<FString> WavBase64List;
	for (auto& WavData : WavDataList)
	{
		FString Base64WavData = FBase64::Encode(WavData);
		WavBase64List.Add(Base64WavData);
	}
	
	WebInstance->RequestConnectWaves(WavBase64List);
}

/**
 * @brief テキストがAquesTalk 風記法に従っているかどうかを判定します。
 */
void UVoicevoxEngineSubsystem::RequestValidateKana(const FString& Text) const
{
	WebInstance->RequestValidateKana(Text);
}

/**
 * @brief 指定されたスタイルを初期化します。
 */
void UVoicevoxEngineSubsystem::RequestInitializeSpeaker(const int StyleId, const bool bSkipReInit) const
{
	WebInstance->RequestInitializeSpeaker(StyleId, bSkipReInit);
}

/**
 * @brief 指定されたスタイルが初期化されているかどうかを取得。
 */
void UVoicevoxEngineSubsystem::RequestIsInitializedSpeaker(const int StyleId) const
{
	WebInstance->RequestIsInitializedSpeaker(StyleId);
}

/**
 * @brief 対応デバイスの一覧を取得
 */
void UVoicevoxEngineSubsystem::RequestSupportedDevices() const
{
	WebInstance->RequestSupportedDevices();
}

/**
 * @brief エンジンが保持しているプリセットの設定を取得
 */
void UVoicevoxEngineSubsystem::RequestPresets() const
{
	WebInstance->RequestPresets();
}

/**
 * @brief 新しいプリセットを追加
 */
void UVoicevoxEngineSubsystem::RequestAddPreset(FVoicevoxPreset& Preset) const
{
	WebInstance->RequestAddPreset(Preset);
}

/**
 * @brief 既存のプリセットを更新
 */
void UVoicevoxEngineSubsystem::RequestUpdatePreset(FVoicevoxPreset& Preset) const
{
	WebInstance->RequestUpdatePreset(Preset);
}

/**
 * @brief 既存のプリセットを削除
 */
void UVoicevoxEngineSubsystem::RequestDeletePreset(const int ID) const
{
	WebInstance->RequestDeletePreset(ID);
}

/**
 * @brief 喋れるキャラクターの情報の一覧を取得
 */
void UVoicevoxEngineSubsystem::RequestSpeakers() const
{
	WebInstance->RequestSpeakers();
}

/**
 * @brief UUID で指定された喋れるキャラクターの情報を取得
 */
void UVoicevoxEngineSubsystem::RequestSpeakerInfo(const FString& SpeakerUuid, const EVoicevoxResourceFormat Format) const
{
	WebInstance->RequestSpeakerInfo(SpeakerUuid, Format);
}
	
/**
 * @brief 歌えるキャラクターの情報の一覧を取得
 */
void UVoicevoxEngineSubsystem::RequestSingers() const
{
	WebInstance->RequestSingers();
}

/**
 * @brief UUID で指定された歌えるキャラクターの情報を取得
 */
void UVoicevoxEngineSubsystem::RequestSingerInfo(const FString& SpeakerUuid, const EVoicevoxResourceFormat Format) const
{
	WebInstance->RequestSingerInfo(SpeakerUuid, Format);
}	

/**
 * @brief エンジンのバージョンを取得
 */
void UVoicevoxEngineSubsystem::RequestVersion() const
{
	WebInstance->RequestVersion();
}
	
/**
 * @brief 利用可能なコアのバージョン一覧を取得
 */
void UVoicevoxEngineSubsystem::RequestCoreVersions() const
{
	WebInstance->RequestCoreVersions();
}

/**
 * @brief エンジンマニフェストを取得
 */
void UVoicevoxEngineSubsystem::RequestEngineManifest() const
{
	WebInstance->RequestEngineManifest();
}

/**
 * @brief ポータルページを返す。
 */
void UVoicevoxEngineSubsystem::RequestPortalPage() const
{
	WebInstance->RequestPortalPage();
}

//--------------------------------
// ユーザー辞書
//--------------------------------
	
/**
 * @brief ユーザー辞書に登録されている単語の一覧を取得する。
 */
void UVoicevoxEngineSubsystem::RequestUserDict() const
{
	WebInstance->RequestUserDict();
}

/**
 * @brief ユーザー辞書に単語を追加する。
 */
void UVoicevoxEngineSubsystem::RequestUserDictWord(const FVoicevoxCoreUserDictWord& Word) const
{
	WebInstance->RequestUserDictWord(Word);
}
	
/**
 * @brief ユーザー辞書の単語を更新する。
 */
void UVoicevoxEngineSubsystem::RequestUserDictWordPut(const FGuid& WordUuid, const FVoicevoxCoreUserDictWord& Word) const
{
	WebInstance->RequestUserDictWordPut(WordUuid, Word);
}

/**
 * @brief ユーザー辞書から単語を削除する。
 */
void UVoicevoxEngineSubsystem::RequestUserDictWordDelete(const FGuid& WordUuid) const
{
	WebInstance->RequestUserDictWordDelete(WordUuid);
}
	
/**
 * @brief ユーザー辞書をインポートする。
 */
void UVoicevoxEngineSubsystem::RequestImportUserDict(const TMap<FGuid, FVoicevoxRegisteredUserDictWord>& UserDict, const bool bOverride) const
{
	WebInstance->RequestImportUserDict(UserDict, bOverride);
}

//--------------------------------
// 設定
//--------------------------------
	
/**
 * @brief 設定ページを取得する。
 */
void UVoicevoxEngineSubsystem::RequestSetting() const
{
	WebInstance->RequestSetting();
}

/**
 * @brief 設定を更新する。
 */
void UVoicevoxEngineSubsystem::RequestSettingPost(EVoicevoxCorsPolicyMode Mode, const FString& AllowOrigin) const
{
	WebInstance->RequestSettingPost(Mode, AllowOrigin);
}

//--------------------------------
// 通信からのコールバック関数
//--------------------------------

/**
 * @brief バリデーションエラー受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveValidationError(FHTTPValidationError Error)
{
	ReceiveValidationErrorNative.Broadcast(Error);
	ReceiveValidationError.Broadcast(Error);
}

/**
 * @brief カナ変換エラー受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveParseKanaError(FParseKanaBadRequestCollapse Error)
{
	ReceiveParseKanaErrorNative.Broadcast(Error);
	ReceiveParseKanaError.Broadcast(Error);
}

/**
 * @brief HTTPステータスエラー受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveHttpStatusError(int HttpStatusCode)
{
	ReceiveHttpStatusErrorNative.Broadcast(HttpStatusCode);
	ReceiveHttpStatusError.Broadcast(HttpStatusCode);
}

/**
 * @brief AudioQuery受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveAudioQuery(FVoicevoxAudioQuery AudioQuery)
{
	ReceiveAudioQueryNative.Broadcast(AudioQuery);
	ReceiveAudioQuery.Broadcast(AudioQuery);
}

/**
 * @brief FrameAudioQuery受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveFrameAudioQuery(FVoicevoxFrameAudioQuery FrameAudioQuery)
{
	ReceiveFrameAudioQueryNative.Broadcast(FrameAudioQuery);
	ReceiveFrameAudioQuery.Broadcast(FrameAudioQuery);
}


/**
 * @brief AccentPhrase配列受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveAccentPhrase(TArray<FVoicevoxAccentPhrase> AccentPhrase)
{
	ReceiveAccentPhraseNative.Broadcast(AccentPhrase);
	ReceiveAccentPhrase.Broadcast(AccentPhrase);
}

/**
 * @brief AccentPhrase配列の再生成受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveAccentPhraseReplace(EReplaceType Type,TArray<FVoicevoxAccentPhrase> AccentPhraseReplace)
{
	ReceiveAccentPhraseReplaceNative.Broadcast(Type,AccentPhraseReplace);
	ReceiveAccentPhraseReplace.Broadcast(Type,AccentPhraseReplace);
}

/**
 * @brief フレームごとのパラメーター受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveSingFrame(ESingFrameType Type, TArray<float> SingFrame)
{
	ReceiveSingFrameNative.Broadcast(Type,SingFrame);
	ReceiveSingFrame.Broadcast(Type,SingFrame);
}

/**
 * @brief Wavデータ受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveWav(TArray<uint8> WavData)
{
	ReceiveWavNative.Broadcast(WavData);
}

/**
 * @brief Zipデータ受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveZip(TArray<uint8> ZipData)
{
	ReceiveZipNative.Broadcast(ZipData);
}

/**
 * @brief モーフィング可リスト受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveMorphableTarget(FMorphableTarget MorphableTarget)
{
	ReceiveMorphableTargetNative.Broadcast(MorphableTarget);
	ReceiveMorphableTarget.Broadcast(MorphableTarget);
}

/**
 * @brief AquesTalk 風記法バリデートチェック結果受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveValidateKana(bool bResult)
{
	ReceiveValidateKanaNative.Broadcast(bResult);
	ReceiveValidateKana.Broadcast(bResult);
}
	
/**
 * @brief スタイル初期化完了受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveInitializeSpeaker()
{
	ReceiveInitializeSpeakerNative.Broadcast();
	ReceiveInitializeSpeaker.Broadcast();
}
	
/**
 * @brief スタイル初期化済み結果受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveIsInitializeSpeaker(bool bResult)
{
	ReceiveIsInitializeSpeakerNative.Broadcast(bResult);
	ReceiveIsInitializeSpeaker.Broadcast(bResult);
}

/**
 * @brief 対応デバイスの一覧受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveSupportedDevices(FVoicevoxSupportedDevices SupportedDevices)
{
	ReceiveSupportedDevicesNative.Broadcast(SupportedDevices);
	ReceiveSupportedDevices.Broadcast(SupportedDevices);
}

/**
 * @brief プリセットリスト取得受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceivePresets(TArray<FVoicevoxPreset> Presets)
{
	ReceivePresetsNative.Broadcast(Presets);
	ReceivePresets.Broadcast(Presets);
}
	
/**
 * @brief プリセット更新完了受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceivePresetUpdate(int PresetId)
{
	ReceivePresetUpdateNative.Broadcast(PresetId);
	ReceivePresetUpdate.Broadcast(PresetId);
}
	
/**
 * @brief プリセット削除完了受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceivePresetDelete()
{
	ReceivePresetDeleteNative.Broadcast();
	ReceivePresetDelete.Broadcast();
}

/**
 * @brief メタ情報一覧受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveMetas(TArray<FVoicevoxMeta> Metas)
{
	ReceiveMetasNative.Broadcast(Metas);
	ReceiveMetas.Broadcast(Metas);
}

/**
 * @brief キャラクター情報受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveSpeakerInfo(FVoicevoxSpeakerInfo SpeakerInfo)
{
	ReceiveSpeakerInfoNative.Broadcast(SpeakerInfo);
	ReceiveSpeakerInfo.Broadcast(SpeakerInfo);
}

/**
 * @brief エンジンバージョン受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveVersion(FString Version)
{
	ReceiveVersionNative.Broadcast(Version);
	ReceiveVersion.Broadcast(Version);
}

/**
 * @brief コアバージョン情報受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveCoreVersions(TArray<FString> Versions)
{
	ReceiveCoreVersionsNative.Broadcast(Versions);
	ReceiveCoreVersions.Broadcast(Versions);
}

/**
 * @brief エンジンマニフェスト取得受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveEngineManifest(FVoicevoxEngineManifest EngineManifest)
{
	ReceiveEngineManifestNative.Broadcast(EngineManifest);
	ReceiveEngineManifest.Broadcast(EngineManifest);
}

/**
 * @brief ユーザー辞書登録一覧受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveUserDict(TMap<FGuid, FVoicevoxRegisteredUserDictWord> Dict)
{
	ReceiveUserDictNative.Broadcast(Dict);
	
	FVoicevoxReceiveUserDict UserDict;
	UserDict.UserDict = Dict;
	ReceiveUserDict.Broadcast(UserDict);
}

/**
 * @brief ユーザー辞書登録一覧受信コールバック関数
 */
void UVoicevoxEngineSubsystem::OnReceiveUserDictWord(FGuid UUID)
{
	ReceiveUserDictWordNative.Broadcast(UUID);
	ReceiveUserDictWord.Broadcast(UUID);
}