// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxHttpApiSubsystem.h
 * @brief VOICEVOXのHttp APIを実行する基礎Subsystemヘッダーファイル
 * @author Yuuki Ogino
 */

#pragma once

#include "CoreMinimal.h"
#include "VoicevoxApiDefined.h"
#include "VoicevoxUEDefined.h"
#include "VoicevoxHttpApiSubsystem.generated.h"

/**
 * @typedef FResponsesCallback
 * @brief 通信処理完了のコールバック関数
 */
using FResponsesCallback = TFunction<void(const int, const FString&)>;

/**
 * @typedef FResponsesWavCallback
 * @brief Wav取得の通信処理完了コールバック関数
 */
using FResponsesWavCallback = TFunction<void(const int, TArray<uint8>, const FString&)>;

/**
 * @class UVoicevoxHttpApiSubsystem
 * @brief VOICEVOXのHTTP APIを実行する基礎Subsystemクラス
 */
UCLASS(Abstract, MinimalAPI)
class UVoicevoxHttpApiSubsystem : public USubsystem
{
	GENERATED_BODY()
	
	//----------------------------------------------------------------
	// Variable
	//----------------------------------------------------------------
	
	//! 接続先のURL
	FString BaseUrl = TEXT("http://127.0.0.1:50021");
	
	//! タイムアウト秒数
	float TimeoutSecs = 120.f;
	
	//! API名のMap
	const TMap<EVoicevoxHttpApi, FString> ApiNameMap;

protected:
	
	//! 使用するコアバージョン
	FString CoreVersion = TEXT("");

	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------
	
	/**
	 * @brief API名を上書きした上で取得
	 * @param Overrides 
	 * @return API名をまとめたMap
	 */
	static TMap<EVoicevoxHttpApi, FString> CreateMap(const TMap<EVoicevoxHttpApi, FString>& Overrides)
	{
		TMap<EVoicevoxHttpApi, FString> Result = {};

		for (const auto& Pair : Overrides)
		{
			Result.Add(Pair.Key, Pair.Value);
		}

		return Result;
	}

	//--------------------------------
	// コンストラクタ
	//--------------------------------
	
	/**
	 * @brief コンストラクタ
	 * @param Overrides 
	 */
	explicit UVoicevoxHttpApiSubsystem(const TMap<EVoicevoxHttpApi, FString>& Overrides) : ApiNameMap(CreateMap(Overrides)) {}
	
public:
	
	/**
	 * @brief コンストラクタ
	 */
	UVoicevoxHttpApiSubsystem():ApiNameMap({}){}

protected:
	
	//--------------------------------
	// サーバー通信関連
	//--------------------------------
	
	/**
	 * @brief サーバー通信を実施
	 * @param [in]  Api			: API名
	 * @param [in]  Verb		: HTTP リクエストメソッド
	 * @param [in]  Query		: クエリパラメータ
	 * @param [in]  Callback	: 通信終了後に実行されるコールバック
	 */
	void Send(EVoicevoxHttpApi Api, const EVoicevoxRequestVerb Verb, const FString& Query, const FResponsesCallback& Callback) const;
	
	/**
	 * @brief サーバー通信を実施
	 * @param [in]  Api			: API名
	 * @param [in]  Verb		: HTTP リクエストメソッド
	 * @param [in]  Query		: クエリパラメータ
	 * @param [in]  Body		: Body
	 * @param [in]  Callback	: 通信終了後に実行されるコールバック
	 */
	void Send(EVoicevoxHttpApi Api, const EVoicevoxRequestVerb Verb, const FString& Query, const FString& Body, FResponsesCallback Callback) const;
	
	/**
	 * @brief サーバー通信を実施（バイナリデータ取得）
	 * @param [in]  Api			: API名
	 * @param [in]  Verb		: HTTP リクエストメソッド
	 * @param [in]  Query		: クエリパラメータ
	 * @param [in]  Body		: Body
	 * @param [in]  Callback	: 通信終了後に実行されるコールバック
	 */
	void Send(EVoicevoxHttpApi Api, const EVoicevoxRequestVerb Verb, const FString& Query, const FString& Body, FResponsesWavCallback Callback) const;
	
	/**
	 * @brief HTTPページ表示
	 * @param [in]  Api			: API名
	 */
	void LaunchURL(EVoicevoxHttpApi Api) const;
	
	/**
	 * @brief 受信時に取得したエラーメッセージを表示
	 * @param[in] MessageFormat : エラーメッセージのフォーマット
	 */
	VOICEVOXUECORE_API static void ShowHttpErrorMessage(const FString& MessageFormat);	
	
public:
	
	//--------------------------------
	// 通信設定関連
	//--------------------------------
	
	/**
	 * @brief 接続先のURLをセットする
	 * @param NewBaseUrl : 接続先のURL（デフォルトはhttp://127.0.0.1:50021/）
	 */
	virtual void SetBaseUrl(const FString& NewBaseUrl)
	{
		BaseUrl = NewBaseUrl;
	}
	
	/**
	 * @brief 使用するVOICEVOX COREバージョンをセットする
	 * @param Version : 使用するVOICEVOX COREバージョン（デフォルトは空欄「サーバー側のデフォルト使用」）
	 */
	void SetCoreVersion(const FString& Version);
	
	/**
	 * @brief タイムアウト秒数をセットする
	 * @param Secs  : タイムアウト秒数（デフォルトは120秒）
	 */
	void SetTimeOut(const float Secs);

	//--------------------------------
	// クエリ作成
	//--------------------------------
	
	/**
	 * @brief 音声合成用のクエリを作成する
	 * @param[in] StyleId スタイルID
	 * @param[in] Message 音声データに変換するtextデータ
	 * @param[in] bEnableKatakanaEnglish 辞書に登録されていない英単語を自然にカタカナ読みするか。 
	 */
	virtual void RequestAudioQuery(VoicevoxStyleId StyleId, const FString& Message, bool bEnableKatakanaEnglish=true) {}
	
	/**
	 * @brief 音声合成用のクエリをプリセットを用いて作成する
	 * @param[in] PresetId プリセットID
	 * @param[in] Message 音声データに変換するtextデータ
	 * @param[in] bEnableKatakanaEnglish 辞書に登録されていない英単語を自然にカタカナ読みするか。 
	 */
	virtual void RequestAudioQueryFromPreset(int PresetId, const FString& Message, bool bEnableKatakanaEnglish=true) {}
	
	/**
	 * @brief 楽譜から歌唱音声合成用のクエリを作成する。
	 *
	 * @param [in] Score  楽譜情報
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 */
	virtual void RequestSingFrameAudioQuery(FVoicevoxScore Score, VoicevoxStyleId StyleId) {}
	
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
	virtual void RequestAccentPhrases(VoicevoxStyleId StyleId, const FString& Text, bool bKana, bool bEnableKatakanaEnglish=true) {}
	
	/**
	 * @brief AccentPhraseの配列の指定パラメータを、特定の声で生成しなおす。
	 * @param [in] ReplaceType 実行する再生成APIのタイプ
	 * @param [in] AccentPhrases AccentPhraseの配列
	 * @param [in] StyleId スタイルID
	 */
	virtual void RequestReplaceMora(EReplaceType ReplaceType, TArray<FVoicevoxAccentPhrase> AccentPhrases, VoicevoxStyleId StyleId) {}
	
	/**
	 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとのパラメーターを生成する。
	 *
	 * @param [in] Type 取得するパラメータータイプ
	 * @param [in] Score 楽譜情報
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 */
	virtual void RequestSingFrame(ESingFrameType Type, const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, VoicevoxStyleId StyleId) {}
	
	//--------------------------------
	// 音声合成
	//--------------------------------
	
	/**
	 * @brief AudioQueryを音声データに変換する。
	 * @param[in] AudioQuery AudioQuery
	 * @param[in] StyleId スタイルID
	 * @param[in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 */
	virtual void RequestSynthesis(const FVoicevoxAudioQuery& AudioQuery, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak) {}
	
	/**
	 * @brief AudioQueryを音声データに変換する。(キャンセル可能)
	 * @param[in] AudioQuery AudioQuery
	 * @param[in] StyleId スタイルID
	 * @param[in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 */
	virtual void RequestSynthesisCancellable(const FVoicevoxAudioQuery& AudioQuery, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak) {}

	/**
	 * @brief 複数まとめて音声合成する
	 * @param[in] AudioQueryList AudioQueryの配列
	 * @param[in] StyleId スタイルID
	 * @param[in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 */
	virtual void RequestMultiSynthesis(const TArray<FVoicevoxAudioQuery>& AudioQueryList, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak) {}
	
	/**
	 * @brief ストリーミングで音声合成を実行
	 * @param [in] AudioQuery AudioQuery
	 * @param [in] StyleId スタイルID
	 * @param [in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 * @param [in] StartOffset  音声の開始位置
	 * @param [in] SegmentLength 一度に合成する音声の長さ
	 */
	virtual void RequestStreamingSynthesis(const FVoicevoxAudioQuery& AudioQuery, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak, float StartOffset=0.0f, float SegmentLength=0.3f) {}
	
	/**
	 * @brief 歌唱音声合成を行う。
	 *
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID
	 */
	virtual void RequestFrameSynthesis(const FVoicevoxFrameAudioQuery& FrameAudioQuery, VoicevoxStyleId StyleId) {}

	/**
	 * @brief 指定されたベーススタイルに対してエンジン内の各キャラクターがモーフィング機能を利用可能か取得
	 * @param [in] StyleIds ベーススタイルIDのリスト
	 */
	virtual void RequestMorphableTargets(TArray<int> StyleIds) {}

	/**
	 * @brief 指定された2種類のスタイルで音声を合成、指定した割合でモーフィングした音声を取得
	 * @param [in] AudioQuery : AudioQuery
	 * @param [in] BaseSpeaker :  基本のStyleID
	 * @param [in] TargetSpeaker : モーフィングのStyleID
	 * @param [in] MorphRate :モーフィングの割合
	 * @param [in] bEnableInterrogativeUpspeak : 疑問文の調整を有効にする
	 */
	virtual void RequestSynthesisMorphing(const FVoicevoxAudioQuery& AudioQuery, VoicevoxStyleId BaseSpeaker, VoicevoxStyleId TargetSpeaker, float MorphRate, bool bEnableInterrogativeUpspeak) {}
	
	//--------------------------------
	// その他
	//--------------------------------

	/**
	 * @brief base64エンコードされたwavデータを一纏めにし、wavファイルで取得
	 * @param WavDataBase64List : base64エンコードされたWavデータの文字列
	 */
	virtual void RequestConnectWaves(TArray<FString> WavDataBase64List){}
	
	/**
	 * @brief テキストがAquesTalk 風記法に従っているかどうかを判定。
	 * @param[in] Text : 判定する対象の文字列
	 */
	virtual void RequestValidateKana(const FString& Text) {}

	/**
	 * @brief 指定されたスタイルを初期化。
	 * @param [in] StyleId : スタイルID
	 * @param [in] bSkipReInit : 既に初期化済みのスタイルの再初期化をスキップするかどうか 
	 */
	virtual void RequestInitializeSpeaker(VoicevoxStyleId StyleId, bool bSkipReInit) {}
	
	/**
	 * @brief 指定されたスタイルが初期化されているかどうかを取得。
	 * @param [in] StyleId : スタイルID
	 */
	virtual void RequestIsInitializedSpeaker(VoicevoxStyleId StyleId) {}
	
	/**
	 * @brief 対応デバイスの一覧を取得
	 */
	virtual void RequestSupportedDevices() {}

	/**
	 * @brief エンジンが保持しているプリセットの設定を取得
	 */
	virtual void RequestPresets() {}

	/**
	 * @brief 新しいプリセットを追加
	 * @param [in] Preset : プリセット情報 
	 */
	virtual void RequestAddPreset(FVoicevoxPreset& Preset) {}

	/**
	 * @brief 既存のプリセットを更新
	 * @param Preset : プリセット情報
	 */
	virtual void RequestUpdatePreset(FVoicevoxPreset& Preset) {}

	/**
	 * @brief 既存のプリセットを削除
	 * @param [int] ID : 削除するプリセットのプリセットID
	 */
	virtual void RequestDeletePreset(int ID) {}
	
	/**
	 * @brief 喋れるキャラクターの情報の一覧を取得
	 */
	virtual void RequestSpeakers() {}
	
	/**
	 * @brief UUID で指定された喋れるキャラクターの情報を取得
	 * @param [in] SpeakerUuid キャラクターのUUID
	 * @param [in] Format 画像や音声の形式　base64かurl
	 */
	virtual void RequestSpeakerInfo(FString SpeakerUuid, EVoicevoxResourceFormat Format=EVoicevoxResourceFormat::base64) {}
	
	/**
	 * @brief 歌えるキャラクターの情報の一覧を取得
	 */
	virtual void RequestSingers() {}
	
	/**
	 * @brief UUID で指定された歌えるキャラクターの情報を取得
	 * @param [in] SpeakerUuid キャラクターのUUID
	 * @param [in] Format 画像や音声の形式　base64かurl
	 */
	virtual void RequestSingerInfo(FString SpeakerUuid, EVoicevoxResourceFormat Format=EVoicevoxResourceFormat::base64) {}
	
	/**
	 * @brief エンジンのバージョンを取得
	 */
	virtual void RequestVersion() {}
	
	/**
	 * @brief 利用可能なコアのバージョン一覧を取得
	 */
	virtual void RequestCoreVersions() {}

	/**
	 * @brief エンジンマニフェストを取得
	 */
	virtual void RequestEngineManifest() {}
	
	/**
	 * @brief ポータルページを返す。
	 */
	virtual void RequestPortalPage() {}
	
	//--------------------------------
	// ユーザー辞書
	//--------------------------------
	
	/**
	 * @brief ユーザー辞書に登録されている単語の一覧を取得する。
	 */
	virtual void RequestUserDict() {}
	
	/**
	 * @brief ユーザー辞書に単語を追加する。
	 *
	 * @param [in] Word 追加する単語
	 */
	virtual void RequestUserDictWord(const FVoicevoxCoreUserDictWord Word) {}
	
	/**
	 * @brief ユーザー辞書の単語を更新する。
	 *
	 * @param [in] WordUuid 更新する単語のUUID
	 * @param [in] Word 新しい単語のデータ
	 */
	virtual void RequestUserDictWordPut(const FGuid& WordUuid, const FVoicevoxCoreUserDictWord Word) {}

	/**
	 * @brief ユーザー辞書から単語を削除する。
	 *
	 * @param [in] WordUuid 削除する単語のUUID
	 */
	virtual void RequestUserDictWordDelete(const FGuid& WordUuid) {}
	
	/**
	 * @brief ユーザー辞書をインポートする。
	 * @param [in] UserDict ユーザー辞書
	 * @param [in] bOverride 重複したエントリがあった場合、上書きするかどうか
	 */
	virtual void RequestImportUserDict(TMap<FGuid, FVoicevoxRegisteredUserDictWord> UserDict, const bool bOverride) {}
	
	//--------------------------------
	// 設定
	//--------------------------------
	
	/**
	 * @brief 設定ページを取得する。
	 */
	virtual void RequestSetting() {}
	
	/**
	 * @brief 設定を更新する。
	 * @param [in] Mode : CORSの許可モード
	 * @param [in] AllowOrigin : 許可するオリジンを指定。スペースで区切ることで複数指定可。
	 */
	virtual void RequestSettingPost(EVoicevoxCorsPolicyMode Mode, FString AllowOrigin) {}
	
};

DECLARE_LOG_CATEGORY_EXTERN(LogVoicevoxHttpApi, Log, All);
