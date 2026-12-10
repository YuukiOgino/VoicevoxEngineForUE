// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxWebApiSubsystem.h
 * @brief VOICEVOXのWeb APIを実行する基礎Subsystemヘッダーファイル
 * @author Yuuki Ogino
 */

#pragma once

#include "CoreMinimal.h"
#include "VoicevoxApiDefined.h"
#include "VoicevoxUEDefined.h"
#include "VoicevoxWebApiSubsystem.generated.h"

/**
 * @typedef FResponsesCallback
 * @brief 通信処理完了のコールバック関数
 */
using FResponsesCallback = TFunction<void(const int, const FString&)>;

/**
 * @class UVoicevoxWebApiSubsystem
 * @brief VOICEVOXのWeb APIを実行する基礎Subsystemクラス
 */
UCLASS(Abstract, MinimalAPI)
class UVoicevoxWebApiSubsystem : public USubsystem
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
	const TMap<VoicevoxWebApi, FString> ApiNameMap;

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
	static TMap<VoicevoxWebApi, FString> CreateMap(const TMap<VoicevoxWebApi, FString>& Overrides)
	{
		TMap<VoicevoxWebApi, FString> Result = {};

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
	explicit UVoicevoxWebApiSubsystem(const TMap<VoicevoxWebApi, FString>& Overrides) : ApiNameMap(CreateMap(Overrides)) {}
	
public:
	
	/**
	 * @brief コンストラクタ
	 */
	UVoicevoxWebApiSubsystem():ApiNameMap({}){}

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
	void Send(VoicevoxWebApi Api, const EVoicevoxRequestVerb Verb, const FString& Query, const FResponsesCallback& Callback) const;
	
	/**
	 * @brief サーバー通信を実施
	 * @param [in]  Api			: API名
	 * @param [in]  Verb		: HTTP リクエストメソッド
	 * @param [in]  Query		: クエリパラメータ
	 * @param [in]  Body		: Body
	 * @param [in]  Callback	: 通信終了後に実行されるコールバック
	 */
	void Send(VoicevoxWebApi Api, const EVoicevoxRequestVerb Verb, const FString& Query, const FString& Body, FResponsesCallback Callback) const;
	
public:
	
	//--------------------------------
	// 通信設定関連
	//--------------------------------
	
	/**
	 * @brief 接続先のURLをセットする
	 * @param NewBaseUrl : 接続先のURL（デフォルトはhttp://127.0.0.1:50021/）
	 */
	void SetBaseUrl(const FString& NewBaseUrl);
	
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
	VOICEVOXUECORE_API virtual void GetAudioQuery(VoicevoxStyleId StyleId, const FString& Message, bool bEnableKatakanaEnglish=true) {}
	
	/**
	 * @brief 音声合成用のクエリをプリセットを用いて作成する
	 * @param[in] PresetId プリセットID
	 * @param[in] Message 音声データに変換するtextデータ
	 * @param[in] bEnableKatakanaEnglish 辞書に登録されていない英単語を自然にカタカナ読みするか。 
	 */
	VOICEVOXUECORE_API virtual void GetAudioQueryFromPreset(int PresetId, const FString& Message, bool bEnableKatakanaEnglish=true) {}
	
	/**
	 * @brief 楽譜から歌唱音声合成用のクエリを作成する。
	 *
	 * @param [in] Score  楽譜情報
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 */
	VOICEVOXUECORE_API virtual void GetSingFrameAudioQuery(FVoicevoxScore Score, VoicevoxStyleId StyleId) {}
	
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
	VOICEVOXUECORE_API virtual void GetAccentPhrases(VoicevoxStyleId StyleId, const FString& Text, bool bKana, bool bEnableKatakanaEnglish=true) {}
	
	/**
	 * @brief AccentPhraseの配列の指定パラメータを、特定の声で生成しなおす。
	 * @param [in] ReplaceType 実行する再生成APIのタイプ
	 * @param [in] AccentPhrases AccentPhraseの配列
	 * @param [in] StyleId スタイルID
	 */
	VOICEVOXUECORE_API virtual void ReplaceMora(EReplaceType ReplaceType, TArray<FVoicevoxAccentPhrase> AccentPhrases, VoicevoxStyleId StyleId) {}
	
	/**
	 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとのパラメーターを生成する。
	 *
	 * @param [in] Type 取得するパラメータータイプ
	 * @param [in] Score 楽譜情報
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 */
	VOICEVOXUECORE_API virtual void CreateSingFrame(ESingFrameType Type, const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, VoicevoxStyleId StyleId) {}
};

DECLARE_LOG_CATEGORY_EXTERN(LogVoicevoxWebApi, Log, All);
