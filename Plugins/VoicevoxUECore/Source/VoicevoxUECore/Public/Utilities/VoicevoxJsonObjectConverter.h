// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxJsonObjectConverter.h
 * @brief VOICEVOXのJSON変換を実行するヘッダーファイル
 * @author Yuuki Ogino
 */
#pragma once

#include "VoicevoxUEDefined.h"

/**
 * @class FVoicevoxJsonObjectConverter
 * @brief VOICEVOXのJSON変換を実行するクラス
 */
class VOICEVOXUECORE_API FVoicevoxJsonObjectConverter
{
public:
	
	/**
	 * @brief AudioQueryをJSON(AudioQuery型)へ変換する
	 * @param [in] AudioQuery : 音声合成用のクエリ
	 * @param [out] OutJsonString : JSON(AudioQuery型)
	 * @return 出力処理が成功したか
	 */
	static bool AudioQueryToJsonString(const FVoicevoxAudioQuery& AudioQuery, FString& OutJsonString);
	
	/**
	 * @brief AudioQueryの配列をJSON(AudioQuery型の配列)へ変換する
	 * @param [in] AudioQueryList : 音声合成用のクエリの配列
	 * @param [out] OutJsonString : JSON(AudioQuery型の配列)
	 * @return 出力処理が成功したか
	 */
	static bool AudioQueryToJsonString(const TArray<FVoicevoxAudioQuery>& AudioQueryList, FString& OutJsonString);
	
	/**
	 * @brief AccentPhraseをJSON(AccentPhrase型)へ変換する
	 * @param [in] AccentPhrase : アクセント句ごとの情報
	 * @param [out] OutJsonString : JSON(AccentPhrase型)
	 * @return 出力処理が成功したか
	 */
	static bool AccentPhrasesToJsonObject(const FVoicevoxAccentPhrase& AccentPhrase, FString& OutJsonString);
	
	/**
	 * @brief AccentPhraseの配列を無名配列のJSONに変換する
	 * @param [in] AccentPhrases : AccentPhrase (アクセント句)の配列
	 * @return AccentPhraseのJSON
	 */
	static FString AccentPhraseConverterToJsonString(TArray<FVoicevoxAccentPhrase> AccentPhrases);
	
	/**
	 * @brief MoraをJSON(Mora型)へ変換する
	 * @param [in] Mora : モーラ（子音＋母音）ごとの情報
	 * @param [out] OutJsonString : JSON(Mora型)
	 * @return 出力処理が成功したか
	 */
	static bool MoraToJsonObject(const FVoicevoxMora& Mora, FString& OutJsonString);
	
	/**
	 * @brief 音符情報をJSON(Note型)に変換する
	 * @param [in] Note : 音符
	 * @param [out] OutJsonString : JSON(Note型)
	 * @return 出力処理が成功したか
	 */
	static bool NoteToJsonObject(const FVoicevoxNote& Note, FString& OutJsonString);
	
	/**
	 * @brief 楽譜情報をJSON(Score型)に変換する
	 * @param [in] Score : 楽譜情報
	 * @return JSON(Score型)
	 */
	static FString ScoreConverterToJsonString(const FVoicevoxScore& Score);
	
	/**
	 * @brief フレームごとの音声合成用のクエリをJSON(FrameAudioQuery型)に変換する
	 * @param [in] FrameAudioQuery : フレームごとの音声合成用のクエリ
	 * @return JSON(FrameAudioQuery型)
	 */
	static FString FrameAudioQueryConverterToJsonString(const FVoicevoxFrameAudioQuery& FrameAudioQuery);
	
	/**
	 * @brief JSON(FrameAudioQuery型)をフレームごとの音声合成用のクエリに変換する
	 * @param [in] JsonString : JSON(FrameAudioQuery型)
	 * @return フレームごとの音声合成用のクエリ
	 */
	static FVoicevoxFrameAudioQuery JsonObjectStringToxFrameAudioQuery(const FString& JsonString);
	
	/**
	 * @brief 音素情報をJSON(FramePhoneme型)に変換する
	 * @param [in] FramePhoneme : 音素
	 * @param [out] OutJsonString : JSON(FramePhoneme型)
	 * @return 出力処理が成功したか
	 */
	static bool FramePhonemeToJsonObject(const FVoicevoxFramePhoneme& FramePhoneme, FString& OutJsonString);
	
	/**
	 * @brief 音素情報をJSON(SingFrame型)に変換する
	 * @param [in] Score : 楽譜情報
	 * @param [in] FrameAudioQuery : フレームごとの音声合成用のクエリ
	 * @param [out] OutJsonString : JSON(SingFrame型)
	 * @return 出力処理が成功したか
	 */
	static bool SingFrameToJsonObject(const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, FString& OutJsonString);
	
	/**
	 * @brief VOICEVOXから受信したAccentPhraseの無名配列のJSONを変換する
	 * @param [in] JsonString : AccentPhraseのJSON
	 * @retun AccentPhrase (アクセント句)の配列
	 */
	static TArray<FVoicevoxAccentPhrase> JsonObjectConverterToAccentPhrase(const FString& JsonString);
	
	/**
	 * @brief VOICEVOXから受信したRegisteredUserDictWordの連想配列のJSONを変換する
	 * @param [in] JsonString : RegisteredUserDictWordのJSON
	 * @retun ユーザ辞書に登録した単語データのMap
	 */
	static TMap<FGuid, FVoicevoxRegisteredUserDictWord> JsonObjectConverterToRegisteredUserDictWord(const FString& JsonString);
	
	/**
	 * @brief RegisteredUserDictWordの連想配列をJSON文字列に変換する
	 * @param [in] UserDict : RegisteredUserDictWordの連想配列
	 * @retun ユーザ辞書に登録した単語データのJSON文字列
	 */
	static FString RegisteredUserDictWordConverterToJsonString(const TMap<FGuid, FVoicevoxRegisteredUserDictWord>& UserDict);
	
	/**
	 * @brief VOICEVOXから受信したモーフィング相手としての情報のJSONを変換する
	 * @param [in] JsonString : モーフィング相手としての情報のJSON
	 * @retun モーフィング情報
	 */
	static FMorphableTarget JsonObjectConverterToMorphableTarget(const FString& JsonString);

	/**
	 * @brief VOICEVOXから受信したプリセット情報の配列のJSONを変換する
	 * @param JsonString : プリセット情報の無名配列のJSON
	 * @return プリセット情報の配列
	 */
	static TArray<FVoicevoxPreset> JsonObjectConverterToPresets(const FString& JsonString);

	/**
	 * @brief プリセット情報をJSON文字列へ変換する
	 * @param [in] Preset プリセット情報
	 * @return プリセット情報のJSON文字列
	 */
	static FString PresetConverterToJsonString(const FVoicevoxPreset& Preset);
	
	/**
	 * @brief VOICEVOXから受信したValidationErrorのJSONを変換する
	 * @param [in] JsonString : ValidationErrorのJSON
	 * @retun ValidationError
	 */
	static FHTTPValidationError JsonObjectConverterToValidationError(const FString& JsonString);
	
	/**
	 * @brief VOICEVOXから受信した読み仮名のパース失敗エラーのJSONを変換する
	 * @param [in] JsonString : ParseKanaBadRequestCollapseのJSON
	 * @retun ParseKanaBadRequestCollapse
	 */
	static FParseKanaBadRequestCollapse JsonObjectConverterToParseKananError(const FString& JsonString);
	
private:
	
	/**
	 * @brief AudioQueryをJJsonObjectへ変換する
	 * @param [in] AudioQuery : 音声合成用のクエリ
	 * @return AudioQueryを変換したJsonObject
	 */
	static TSharedRef<FJsonObject> AudioQueryToJsonObject(const FVoicevoxAudioQuery& AudioQuery);
	
	/**
	 * @brief AccentPhraseをJsonObjectへ変換する
	 * @param [in] AccentPhrase : アクセント句ごとの情報
	 * @return AccentPhraseを変換したJsonObject
	 */
	static TSharedRef<FJsonObject> AccentPhrasesToJsonObject(const FVoicevoxAccentPhrase& AccentPhrase);
	
	/**
	 * @brief MoraをJsonObjectへ変換する
	 * @param [in] Mora : モーラ（子音＋母音）ごとの情報
	 * @return Moraを変換したJsonObject
	 */
	static TSharedRef<FJsonObject> MoraToJsonObject(const FVoicevoxMora& Mora);
	
	/**
	 * @brief 音符情報をJsonObjectへ変換する
	 * @param [in] Note : 音符
	 * @return Noteを変換したJsonObject
	 */
	static TSharedRef<FJsonObject> NoteToJsonObject(const FVoicevoxNote& Note);
	
	/**
	 * @brief 音素情報をJsonObjectへ変換する
	 * @param [in] FramePhoneme : 音素
	 * @return FramePhonemeを変換したJsonObject
	 */
	static TSharedRef<FJsonObject> FramePhonemeToJsonObject(const FVoicevoxFramePhoneme& FramePhoneme);
	
	/**
	 * @brief 楽譜情報ををJsonObjectへ変換する
	 * @param [in] Score : 楽譜情報
	 * @return Scoreを変換したJsonObject
	 */
	static TSharedRef<FJsonObject> ScoreConverterToJsonObject(FVoicevoxScore Score);
	
	/**
	 * @brief フレームごとの音声合成用のクエリをJsonObjectへ変換する
	 * @param [in] FrameAudioQuery : フレームごとの音声合成用のクエリ
	 * @return FrameAudioQueryeを変換したJsonObject
	 */
	static TSharedRef<FJsonObject> FrameAudioQueryConverterToJsonObject(FVoicevoxFrameAudioQuery FrameAudioQuery);

	/**
	 * プリセットをJsonObjectへ変換する
	 * @param [in] Preset : プリセット情報
	 * @return Presetを変換したJsonObject
	 */
	static TSharedRef<FJsonObject> PresetToJsonObject(const FVoicevoxPreset& Preset);
};
