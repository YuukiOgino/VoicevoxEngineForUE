// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxEngineOssSubsystem.h
 * @brief VOICEVOX Engine OSSのAPIを実行する基礎Subsystemヘッダーファイル
 * @author Yuuki Ogino
 */
#pragma once

#include "CoreMinimal.h"
#include "VoicevoxUEDefined.h"
#include "VoicevoxWebApiSubsystem.h"
#include "VoicevoxEngineOssSubsystem.generated.h"

DECLARE_DELEGATE_OneParam(ReceiveValidationError, FHTTPValidationError);
DECLARE_DELEGATE_OneParam(ReceiveAudioQuery, FVoicevoxAudioQuery);
DECLARE_DELEGATE_OneParam(ReceiveFrameAudioQuery, FVoicevoxFrameAudioQuery);

/**
 * @class UVoicevoxEngineOssSubsystem
 * @brief VOICEVOX Engine OSSのAPIを実行する基礎Subsystemクラス
 */
UCLASS(Abstract, MinimalAPI)
class UVoicevoxEngineOssSubsystem : public UVoicevoxWebApiSubsystem
{
	GENERATED_BODY()
	
public:
	
	//! 
	ReceiveValidationError ReceiveValidationErrorDelegate;
	
	//!
	ReceiveAudioQuery ReceiveAudioQueryDelegate;
	
	//!
	ReceiveFrameAudioQuery ReceiveFrameAudioQueryDelegate;
	
protected:
	
	/**
	 * @brief コンストラクタ
	 */
	explicit UVoicevoxEngineOssSubsystem(const TMap<VoicevoxWebApi, FString>& Overrides):UVoicevoxWebApiSubsystem(Overrides){}
	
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
	VOICEVOXUECORE_API virtual void GetAudioQuery(VoicevoxStyleId StyleId, const FString& Message, bool bEnableKatakanaEnglish=true) override;
	
	/**
	 * @brief 音声合成用のクエリをプリセットを用いて作成する
	 * @param[in] PresetId プリセットID
	 * @param[in] Message 音声データに変換するtextデータ
	 * @param[in] bEnableKatakanaEnglish 辞書に登録されていない英単語を自然にカタカナ読みするか。 
	 */
	VOICEVOXUECORE_API virtual void GetAudioQueryFromPreset(int PresetId, const FString& Message, bool bEnableKatakanaEnglish=true) override;
	
	/**
	 * @brief 楽譜から歌唱音声合成用のクエリを作成する。
	 *
	 * @param [in] Score  楽譜情報
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 */
	VOICEVOXUECORE_API virtual void GetSingFrameAudioQuery(FVoicevoxScore Score, VoicevoxStyleId StyleId) override;
	
protected:
	
	//--------------------------------	
	// VOICEVOX Web Error関連
	//--------------------------------
	
	/**
	 * @brief エラー結果を通知
	 * @param [in] JsonString : サーバーから受け取ったエラーのJSON文字列
	 */
	VOICEVOXUECORE_API void VoicevoxErrorResultNotification(const FString& JsonString) const;
};
