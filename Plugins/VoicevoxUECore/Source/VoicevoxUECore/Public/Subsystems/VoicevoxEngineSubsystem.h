// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxEngineSubsystem.h
 * @brief  各VOICEVOX EngineのHTTP APIを呼び出すSubsystemヘッダーファイル
 * @author Yuuki Ogino
 */
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/EngineSubsystem.h"
#include "VoicevoxWebApiObject.h"
#include "VoicevoxEngineSubsystem.generated.h"

//----------------------------------------------------------------
// DELEGATE
//----------------------------------------------------------------

DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveValidationErrorNative, FHTTPValidationError);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveParseKanaErrorNative, FParseKanaBadRequestCollapse);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveHttpStatusErrorNative, int);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveAudioQueryNative, FVoicevoxAudioQuery);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveFrameAudioQueryNative, FVoicevoxFrameAudioQuery);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveAccentPhraseNative,TArray<FVoicevoxAccentPhrase>);
DECLARE_MULTICAST_DELEGATE_TwoParams(FReceiveAccentPhraseReplaceNative, EReplaceType,TArray<FVoicevoxAccentPhrase>);
DECLARE_MULTICAST_DELEGATE_TwoParams(FReceiveSingFrameNative, ESingFrameType, TArray<float>);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveWavNative, TArray<uint8>);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveZipNative, TArray<uint8>);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveMorphableTargetNative, FMorphableTarget);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveValidateKanaNative, bool);
DECLARE_MULTICAST_DELEGATE(FReceiveInitializeSpeakerNative);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveIsInitializeSpeakerNative, bool);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveSupportedDevicesNative, FVoicevoxSupportedDevices);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceivePresetsNative, TArray<FVoicevoxPreset>);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceivePresetUpdateNative, int);
DECLARE_MULTICAST_DELEGATE(FReceivePresetDeleteNative);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveMetasNative, TArray<FVoicevoxMeta>);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveSpeakerInfoNative, FVoicevoxSpeakerInfo);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveVersionNative, FString);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveCoreVersionsNative, TArray<FString>);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveEngineManifestNative, FVoicevoxEngineManifest);
DECLARE_MULTICAST_DELEGATE_TwoParams(FReceiveUserDictNative, TMap<FGuid, FVoicevoxRegisteredUserDictWord>);
DECLARE_MULTICAST_DELEGATE_OneParam(FReceiveUserDictWordNative, FGuid);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveValidationError, FHTTPValidationError, ValidationError);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveParseKanaError, FParseKanaBadRequestCollapse, ParseKanaError);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveHttpStatusError, int, HttpStatus);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveAudioQuery, FVoicevoxAudioQuery, AudioQuery);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveFrameAudioQuery, FVoicevoxFrameAudioQuery, FrameAudioQuery);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveAccentPhrase,const TArray<FVoicevoxAccentPhrase>&, AccentPhrase);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FReceiveAccentPhraseReplace, EReplaceType, Type, TArray<FVoicevoxAccentPhrase>, AccentPhraseReplace);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FReceiveSingFrame, ESingFrameType, Type, const TArray<float>&, SingFrame);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveUserDict, FVoicevoxReceiveUserDict, UserDict);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveMorphableTarget, FMorphableTarget, MorphableTarget);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveValidateKana, bool, Result);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FReceiveInitializeSpeaker);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveIsInitializeSpeaker, bool, Result);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveSupportedDevices, FVoicevoxSupportedDevices, SupportedDevices);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceivePresets, const TArray<FVoicevoxPreset>&, Presets);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceivePresetUpdate, int, PresetId);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FReceivePresetDelete);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveMetas, const TArray<FVoicevoxMeta>&, Metas);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveSpeakerInfo, FVoicevoxSpeakerInfo, SpeakerInfo);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveVersion, FString, Version);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveEngineManifest, FVoicevoxEngineManifest, VoicevoxEngineManifest);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveCoreVersions, const TArray<FString>&, Versions);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReceiveUserDictWord, FGuid, UUID);

//----------------------------------------------------------------
// class
//----------------------------------------------------------------

class UVoicevoxWebApiObject;

/**
 * @class UVoicevoxEngineSubsystem
 * @brief 各VOICEVOX EngineのAPIを呼び出すEngineSubsystemクラス
 */
UCLASS()
class VOICEVOXUECORE_API UVoicevoxEngineSubsystem : public UEngineSubsystem
{
	GENERATED_BODY()
	
	//----------------------------------------------------------------
	// friend class
	//----------------------------------------------------------------
	
	friend class UVoicevoxWebApiObject;
	
	//----------------------------------------------------------------
	// Variable
	//----------------------------------------------------------------	
	
	//! VoicevoxNativeCoreSubsystem管理インスタンス 
	UPROPERTY()
	TObjectPtr<UVoicevoxWebApiObject> WebInstance;
	
public:

	//--------------------------------
	// デリゲート
	//--------------------------------
	
	//--------------
	// c++
	//--------------
	
	//! バリデーションエラーデリゲート(c++)
	FReceiveValidationErrorNative ReceiveValidationErrorNative;
	
	//! 読み仮名パース失敗エラーデリゲート(c++)
	FReceiveParseKanaErrorNative ReceiveParseKanaErrorNative;
	
	//! HTTPステータスエラーデリゲート
	FReceiveHttpStatusErrorNative ReceiveHttpStatusErrorNative;
	
	//! AudioQuery取得デリゲート(c++)
	FReceiveAudioQueryNative ReceiveAudioQueryNative;
	
	//! FrameAudioQuery取得デリゲート(c++)
	FReceiveFrameAudioQueryNative ReceiveFrameAudioQueryNative;
	
	//! AccentPhrase取得デリゲート(c++)
	FReceiveAccentPhraseNative ReceiveAccentPhraseNative;
	
	//! AccentPhrase変換値取得デリゲート(c++)
	FReceiveAccentPhraseReplaceNative ReceiveAccentPhraseReplaceNative;
	
	//! フレームごとのパラメーター取得デリゲート(c++)
	FReceiveSingFrameNative ReceiveSingFrameNative;
	
	//! Wavファイル取得デリゲート(c++)
	FReceiveWavNative ReceiveWavNative;
	
	//! Zipファイル取得デリゲート(c++)
	FReceiveZipNative ReceiveZipNative;
	
	//! モーフィング可能リスト取得デリゲート(c++)
	FReceiveMorphableTargetNative ReceiveMorphableTargetNative;
	
	//! AquesTalk 風記法バリデートチェック結果デリゲート(c++)
	FReceiveValidateKanaNative ReceiveValidateKanaNative;
	
	//! スタイル初期化完了デリゲート(c++)
	FReceiveInitializeSpeakerNative ReceiveInitializeSpeakerNative;
	
	//! スタイル初期化済み結果デリゲート(c++)
	FReceiveIsInitializeSpeakerNative ReceiveIsInitializeSpeakerNative;
	
	//! サポートデバイス取得デリゲート(c++)
	FReceiveSupportedDevicesNative ReceiveSupportedDevicesNative;
	
	//! プリセットリスト取得デリゲート(c++)
	FReceivePresetsNative ReceivePresetsNative;
	
	//! プリセット更新完了取得デリゲート(c++)
	FReceivePresetUpdateNative ReceivePresetUpdateNative;
	
	//! プリセット削除完了デリゲート(c++)
	FReceivePresetDeleteNative ReceivePresetDeleteNative;	
	
	//! メタ情報取得デリゲート(c++)
	FReceiveMetasNative ReceiveMetasNative;
	
	//! キャラクターの追加情報取得デリゲート(c++)
	FReceiveSpeakerInfoNative ReceiveSpeakerInfoNative;
	
	//! エンジンバージョン取得デリゲート(c++)
	FReceiveVersionNative ReceiveVersionNative;
	
	//! コアバージョン情報取得デリゲート(c++)
	FReceiveCoreVersionsNative ReceiveCoreVersionsNative;
	
	//! エンジンマニフェスト取得デリゲート(c++)
	FReceiveEngineManifestNative ReceiveEngineManifestNative;
	
	//! ユーザー辞書登録一覧取得デリゲート(c++)
	FReceiveUserDictNative ReceiveUserDictNative;
	
	//! ユーザー辞書登録完了デリゲート(c++)
	FReceiveUserDictWordNative ReceiveUserDictWordNative;
	
	//--------------
	// blueprint
	//--------------
	
	//! バリデーションエラーデリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveValidationError ReceiveValidationError;
	
	//! 読み仮名パース失敗エラーデリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveParseKanaError ReceiveParseKanaError;
	
	//! HTTPステータスエラーデリゲート
	UPROPERTY(BlueprintAssignable)
	FReceiveHttpStatusError ReceiveHttpStatusError;
	
	//! AudioQuery取得デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveAudioQuery ReceiveAudioQuery;
	
	//! FrameAudioQuery取得デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveFrameAudioQuery ReceiveFrameAudioQuery;
	
	//! AccentPhrase取得デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveAccentPhrase ReceiveAccentPhrase;
	
	//! AccentPhrase変換値取得デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveAccentPhraseReplace ReceiveAccentPhraseReplace;
	
	//! フレームごとのパラメーター取得デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveSingFrame ReceiveSingFrame;
	
	//! モーフィング可能リスト取得デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveMorphableTarget ReceiveMorphableTarget;
	
	//! AquesTalk 風記法バリデートチェック結果デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveValidateKana ReceiveValidateKana;
	
	//! スタイル初期化完了デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveInitializeSpeaker ReceiveInitializeSpeaker;
	
	//! スタイル初期化済み結果デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveIsInitializeSpeaker ReceiveIsInitializeSpeaker;
	
	//! サポートデバイス取得デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveSupportedDevices ReceiveSupportedDevices;
	
	//! プリセットリスト取得デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceivePresets ReceivePresets;
	
	//! プリセット更新完了取得デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceivePresetUpdate ReceivePresetUpdate;
	
	//! プリセット削除完了デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceivePresetDelete ReceivePresetDelete;		
	
	//! メタ情報取得デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveMetas ReceiveMetas;
	
	//! キャラクターの追加情報取得デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveSpeakerInfo ReceiveSpeakerInfo;
	
	//! エンジンバージョン取得デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveVersion ReceiveVersion;
	
	//! コアバージョン情報取得デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveCoreVersions ReceiveCoreVersions;	
	
	//! エンジンマニフェスト取得デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveEngineManifest ReceiveEngineManifest;
	
	//! ユーザー辞書登録一覧取得デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveUserDict ReceiveUserDict;
	
	//! ユーザー辞書登録完了デリゲート(blueprint)
	UPROPERTY(BlueprintAssignable)
	FReceiveUserDictWord ReceiveUserDictWord;
	
	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------
	
	//--------------------------------
	// Subsystem管理インスタンス初期化
	//--------------------------------
	
	/**
	 * @brief VoicevoxWebApiSubsystem管理インスタンスの初期化処理実行
	 */
	void WebInitialize() const;
	
	//--------------------------------
	// override
	//--------------------------------
	
	/**
	 * @brief Initialize
	 */
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/**
	 * @brief Deinitialize
	 */
	virtual void Deinitialize() override;
	
	//--------------------------------
	// 通信設定関連
	//--------------------------------
	
	/**
	 * @brief 接続先のURLをセットする
	 * @param NewBaseUrl : 接続先のURL
	 * @param EngineName : 更新するプラグイン名
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxSetBaseUrl"))
	void SetBaseUrl(const FString& NewBaseUrl, const FString& EngineName) const;
	
	/**
	 * @brief 使用するVOICEVOX COREバージョンをセットする
	 * @param Version : 使用するVOICEVOX COREバージョン（デフォルトは空欄「サーバー側のデフォルト使用」）
	 * @param EngineName : 更新するプラグイン名
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxSetVoicevoxCoreVersion"))
	void SetCoreVersion(const FString& Version, const FString& EngineName) const;
	
	/**
	 * @brief タイムアウト秒数をセットする
	 * @param Secs  : タイムアウト秒数（デフォルトは120秒）
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxSetTimeOut"))
	void SetTimeOut(const float Secs) const;	
	
	//--------------------------------
	// クエリ作成
	//--------------------------------
	
	/**
	 * @brief 音声合成用のクエリを作成する
	 * @param[in] StyleId スタイルID
	 * @param[in] Message 音声データに変換するtextデータ
	 * @param[in] bEnableKatakanaEnglish 辞書に登録されていない英単語を自然にカタカナ読みするか。 
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestAudioQuery"))
	void RequestAudioQuery(int StyleId, const FString& Message, bool bEnableKatakanaEnglish=true) const;
	
	/**
	 * @brief 音声合成用のクエリをプリセットを用いて作成する
	 * @param[in] PresetId プリセットID
	 * @param[in] Message 音声データに変換するtextデータ
	 * @param[in] bEnableKatakanaEnglish 辞書に登録されていない英単語を自然にカタカナ読みするか。 
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestAudioQueryFromPreset"))
	void RequestAudioQueryFromPreset(int PresetId, const FString& Message, bool bEnableKatakanaEnglish=true) const;
	
	/**
	 * @brief 楽譜から歌唱音声合成用のクエリを作成する。
	 *
	 * @param [in] Score  楽譜情報
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestSingFrameAudioQuery"))
	void RequestSingFrameAudioQuery(const FVoicevoxScore& Score, int StyleId) const;
	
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
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestAccentPhrases"))	
	void RequestAccentPhrases(int StyleId, const FString& Text, bool bKana, bool bEnableKatakanaEnglish=true) const;
	
	/**
	 * @brief AccentPhraseの配列の指定パラメータを、特定の声で生成しなおす。
	 * @param [in] ReplaceType 実行する再生成APIのタイプ
	 * @param [in] AccentPhrases AccentPhraseの配列
	 * @param [in] StyleId スタイルID
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestReplaceMora"))
	void RequestReplaceMora(EReplaceType ReplaceType, const TArray<FVoicevoxAccentPhrase>& AccentPhrases, int StyleId) const;
	
	/**
	 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとのパラメーターを生成する。
	 *
	 * @param [in] Type 取得するパラメータータイプ
	 * @param [in] Score 楽譜情報
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestSingFrame"))	
	void RequestSingFrame(ESingFrameType Type, const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, int StyleId) const;
	
	//--------------------------------
	// 音声合成
	//--------------------------------
	
	/**
	 * @brief AudioQueryを音声データに変換する。
	 * @param[in] AudioQuery AudioQuery
	 * @param[in] StyleId スタイルID
	 * @param[in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 */
	void RequestSynthesis(const FVoicevoxAudioQuery& AudioQuery, int StyleId, bool bEnableInterrogativeUpspeak) const;
	
	/**
	 * @brief AudioQueryを音声データに変換する。(キャンセル可能)
	 * @param[in] AudioQuery AudioQuery
	 * @param[in] StyleId スタイルID
	 * @param[in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 */
	void RequestSynthesisCancellable(const FVoicevoxAudioQuery& AudioQuery, int StyleId, bool bEnableInterrogativeUpspeak) const;
	
	/**
	 * @brief 複数まとめて音声合成する
	 * @param[in] AudioQueryList AudioQueryの配列
	 * @param[in] StyleId スタイルID
	 * @param[in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 */
	void RequestMultiSynthesis(const TArray<FVoicevoxAudioQuery>& AudioQueryList, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak) const;
	
	/**
	 * @brief ストリーミングで音声合成を実行
	 * @param [in] AudioQuery AudioQuery
	 * @param [in] StyleId スタイルID
	 * @param [in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 * @param [in] StartOffset  音声の開始位置
	 * @param [in] SegmentLength 一度に合成する音声の長さ
	 */
	void RequestStreamingSynthesis(const FVoicevoxAudioQuery& AudioQuery, VoicevoxStyleId StyleId, 
		bool bEnableInterrogativeUpspeak, float StartOffset=0.0f, float SegmentLength=0.3f) const;
	
	/**
	 * @brief 歌唱音声合成を行う。
	 *
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID
	 */
	void RequestFrameSynthesis(const FVoicevoxFrameAudioQuery& FrameAudioQuery, int StyleId) const;
	
	/**
	 * @brief 指定されたベーススタイルに対してエンジン内の各キャラクターがモーフィング機能を利用可能か取得
	 * @param [in] StyleIds ベーススタイルIDのリスト
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestMorphableTargets"))	
	void RequestMorphableTargets(const TArray<int>& StyleIds) const;	
	
	/**
	 * @brief 指定された2種類のスタイルで音声を合成、指定した割合でモーフィングした音声を取得
	 * @param [in] AudioQuery : AudioQuery
	 * @param [in] BaseSpeaker :  基本のStyleID
	 * @param [in] TargetSpeaker : モーフィングのStyleID
	 * @param [in] MorphRate :モーフィングの割合
	 * @param [in] bEnableInterrogativeUpspeak : 疑問文の調整を有効にする
	 */
	void RequestSynthesisMorphing(const FVoicevoxAudioQuery& AudioQuery, int BaseSpeaker, 
		int TargetSpeaker, float MorphRate, bool bEnableInterrogativeUpspeak) const;
	
	//--------------------------------
	// その他
	//--------------------------------

	/**
	 * @brief base64エンコードされたwavデータを一纏めにし、wavファイルで取得
	 * @param WavDataList : Wavデータのリスト
	 */
	void RequestConnectWaves(TArray<TArray<uint8>> WavDataList) const;
	
	/**
	 * @brief テキストがAquesTalk 風記法に従っているかどうかを判定します。
	 * @param[in] Text 判定する対象の文字列
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestValidateKana"))	
	void RequestValidateKana(const FString& Text) const;
	
	/**
	 * @brief 指定されたスタイルを初期化します。
	 * @param [in] StyleId : スタイルID
	 * @param [in] bSkipReInit : 既に初期化済みのスタイルの再初期化をスキップするかどうか 
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestInitializeSpeaker"))	
	void RequestInitializeSpeaker(int StyleId, bool bSkipReInit) const;	
	
	/**
	 * @brief 指定されたスタイルが初期化されているかどうかを取得。
	 * @param [in] StyleId : スタイルID
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestIsInitializedSpeaker"))	
	void RequestIsInitializedSpeaker(int StyleId) const;	
	
	/**
	 * @brief 対応デバイスの一覧を取得
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestSupportedDevices"))		
	void RequestSupportedDevices() const;
	
	/**
	 * @brief エンジンが保持しているプリセットの設定を取得
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestPresets"))			
	void RequestPresets() const;

	/**
	 * @brief 新しいプリセットを追加
	 * @param [in] Preset : プリセット情報 
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestAddPreset"))			
	void RequestAddPreset(FVoicevoxPreset& Preset) const;

	/**
	 * @brief 既存のプリセットを更新
	 * @param Preset : プリセット情報
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestUpdatePreset"))			
	void RequestUpdatePreset(FVoicevoxPreset& Preset) const;

	/**
	 * @brief 既存のプリセットを削除
	 * @param [int] ID : 削除するプリセットのプリセットID
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestDeletePreset"))			
	void RequestDeletePreset(int ID) const;		
	
	/**
	 * @brief 喋れるキャラクターの情報の一覧を取得
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestSpeakers"))		
	void RequestSpeakers() const;
	
	/**
	 * @brief UUID で指定された喋れるキャラクターの情報を取得
	 * @param [in] SpeakerUuid キャラクターのUUID
	 * @param [in] Format 画像や音声の形式　base64かurl
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestSpeakerInfo"))	
	void RequestSpeakerInfo(const FString& SpeakerUuid, EVoicevoxResourceFormat Format=EVoicevoxResourceFormat::base64) const;	
	
	/**
	 * @brief 歌えるキャラクターの情報の一覧を取得
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestSingers"))		
	void RequestSingers() const;
	
	/**
	 * @brief UUID で指定された歌えるキャラクターの情報を取得
	 * @param [in] SpeakerUuid キャラクターのUUID
	 * @param [in] Format 画像や音声の形式　base64かurl
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestSingerInfo"))	
	void RequestSingerInfo(const FString& SpeakerUuid, EVoicevoxResourceFormat Format=EVoicevoxResourceFormat::base64) const;	
	
	/**
	 * @brief エンジンのバージョンを取得
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestVersion"))
	void RequestVersion() const;
	
	/**
	 * @brief 利用可能なコアのバージョン一覧を取得
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestCoreVersions"))
	void RequestCoreVersions() const;
	
	/**
	 * @brief エンジンマニフェストを取得
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestEngineManifest"))
	void RequestEngineManifest() const;	
	
	/**
	 * @brief ポータルページを返す。
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestPortalPage"))	
	void RequestPortalPage() const;		
	
	//--------------------------------
	// ユーザー辞書
	//--------------------------------
	
	/**
	 * @brief ユーザー辞書に登録されている単語の一覧を取得する。
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestUserDict"))
	void RequestUserDict() const;
	
	/**
	 * @brief ユーザー辞書に単語を追加する。
	 *
	 * @param [in] Word 追加する単語
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestUserDictWord"))
	void RequestUserDictWord(const FVoicevoxCoreUserDictWord& Word) const;
	
	/**
	 * @brief ユーザー辞書の単語を更新する。
	 *
	 * @param [in] WordUuid 更新する単語のUUID
	 * @param [in] Word 新しい単語のデータ
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestUserDictWordPut"))
	void RequestUserDictWordPut(const FGuid& WordUuid, const FVoicevoxCoreUserDictWord& Word) const;

	/**
	 * @brief ユーザー辞書から単語を削除する。
	 *
	 * @param [in] WordUuid 削除する単語のUUID
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestUserDictWordDelete"))
	void RequestUserDictWordDelete(const FGuid& WordUuid) const;
	
	/**
	 * @brief ユーザー辞書をインポートする。
	 * @param [in] UserDict ユーザー辞書
	 * @param [in] bOverride 重複したエントリがあった場合、上書きするかどうか
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestImportUserDict"))
	void RequestImportUserDict(const TMap<FGuid, FVoicevoxRegisteredUserDictWord>& UserDict, const bool bOverride) const;
	
	//--------------------------------
	// 設定
	//--------------------------------
	
	/**
	 * @brief 設定ページを取得する。
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestSetting"))
	void RequestSetting() const;
	
	/**
	 * @brief 設定を更新する。
	 * @param [in] Mode : CORSの許可モード
	 * @param [in] AllowOrigin : 許可するオリジンを指定。スペースで区切ることで複数指定可。
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "VOICEVOX Engine", meta=(Keywords="voicevox", DisplayName = "VoicevoxRequestSettingPost"))	
	void RequestSettingPost(EVoicevoxCorsPolicyMode Mode, const FString& AllowOrigin) const;	
	
	//--------------------------------
	// 通信からのコールバック関数
	//--------------------------------

	/**
	 * @brief バリデーションエラー受信コールバック関数
	 * @param Error 
	 */
	UFUNCTION()
	void OnReceiveValidationError(FHTTPValidationError Error);

	/**
	 * @brief カナ変換エラー受信コールバック関数
	 * @param Error 
	 */
	UFUNCTION()
	void OnReceiveParseKanaError(FParseKanaBadRequestCollapse Error);
	
	/**
	 * @brief HTTPステータスエラー受信コールバック関数
	 * @param HttpStatusCode
	 */
	UFUNCTION()
	void OnReceiveHttpStatusError(int HttpStatusCode);

	/**
	 * @brief AudioQuery受信コールバック関数
	 * @param AudioQuery 
	 */
	UFUNCTION()
	void OnReceiveAudioQuery(FVoicevoxAudioQuery AudioQuery);

	/**
	 * @brief FrameAudioQuery受信コールバック関数
	 * @param FrameAudioQuery 
	 */
	UFUNCTION()
	void OnReceiveFrameAudioQuery(FVoicevoxFrameAudioQuery FrameAudioQuery);

	/**
	 * @brief AccentPhrase配列受信コールバック関数
	 * @param AccentPhrase 
	 */
	UFUNCTION()
	void OnReceiveAccentPhrase(TArray<FVoicevoxAccentPhrase> AccentPhrase);

	/**
	 * @brief AccentPhrase配列の再生成受信コールバック関数
	 * @param Type 
	 * @param AccentPhraseReplace 
	 */
	UFUNCTION()
	void OnReceiveAccentPhraseReplace(EReplaceType Type,TArray<FVoicevoxAccentPhrase> AccentPhraseReplace);

	/**
	 * @brief フレームごとのパラメーター受信コールバック関数
	 * @param Type 
	 * @param SingFrame 
	 */
	UFUNCTION()
	void OnReceiveSingFrame(ESingFrameType Type, TArray<float> SingFrame);

	/**
	 * @brief Wavデータ受信コールバック関数
	 * @param WavData 
	 */
	UFUNCTION()
	void OnReceiveWav(TArray<uint8> WavData);

	/**
	 * @brief Zipデータ受信コールバック関数
	 * @param ZipData 
	 */
	UFUNCTION()
	void OnReceiveZip(TArray<uint8> ZipData);
	
	/**
	 * @brief モーフィング可リスト受信コールバック関数
	 * @param MorphableTarget 
	 */
	UFUNCTION()
	void OnReceiveMorphableTarget(FMorphableTarget MorphableTarget);
	
	/**
	 * @brief AquesTalk 風記法バリデートチェック結果受信コールバック関数
	 * @param bResult
	 */
	UFUNCTION()
	void OnReceiveValidateKana(bool bResult);
	
	/**
	 * @brief スタイル初期化完了受信コールバック関数
	 */
	UFUNCTION()
	void OnReceiveInitializeSpeaker();
	
	/**
	 * @brief スタイル初期化済み結果受信コールバック関数
	 * @param bResult
	 */
	UFUNCTION()
	void OnReceiveIsInitializeSpeaker(bool bResult);
	
	/**
	 * @brief 対応デバイスの一覧受信コールバック関数
	 * @param SupportedDevices
	 */
	UFUNCTION()
	void OnReceiveSupportedDevices(FVoicevoxSupportedDevices SupportedDevices);
	
	/**
	 * @brief プリセットリスト取得受信コールバック関数
	 * @param Presets
	 */
	void OnReceivePresets(TArray<FVoicevoxPreset> Presets);
	
	/**
	 * @brief プリセット更新完了受信コールバック関数
	 * @param PresetId
	 */
	void OnReceivePresetUpdate(int PresetId);
	
	/**
	 * @brief プリセット削除完了受信コールバック関数
	 */
	void OnReceivePresetDelete();	
	
	/**
	 * @brief メタ情報一覧受信コールバック関数
	 * @param Metas
	 */
	UFUNCTION()
	void OnReceiveMetas(TArray<FVoicevoxMeta> Metas);
	
	/**
	 * @brief キャラクター情報受信コールバック関数
	 * @param [in] SpeakerInfo
	 */
	UFUNCTION()
	void OnReceiveSpeakerInfo(FVoicevoxSpeakerInfo SpeakerInfo);
	
	/**
	 * @brief エンジンバージョン受信コールバック関数
	 * @param Version
	 */
	UFUNCTION()
	void OnReceiveVersion(FString Version);
	
	/**
	 * @brief コアバージョン情報受信コールバック関数
	 * @param Versions 
	 */
	UFUNCTION()
	void OnReceiveCoreVersions(TArray<FString> Versions);

	/**
	 * @brief エンジンマニフェスト取得受信コールバック関数
	 * @param EngineManifest 
	 */
	UFUNCTION()
	void OnReceiveEngineManifest(FVoicevoxEngineManifest EngineManifest);
	
	/**
	 * @brief ユーザー辞書登録一覧受信コールバック関数
	 * @param Dict 
	 */
	UFUNCTION()
	void OnReceiveUserDict(TMap<FGuid, FVoicevoxRegisteredUserDictWord> Dict);	
	
	/**
	 * @brief ユーザー辞書登録一覧受信コールバック関数
	 * @param UUID 
	 */
	UFUNCTION()
	void OnReceiveUserDictWord(FGuid UUID);
};
