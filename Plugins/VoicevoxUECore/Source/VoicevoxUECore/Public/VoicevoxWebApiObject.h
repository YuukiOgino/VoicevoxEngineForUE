// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxWebApiObject.h
 * @brief  複数のVOICEVOX Web APIへアクセスするSubsystemを管理し、各サーバーに通信するヘッダーファイル
 * @author Yuuki Ogino
 */

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/VoicevoxSubsystemCollection.h"
#include "UObject/Object.h"
#include "VoicevoxWebApiObject.generated.h"

/**
 * @class UVoicevoxWebApiObject
 * @brief VOICEVOX Web APIへアクセスするSubsystemを管理し、各サーバーに通信するクラス
 * @details VOICEVOX Web APIへアクセスするSubsystemを管理するオブジェクトです。
 *			UVoicevoxCoreSubsystem以外からはアクセス不可のため、APIを呼ぶ時はUVoicevoxCoreSubsystemを利用してください。
 */
UCLASS(transient)
class VOICEVOXUECORE_API UVoicevoxWebApiObject : public UObject
{
	GENERATED_BODY()
	
	//----------------------------------------------------------------
	// friend class
	//----------------------------------------------------------------
	
	friend class UVoicevoxEngineSubsystem;

	//----------------------------------------------------------------
	// Variable
	//----------------------------------------------------------------
	
	//! VOICEVOX Web Subsystem管理オブジェクトに登録したクラスリスト
	TArray<UClass*> SubsystemClasses;

	//! VOICEVOX Web Subsystem管理オブジェクト
	FVoicevoxWebSubsystemCollection VoicevoxSubsystemCollection;
	
	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------

	/**
	 * @brief サブシステム管理オブジェクト初期化
	 */
	void Init();
	
	/**
	 * @brief サブシステム管理オブジェクト破棄
	 */
	void Shutdown();
	
	//--------------------------------
	// 通信設定関連
	//--------------------------------
	
	/**
	 * @brief 接続先のURLをセットする
	 * @param NewBaseUrl : 接続先のURL
	 * @param EngineName : 更新するプラグイン名
	 */
	void SetBaseUrl(const FString& NewBaseUrl, const FString& EngineName);
	
	/**
	 * @brief 使用するVOICEVOX COREバージョンをセットする
	 * @param Version : 使用するVOICEVOX COREバージョン（デフォルトは空欄「サーバー側のデフォルト使用」）
	 * @param EngineName : 更新するプラグイン名
	 */
	void SetCoreVersion(const FString& Version, const FString& EngineName);
	
	/**
	 * @brief タイムアウト秒数をセットする
	 * @param Secs  : タイムアウト秒数（デフォルトは120秒）
	 */
	void SetTimeOut(const float Secs);	
	
	//--------------------------------
	// クエリ作成
	//--------------------------------
	
	/**
	 * @brief AudioQuery を取得する。
	 * @param[in] StyleId スタイルID
	 * @param[in] Message 音声データに変換するtextデータ
	 * @param[in] bEnableKatakanaEnglish 辞書に登録されていない英単語を自然にカタカナ読みするか。 
	 */
	void RequestAudioQuery(VoicevoxStyleId StyleId, const FString& Message, bool bEnableKatakanaEnglish=true);
	
	/**
	 * @brief 音声合成用のクエリをプリセットを用いて作成する
	 * @param[in] PresetId プリセットID
	 * @param[in] Message 音声データに変換するtextデータ
	 * @param[in] bEnableKatakanaEnglish 辞書に登録されていない英単語を自然にカタカナ読みするか。 
	 */
	void RequestAudioQueryFromPreset(int PresetId, const FString& Message, bool bEnableKatakanaEnglish=true);
	
	/**
	 * @brief 楽譜から歌唱音声合成用のクエリを作成する。
	 *
	 * @param [in] Score  楽譜情報
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 */
	 void RequestSingFrameAudioQuery(const FVoicevoxScore& Score, VoicevoxStyleId StyleId);
	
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
	void RequestAccentPhrases(VoicevoxStyleId StyleId, const FString& Text, bool bKana, bool bEnableKatakanaEnglish=true);
	
	/**
	 * @brief AccentPhraseの配列の指定パラメータを、特定の声で生成しなおす。
	 * @param [in] ReplaceType 実行する再生成APIのタイプ
	 * @param [in] AccentPhrases AccentPhraseの配列
	 * @param [in] StyleId スタイルID
	 */
	void RequestReplaceMora(EReplaceType ReplaceType, const TArray<FVoicevoxAccentPhrase>& AccentPhrases, VoicevoxStyleId StyleId);
	
	/**
	 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとのパラメーターを生成する。
	 *
	 * @param [in] Type 取得するパラメータータイプ
	 * @param [in] Score 楽譜情報
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 */
	void RequestSingFrame(ESingFrameType Type, const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, VoicevoxStyleId StyleId);
	
	//--------------------------------
	// 音声合成
	//--------------------------------
	
	/**
	 * @brief AudioQueryを音声データに変換する。
	 * @param[in] AudioQuery AudioQuery
	 * @param[in] StyleId スタイルID
	 * @param[in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 */
	void RequestSynthesis(const FVoicevoxAudioQuery& AudioQuery, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak);
	
	/**
	 * @brief AudioQueryを音声データに変換する。(キャンセル可能)
	 * @param[in] AudioQuery AudioQuery
	 * @param[in] StyleId スタイルID
	 * @param[in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 */
	void RequestSynthesisCancellable(const FVoicevoxAudioQuery& AudioQuery, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak);
	
	/**
	 * @brief 複数まとめて音声合成する
	 * @param[in] AudioQueryList AudioQueryの配列
	 * @param[in] StyleId スタイルID
	 * @param[in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 */
	void RequestMultiSynthesis(const TArray<FVoicevoxAudioQuery>& AudioQueryList, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak);	
	
	/**
	 * @brief ストリーミングで音声合成を実行
	 * @param [in] AudioQuery AudioQuery
	 * @param [in] StyleId スタイルID
	 * @param [in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 * @param [in] StartOffset  音声の開始位置
	 * @param [in] SegmentLength 一度に合成する音声の長さ
	 */
	void RequestStreamingSynthesis(const FVoicevoxAudioQuery& AudioQuery, VoicevoxStyleId StyleId, 
		bool bEnableInterrogativeUpspeak, float StartOffset=0.0f, float SegmentLength=0.3f);
	
	/**
	 * @brief 歌唱音声合成を行う。
	 *
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID
	 */
	void RequestFrameSynthesis(const FVoicevoxFrameAudioQuery& FrameAudioQuery, VoicevoxStyleId StyleId);
	
	/**
	 * @brief 指定されたベーススタイルに対してエンジン内の各キャラクターがモーフィング機能を利用可能か取得
	 * @param [in] StyleIds ベーススタイルIDのリスト
	 */
	void RequestMorphableTargets(const TArray<int>& StyleIds);	
	
	/**
	 * @brief 指定された2種類のスタイルで音声を合成、指定した割合でモーフィングした音声を取得
	 * @param [in] AudioQuery : AudioQuery
	 * @param [in] BaseSpeaker :  基本のStyleID
	 * @param [in] TargetSpeaker : モーフィングのStyleID
	 * @param [in] MorphRate :モーフィングの割合
	 * @param [in] bEnableInterrogativeUpspeak : 疑問文の調整を有効にする
	 */
	void RequestSynthesisMorphing(const FVoicevoxAudioQuery& AudioQuery, VoicevoxStyleId BaseSpeaker, 
		VoicevoxStyleId TargetSpeaker, float MorphRate, bool bEnableInterrogativeUpspeak);
	
	//--------------------------------
	// その他
	//--------------------------------

	/**
	 * @brief base64エンコードされたwavデータを一纏めにし、wavファイルで取得
	 * @param WavDataBase64List : base64エンコードされたWavデータの文字列
	 */
	virtual void RequestConnectWaves(TArray<FString> WavDataBase64List);
	
	/**
	 * @brief テキストがAquesTalk 風記法に従っているかどうかを判定します。
	 * @param[in] Text 判定する対象の文字列
	 */
	void RequestValidateKana(const FString& Text);
	
	/**
	 * @brief 指定されたスタイルを初期化します。
	 * @param [in] StyleId : スタイルID
	 * @param [in] bSkipReInit : 既に初期化済みのスタイルの再初期化をスキップするかどうか 
	 */
	void RequestInitializeSpeaker(VoicevoxStyleId StyleId, bool bSkipReInit);	
	
	/**
	 * @brief 指定されたスタイルが初期化されているかどうかを取得。
	 * @param [in] StyleId : スタイルID
	 */
	void RequestIsInitializedSpeaker(VoicevoxStyleId StyleId);	
	
	/**
	 * @brief 対応デバイスの一覧を取得
	 */
	void RequestSupportedDevices();
	
	/**
	 * @brief エンジンが保持しているプリセットの設定を取得
	 */
	void RequestPresets();

	/**
	 * @brief 新しいプリセットを追加
	 * @param [in] Preset : プリセット情報 
	 */
	void RequestAddPreset(FVoicevoxPreset& Preset);

	/**
	 * @brief 既存のプリセットを更新
	 * @param Preset : プリセット情報
	 */
	void RequestUpdatePreset(FVoicevoxPreset& Preset);

	/**
	 * @brief 既存のプリセットを削除
	 * @param [int] ID : 削除するプリセットのプリセットID
	 */
	void RequestDeletePreset(int ID);	
	
	/**
	 * @brief 喋れるキャラクターの情報の一覧を取得
	 */
	void RequestSpeakers();
	
	/**
	 * @brief UUID で指定された喋れるキャラクターの情報を取得
	 * @param [in] SpeakerUuid キャラクターのUUID
	 * @param [in] Format 画像や音声の形式　base64かurl
	 */
	void RequestSpeakerInfo(const FString& SpeakerUuid, EVoicevoxResourceFormat Format=EVoicevoxResourceFormat::base64);	
	
	/**
	 * @brief 歌えるキャラクターの情報の一覧を取得
	 */
	void RequestSingers();
	
	/**
	 * @brief UUID で指定された歌えるキャラクターの情報を取得
	 * @param [in] SpeakerUuid キャラクターのUUID
	 * @param [in] Format 画像や音声の形式　base64かurl
	 */
	void RequestSingerInfo(const FString& SpeakerUuid, EVoicevoxResourceFormat Format=EVoicevoxResourceFormat::base64);
	
	/**
	 * @brief エンジンのバージョンを取得
	 */
	void RequestVersion();
	
	/**
	 * @brief 利用可能なコアのバージョン一覧を取得
	 */
	void RequestCoreVersions();
	
	/**
	 * @brief エンジンマニフェストを取得
	 */
	void RequestEngineManifest();	
	
	/**
	 * @brief ポータルページを返す。
	 */
	void RequestPortalPage();	
	
	//--------------------------------
	// ユーザー辞書
	//--------------------------------
	
	/**
	 * @brief ユーザー辞書に登録されている単語の一覧を取得する。
	 */
	void RequestUserDict();
	
	/**
	 * @brief ユーザー辞書に単語を追加する。
	 *
	 * @param [in] Word 追加する単語
	 */
	void RequestUserDictWord(const FVoicevoxCoreUserDictWord& Word);
	
	/**
	 * @brief ユーザー辞書の単語を更新する。
	 *
	 * @param [in] WordUuid 更新する単語のUUID
	 * @param [in] Word 新しい単語のデータ
	 */
	void RequestUserDictWordPut(const FGuid& WordUuid, const FVoicevoxCoreUserDictWord& Word);

	/**
	 * @brief ユーザー辞書から単語を削除する。
	 *
	 * @param [in] WordUuid 削除する単語のUUID
	 */
	void RequestUserDictWordDelete(const FGuid& WordUuid);
	
	/**
	 * @brief ユーザー辞書をインポートする。
	 * @param [in] UserDict ユーザー辞書
	 * @param [in] bOverride 重複したエントリがあった場合、上書きするかどうか
	 */
	void RequestImportUserDict(const TMap<FGuid, FVoicevoxRegisteredUserDictWord>& UserDict, const bool bOverride);
	
	//--------------------------------
	// 設定
	//--------------------------------
	
	/**
	 * @brief 設定ページを取得する。
	 */
	void RequestSetting();
	
	/**
	 * @brief 設定を更新する。
	 * @param [in] Mode : CORSの許可モード
	 * @param [in] AllowOrigin : 許可するオリジンを指定。スペースで区切ることで複数指定可。
	 */
	void RequestSettingPost(EVoicevoxCorsPolicyMode Mode, const FString& AllowOrigin);	
	
public:

	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------
	
	/**
	 * @brief リファレンスオブジェクトをガベージコレクション対象外に登録
	 * @param [in] InThis 登録するオブジェクト。
	 * @param [in] Collector FReferenceCollectorオブジェクト
	 */
	static void AddReferencedObjects(UObject* InThis, FReferenceCollector& Collector);
};
