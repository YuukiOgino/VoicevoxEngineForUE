// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxEngineOssSubsystem.h
 * @brief VOICEVOX Engine OSSのAPIを実行する基礎Subsystemヘッダーファイル
 * @author Yuuki Ogino
 */
#pragma once

#include "CoreMinimal.h"
#include "VoicevoxUEDefined.h"
#include "VoicevoxHttpApiSubsystem.h"
#include "VoicevoxEngineOssSubsystem.generated.h"

//----------------------------------------------------------------
// DELEGATE
//----------------------------------------------------------------

DECLARE_DELEGATE_OneParam(ReceiveValidationError, FHTTPValidationError);
DECLARE_DELEGATE_OneParam(ReceiveParseKanaError, FParseKanaBadRequestCollapse);
DECLARE_DELEGATE_OneParam(ReceiveHttpStatusError, int);
DECLARE_DELEGATE_OneParam(ReceiveAudioQuery, FVoicevoxAudioQuery);
DECLARE_DELEGATE_OneParam(ReceiveFrameAudioQuery, FVoicevoxFrameAudioQuery);
DECLARE_DELEGATE_OneParam(ReceiveAccentPhrase,TArray<FVoicevoxAccentPhrase>);
DECLARE_DELEGATE_TwoParams(ReceiveAccentPhraseReplace, EReplaceType,TArray<FVoicevoxAccentPhrase>);
DECLARE_DELEGATE_TwoParams(ReceiveSingFrame, ESingFrameType, TArray<float>);
DECLARE_DELEGATE_OneParam(ReceiveWav, TArray<uint8>);
DECLARE_DELEGATE_OneParam(ReceiveZip, TArray<uint8>);
DECLARE_DELEGATE_OneParam(ReceiveMorphableTarget, FMorphableTarget);
DECLARE_DELEGATE_OneParam(ReceiveValidateKana, bool);
DECLARE_DELEGATE(ReceiveInitializeSpeaker);
DECLARE_DELEGATE_OneParam(ReceiveIsInitializeSpeaker, bool);
DECLARE_DELEGATE_OneParam(ReceiveSupportedDevices, FVoicevoxSupportedDevices);
DECLARE_DELEGATE_OneParam(ReceivePresets, TArray<FVoicevoxPreset>);
DECLARE_DELEGATE_OneParam(ReceivePresetUpdate, int);
DECLARE_DELEGATE(ReceivePresetDelete);
DECLARE_DELEGATE_OneParam(ReceiveMetas, TArray<FVoicevoxMeta>);
DECLARE_DELEGATE_OneParam(ReceiveSpeakerInfo, FVoicevoxSpeakerInfo);
DECLARE_DELEGATE_OneParam(ReceiveVersion, FString);
DECLARE_DELEGATE_OneParam(ReceiveCoreVersion, TArray<FString>);
DECLARE_DELEGATE_OneParam(ReceiveEngineManifest, FVoicevoxEngineManifest);
DECLARE_DELEGATE_TwoParams(ReceiveUserDict, TMap<FGuid, FVoicevoxRegisteredUserDictWord>);
DECLARE_DELEGATE_OneParam(ReceiveUserDictWord, FGuid);

/**
 * @class UVoicevoxEngineOssSubsystem
 * @brief VOICEVOX Engine OSSのAPIを実行する基礎Subsystemクラス
 */
UCLASS(Abstract, MinimalAPI)
class UVoicevoxEngineOssSubsystem : public UVoicevoxHttpApiSubsystem
{
	GENERATED_BODY()
	
public:
	
	//----------------------------------------------------------------
	// Variable
	//----------------------------------------------------------------
	
	//--------------------------------
	// デリゲート
	//--------------------------------
	
	//! バリデーションエラーデリゲート
	ReceiveValidationError ReceiveValidationErrorDelegate;
	
	//! 読み仮名パース失敗エラーデリゲート
	ReceiveParseKanaError ReceiveParseKanaErrorDelegate;
	
	//! HTTPステータスエラーデリゲート
	ReceiveHttpStatusError ReceiveHttpStatusErrorDelegate;
	
	//! AudioQuery取得デリゲート
	ReceiveAudioQuery ReceiveAudioQueryDelegate;
	
	//! FrameAudioQuery取得デリゲート
	ReceiveFrameAudioQuery ReceiveFrameAudioQueryDelegate;
	
	//! AccentPhrase取得デリゲート
	ReceiveAccentPhrase ReceiveAccentPhraseDelegate;
	
	//! AccentPhrase変換値取得デリゲート
	ReceiveAccentPhraseReplace ReceiveAccentPhraseReplaceDelegate;
	
	//! フレームごとのパラメーター取得デリゲート
	ReceiveSingFrame ReceiveSingFrameDelegate;
	
	//! Wavファイル取得デリゲート
	ReceiveWav ReceiveWavDelegate;
	
	//! Zipファイル取得デリゲート
	ReceiveZip ReceiveZipDelegate;
	
	//! モーフィング可リスト取得デリゲート
	ReceiveMorphableTarget ReceiveMorphableTargetDelegate;
	
	//! AquesTalk 風記法バリデートチェック結果デリゲート
	ReceiveValidateKana ReceiveValidateKanaDelegate;
	
	//! スタイル初期化完了デリゲート
	ReceiveInitializeSpeaker ReceiveInitializeSpeakerDelegate;
	
	//! スタイル初期化済み結果デリゲート
	ReceiveIsInitializeSpeaker ReceiveIsInitializeSpeakerDelegate;
	
	//! サポートデバイス取得デリゲート
	ReceiveSupportedDevices ReceiveSupportedDevicesDelegate;
	
	//! プリセットリスト取得デリゲート
	ReceivePresets ReceivePresetsDelegate;
	
	//! プリセット更新完了取得デリゲート
	ReceivePresetUpdate ReceivePresetUpdateDelegate;
	
	//! プリセット削除完了デリゲート
	ReceivePresetDelete ReceivePresetDeleteDelegate;
	
	//! メタ情報取得デリゲート
	ReceiveMetas ReceiveMetasDelegate;
	
	//! キャラクターの追加情報取得デリゲート
	ReceiveSpeakerInfo ReceiveSpeakerInfoDelegate;
	
	//! エンジンバージョン取得デリゲート
	ReceiveVersion ReceiveVersionDelegate;
	
	//! コアバージョン取得デリゲート
	ReceiveCoreVersion ReceiveCoreVersionDelegate;
	
	//! エンジンマニフェスト取得デリゲート
	ReceiveEngineManifest ReceiveEngineManifestDelegate;
	
	//! ユーザー辞書登録一覧取得デリゲート
	ReceiveUserDict ReceiveUserDictDelegate;
	
	//! ユーザー辞書登録完了デリゲート
	ReceiveUserDictWord ReceiveUserDictWordDelegate;
	
protected:
	
	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------
	
	//--------------------------------
	// コンストラクタ
	//--------------------------------
	
	/**
	 * @brief コンストラクタ
	 */
	explicit UVoicevoxEngineOssSubsystem(const TMap<EVoicevoxHttpApi, FString>& Overrides):UVoicevoxHttpApiSubsystem(Overrides){}
	
public:
	
	/**
	 * @brief コンストラクタ
	 */
	UVoicevoxEngineOssSubsystem() = default;
	
	//--------------------------------
	// クエリ作成
	//--------------------------------
	
	/**
	 * @brief 音声合成用のクエリを作成する
	 * @param[in] StyleId スタイルID
	 * @param[in] Message 音声データに変換するtextデータ
	 * @param[in] bEnableKatakanaEnglish 辞書に登録されていない英単語を自然にカタカナ読みするか。 
	 */
	VOICEVOXUECORE_API virtual void RequestAudioQuery(VoicevoxStyleId StyleId, const FString& Message, bool bEnableKatakanaEnglish=true) override;
	
	/**
	 * @brief 音声合成用のクエリをプリセットを用いて作成する
	 * @param[in] PresetId プリセットID
	 * @param[in] Message 音声データに変換するtextデータ
	 * @param[in] bEnableKatakanaEnglish 辞書に登録されていない英単語を自然にカタカナ読みするか。 
	 */
	VOICEVOXUECORE_API virtual void RequestAudioQueryFromPreset(int PresetId, const FString& Message, bool bEnableKatakanaEnglish=true) override;
	
	/**
	 * @brief 楽譜から歌唱音声合成用のクエリを作成する。
	 *
	 * @param [in] Score  楽譜情報
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 */
	VOICEVOXUECORE_API virtual void RequestSingFrameAudioQuery(FVoicevoxScore Score, VoicevoxStyleId StyleId) override;
	
	//--------------------------------
	// クエリ編集
	//--------------------------------
	
	/**
	 * @brief 日本語テキストから、AccentPhrase (アクセント句)の配列を生成する。
	 * @param [in] StyleId スタイルID
	 * @param [in] Text 音声データに変換する日本語テキスト
	 * @param [in] bKana AquesTalk形式のkanaとしてテキストを解釈する
	 * @param[in] bEnableKatakanaEnglish 辞書に登録されていない英単語を自然にカタカナ読みするか。 
	 */
	VOICEVOXUECORE_API virtual void RequestAccentPhrases(VoicevoxStyleId StyleId, const FString& Text, bool bKana, bool bEnableKatakanaEnglish=true) override;
	
	/**
	 * @brief AccentPhraseの配列の指定パラメータを、特定の声で生成しなおす。
	 * @param [in] ReplaceType 実行する再生成APIのタイプ
	 * @param [in] AccentPhrases AccentPhraseの配列
	 * @param [in] StyleId スタイルID
	 */
	VOICEVOXUECORE_API virtual void RequestReplaceMora(EReplaceType ReplaceType, TArray<FVoicevoxAccentPhrase> AccentPhrases, VoicevoxStyleId StyleId) override;
	
	/**
	 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとのパラメーターを生成する。
	 *
	 * @param [in] Type 取得するパラメータータイプ
	 * @param [in] Score 楽譜情報
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 */
	VOICEVOXUECORE_API virtual void RequestSingFrame(ESingFrameType Type, const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, VoicevoxStyleId StyleId) override;
	
	//--------------------------------
	// 音声合成
	//--------------------------------
	
	/**
	 * @brief AudioQueryを音声データに変換する。
	 * @param[in] AudioQuery AudioQuery
	 * @param[in] StyleId スタイルID
	 * @param[in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 */
	VOICEVOXUECORE_API virtual void RequestSynthesis(const FVoicevoxAudioQuery& AudioQuery, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak) override;
	
	/**
	 * @brief AudioQueryを音声データに変換する。(キャンセル可能)
	 * @param[in] AudioQuery AudioQuery
	 * @param[in] StyleId スタイルID
	 * @param[in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 */
	VOICEVOXUECORE_API virtual void RequestSynthesisCancellable(const FVoicevoxAudioQuery& AudioQuery, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak) override;

	/**
	 * @brief 複数まとめて音声合成する
	 * @param[in] AudioQueryList AudioQueryの配列
	 * @param[in] StyleId スタイルID
	 * @param[in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 */
	VOICEVOXUECORE_API virtual void RequestMultiSynthesis(const TArray<FVoicevoxAudioQuery>& AudioQueryList, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak) override;	
	
	/**
	 * @brief ストリーミングで音声合成を実行
	 * @param [in] AudioQuery AudioQuery
	 * @param [in] StyleId スタイルID
	 * @param [in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 * @param [in] StartOffset  音声の開始位置
	 * @param [in] SegmentLength 一度に合成する音声の長さ
	 */
	VOICEVOXUECORE_API virtual void RequestStreamingSynthesis(const FVoicevoxAudioQuery& AudioQuery, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak, float StartOffset=0.0f, float SegmentLength=0.3f) override;
	
	/**
	 * @brief 歌唱音声合成を行う。
	 *
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID
	 */
	VOICEVOXUECORE_API virtual void RequestFrameSynthesis(const FVoicevoxFrameAudioQuery& FrameAudioQuery, VoicevoxStyleId StyleId) override;
	
	/**
	 * @brief 指定されたベーススタイルに対してエンジン内の各キャラクターがモーフィング機能を利用可能か取得
	 * @param [in] StyleIds ベーススタイルIDのリスト
	 */
	VOICEVOXUECORE_API virtual void RequestMorphableTargets(TArray<int> StyleIds) override;
	
	/**
	 * @brief 指定された2種類のスタイルで音声を合成、指定した割合でモーフィングした音声を取得
	 * @param [in] AudioQuery : AudioQuery
	 * @param [in] BaseSpeaker :  基本のStyleID
	 * @param [in] TargetSpeaker : モーフィングのStyleID
	 * @param [in] MorphRate :モーフィングの割合
	 * @param [in] bEnableInterrogativeUpspeak : 疑問文の調整を有効にする
	 */
	VOICEVOXUECORE_API virtual void RequestSynthesisMorphing(const FVoicevoxAudioQuery& AudioQuery, VoicevoxStyleId BaseSpeaker, 
		VoicevoxStyleId TargetSpeaker, float MorphRate, bool bEnableInterrogativeUpspeak) override;
	
	//--------------------------------
	// その他
	//--------------------------------

	/**
	 * @brief base64エンコードされたwavデータを一纏めにし、wavファイルで取得
	 * @param WavDataBase64List : base64エンコードされたWavデータの文字列
	 */
	VOICEVOXUECORE_API virtual void RequestConnectWaves(TArray<FString> WavDataBase64List) override;
	
	/**
	 * @brief テキストがAquesTalk 風記法に従っているかどうかを判定します。
	 * @param[in] Text 判定する対象の文字列
	 */
	VOICEVOXUECORE_API virtual void RequestValidateKana(const FString& Text) override;
	
	/**
	 * @brief 指定されたスタイルを初期化します。
	 * @param [in] StyleId : スタイルID
	 * @param [in] bSkipReInit : 既に初期化済みのスタイルの再初期化をスキップするかどうか 
	 */
	VOICEVOXUECORE_API virtual void RequestInitializeSpeaker(VoicevoxStyleId StyleId, bool bSkipReInit) override;
	
	/**
	 * @brief 指定されたスタイルが初期化されているかどうかを取得。
	 * @param [in] StyleId : スタイルID
	 */
	VOICEVOXUECORE_API virtual void RequestIsInitializedSpeaker(VoicevoxStyleId StyleId) override;
	
	/**
	 * @brief 対応デバイスの一覧を取得
	 */
	VOICEVOXUECORE_API virtual void RequestSupportedDevices() override;
	
	/**
	 * @brief エンジンが保持しているプリセットの設定を取得
	 */
	VOICEVOXUECORE_API virtual void RequestPresets() override;

	/**
	 * @brief 新しいプリセットを追加
	 * @param [in] Preset : プリセット情報 
	 */
	VOICEVOXUECORE_API virtual void RequestAddPreset(FVoicevoxPreset& Preset) override;

	/**
	 * @brief 既存のプリセットを更新
	 * @param Preset : プリセット情報
	 */
	VOICEVOXUECORE_API virtual void RequestUpdatePreset(FVoicevoxPreset& Preset) override;

	/**
	 * @brief 既存のプリセットを削除
	 * @param [int] ID : 削除するプリセットのプリセットID
	 */
	VOICEVOXUECORE_API virtual void RequestDeletePreset(int ID) override;
	
	/**
	 * @brief 喋れるキャラクターの情報の一覧を取得
	 */
	VOICEVOXUECORE_API virtual void RequestSpeakers() override;
	
	/**
	 * @brief UUID で指定された喋れるキャラクターの情報を取得
	 * @param [in] SpeakerUuid キャラクターのUUID
	 * @param [in] Format 画像や音声の形式　base64かurl
	 */
	VOICEVOXUECORE_API virtual void RequestSpeakerInfo(FString SpeakerUuid, EVoicevoxResourceFormat Format=EVoicevoxResourceFormat::base64) override;
	
	/**
	 * @brief 歌えるキャラクターの情報の一覧を取得
	 */
	VOICEVOXUECORE_API virtual void RequestSingers() override;
	
	/**
	 * @brief UUID で指定された歌えるキャラクターの情報を取得
	 * @param [in] SpeakerUuid キャラクターのUUID
	 * @param [in] Format 画像や音声の形式　base64かurl
	 */
	VOICEVOXUECORE_API virtual void RequestSingerInfo(FString SpeakerUuid, EVoicevoxResourceFormat Format=EVoicevoxResourceFormat::base64) override;
	
	/**
	 * @brief エンジンのバージョンを取得
	 */
	VOICEVOXUECORE_API virtual void RequestVersion() override;
	
	/**
	 * @brief 利用可能なコアのバージョン一覧を取得
	 */
	VOICEVOXUECORE_API virtual void RequestCoreVersions() override;
	
	/**
	 * @brief エンジンマニフェストを取得
	 */
	VOICEVOXUECORE_API virtual void RequestEngineManifest() override;
	
	/**
	 * @brief ポータルページを返す。
	 */
	VOICEVOXUECORE_API virtual void RequestPortalPage() override;
	
	//--------------------------------
	// ユーザー辞書
	//--------------------------------
	
	/**
	 * @brief ユーザー辞書に登録されている単語の一覧を取得する。
	 */
	VOICEVOXUECORE_API virtual void RequestUserDict() override;
	
	/**
	 * @brief ユーザー辞書に単語を追加する。
	 *
	 * @param [in] Word 追加する単語
	 */
	VOICEVOXUECORE_API virtual void RequestUserDictWord(const FVoicevoxCoreUserDictWord Word) override;
	
	/**
	 * @brief ユーザー辞書の単語を更新する。
	 *
	 * @param [in] WordUuid 更新する単語のUUID
	 * @param [in] Word 新しい単語のデータ
	 */
	VOICEVOXUECORE_API virtual void RequestUserDictWordPut(const FGuid& WordUuid, const FVoicevoxCoreUserDictWord Word) override;

	/**
	 * @brief ユーザー辞書から単語を削除する。
	 *
	 * @param [in] WordUuid 削除する単語のUUID
	 */
	VOICEVOXUECORE_API virtual void RequestUserDictWordDelete(const FGuid& WordUuid) override;
	
	/**
	 * @brief ユーザー辞書をインポートする。
	 * @param [in] UserDict ユーザー辞書
	 * @param [in] bOverride 重複したエントリがあった場合、上書きするかどうか
	 */
	VOICEVOXUECORE_API virtual void RequestImportUserDict(TMap<FGuid, FVoicevoxRegisteredUserDictWord> UserDict, const bool bOverride) override;
	
	//--------------------------------
	// 設定
	//--------------------------------
	
	/**
	 * @brief 設定ページを取得する。
	 */
	VOICEVOXUECORE_API virtual void RequestSetting() override;
	
	/**
	 * @brief 設定を更新する。
	 * @param [in] Mode : CORSの許可モード
	 * @param [in] AllowOrigin : 許可するオリジンを指定。スペースで区切ることで複数指定可。
	 */
	VOICEVOXUECORE_API virtual void RequestSettingPost(EVoicevoxCorsPolicyMode Mode, FString AllowOrigin) override;
	
	//--------------------------------
	// VOICEVOX Engine Property関連
	//--------------------------------
	
	/**
	 * @brief VOICEVOX Engineの名前取得
	 * @return VOICEVOX Engineの名前取得
	 */
	VOICEVOXUECORE_API virtual FString GetVoicevoxEngineName() { return TEXT(""); }
	
protected:
	
	//--------------------------------	
	// VOICEVOX Web Error関連
	//--------------------------------
	
	/**
	 * @brief エラー結果を通知
	 * @param [in] JsonString : サーバーから受け取ったエラーのJSON文字列
	 */
	VOICEVOXUECORE_API void VoicevoxErrorResultNotification(const FString& JsonString) const;
	
	/**
	 * @brief 読み仮名のパース失敗エラー結果を通知
	 * @param [in] JsonString : サーバーから受け取ったエラーのJSON文字列
	 */
	VOICEVOXUECORE_API void VoicevoxErrorParseKanaResultNotification(const FString& JsonString) const;
};
