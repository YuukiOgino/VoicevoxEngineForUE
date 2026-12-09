// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxCoreApiObject.h
 * @brief  複数のVOICEVOX COREライブラリへアクセスするSubsystemを管理し、各APIへアクセスするヘッダーファイル
 * @author Yuuki Ogino
 */

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/VoicevoxSubsystemCollection.h"
#include "UObject/Object.h"
#include "VoicevoxCoreApiObject.generated.h"

class UVoicevoxCoreSubsystem;

/**
 * @class UVoicevoxCoreApiObject
 * @brief COREライブラリへアクセスするSubsystemを管理し、各APIへアクセスするクラス
 * @details COREライブラリへアクセスするSubsystemを管理するオブジェクトです。
 *			UVoicevoxCoreSubsystem以外からはアクセス不可のため、APIを呼ぶ時はUVoicevoxCoreSubsystemを利用してください。
 */
UCLASS(transient)
class UVoicevoxCoreApiObject : public UObject
{
	GENERATED_BODY()

	//----------------------------------------------------------------
	// friend class
	//----------------------------------------------------------------
	
	friend class UVoicevoxCoreSubsystem;

	//----------------------------------------------------------------
	// Variable
	//----------------------------------------------------------------
	
	//! VOICEVOX Native Subsystem管理オブジェクトに登録したクラスリスト
	TArray<UClass*> SubsystemClasses;

	//! VOICEVOX Native Subsystem管理オブジェクト
	FVoicevoxSubsystemCollection VoicevoxSubsystemCollection;
	
	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------

	/**
	 * @brief サブシステム管理オブジェクト初期化
	 */
	VOICEVOXUECORE_API void Init();

	/**
	 * @brief サブシステム管理オブジェクト破棄
	 */
	VOICEVOXUECORE_API void Shutdown();
	
	//--------------------------------
	// VOICEVOX CORE APIアクセス関数
	//--------------------------------

	//--------------------------------
	// VOICEVOX CORE Initialize関連
	//--------------------------------
	
	/**
	 * @fn
	 * VOICEVOX CORE 初期化
	 * @brief 音声合成するための初期化を行う。VOICEVOXのAPIを正しく実行するには先に初期化が必要
	 * @param[in] bUseGPU			trueならGPU用、falseならCPU用の初期化を行う
	 * @param[in] CPUNumThreads		推論に用いるスレッド数を設定する。0の場合論理コア数の半分か、物理コア数が設定される
	 * @param[in] bLoadAllModels	trueなら全てのモデルをロードする(かなり時間がかかるのでtrueは非推奨です。trueはデバッグ用として使用してください)
	 * @return 成功したらtrue、失敗したらfalse
	 * @detail
	 * VOICEVOXの初期化処理は何度も実行可能。use_gpuを変更して実行しなおすことも可能。
	 * 最後に実行したuse_gpuに従って他の関数が実行される。
	 *
	 * ※メインスレッドが暫く止まるほど重いので、非同期で処理してください。（UE::Tasks::Launch等）
	 */
	VOICEVOXUECORE_API bool CoreInitialize(bool bUseGPU, int CPUNumThreads = 0, bool bLoadAllModels = false);

	/**
	 * @brief デフォルトの初期化オプションを生成する
	 * @return デフォルト値が設定された初期化オプション
	 */
	VOICEVOXUECORE_API VoicevoxInitializeOptions MakeDefaultInitializeOptions();
	
	//--------------------------------
	// VOICEVOX CORE Finalize関連
	//--------------------------------
	
	/**
	 * @fn
	 * VOICEVOX CORE 終了処理
	 * @brief 終了処理を行う。以降VOICEVOXのAPIを利用するためには再度Initializeメソッドを行う必要がある。
	 * @detail
	 * VOICEVOXの終了処理は何度も実行可能。
	 * 実行せずにexitしても大抵の場合問題ないが、CUDAを利用している場合は終了処理を実行しておかないと例外が起こることがある。
	 */
	VOICEVOXUECORE_API void Finalize();

	//--------------------------------
	// VOICEVOX CORE OpenJtake関連
	//--------------------------------
	
	/**
	 * @brief 日本語のテキストを解析する。
	 * @param [in] Text 日本語テキスト
	 * @returns OpenJTakから解析されたAccentPhrase (アクセント句)の配列
	 */
	VOICEVOXUECORE_API TArray<FVoicevoxAccentPhrase> OpenJTalkRcAnalyze(const FString& Text);
	
	//--------------------------------
	// VOICEVOX CORE Model関連(旧API)
	//--------------------------------

	/**
	 * @fn
	 * VOICEVOX COREのモデルをロード実行
	 * @brief モデルをロードする。
	 * @param StyleId スタイルID
	 * @return 成功したらtrue、失敗したらfalse
	 * @detail
	 * 必ずしも話者とモデルが1:1対応しているわけではない。
	 *
	 * ※モデルによってはメインスレッドが暫く止まるほど重いので、その場合は非同期で処理してください。（UE::Tasks::Launch等）
	 */
	VOICEVOXUECORE_API bool LoadModel(VoicevoxStyleId StyleId);

	//--------------------------------
	// VOICEVOX CORE VMM関連
	//--------------------------------
	
	/**
	 * @brief　VVMファイルのロード実行
	 * @param [in] VvmFileName vvmファイル名
	 * @returns 読み込み結果
	 */
	VOICEVOXUECORE_API bool LoadVoiceModel(const FString& VvmFileName);

	/**
	 * @brief　全てのVVMファイルを開く。
	 * @returns 読み込み結果
	 */
	VOICEVOXUECORE_API bool AllLoadVoiceModel();

	/**
	 * @breaf 音声モデルの読み込みを解除する。
	 * @param [in] VvmFileName vvmファイル名
	 * @returns 解除処理の結果
	 */
	VOICEVOXUECORE_API bool UnloadVoiceModel(const FString& VvmFileName);

	/**
	 * @breaf 指定したIDの音声モデルが読み込まれているか判定する。
	 * @param [in] VvmFileName vvmファイル名
	 * @returns モデルが読み込まれているかどうか
	 */
	VOICEVOXUECORE_API bool IsLoadedVoiceModel(const FString& VvmFileName);
	
	//--------------------------------
	// VOICEVOX CORE AudioQuery関連
	//--------------------------------
	
	/**
	 * @fn
	 * VOICEVOX COREのvoicevox_audio_queryを取得
	 * @brief AudioQuery を取得する。
	 * @param[in] StyleId スタイルID
	 * @param[in] Message 音声データに変換するtextデータ
	 * @param[in] bKana aquestalk形式のkanaとしてテキストを解釈する
	 * @return AudioQueryをjsonでフォーマット後、構造体へ変換したもの。
	 * @details
	 * ※メインスレッドが暫く止まるほど重いので、非同期で処理してください。（UE::Tasks::Launch等）
	 */
	VOICEVOXUECORE_API FVoicevoxAudioQuery GetAudioQuery(VoicevoxStyleId StyleId, const FString& Message, bool bKana);

	/**
	 * @brief AccentPhraseの配列からAudioQueryを作る
	 * @param [in] AccentPhrases AccentPhraseの配列
	 * @return AudioQuery情報が格納されたjson形式の構造体
	 */
	VOICEVOXUECORE_API FVoicevoxAudioQuery GetAudioQueryFromAccentPhrases(const TArray<FVoicevoxAccentPhrase>& AccentPhrases);
	
	//--------------------------------
	// VOICEVOX CORE TextToSpeech関連
	//--------------------------------
	
	/**
	 * @fn
	 * VOICEVOX COREのtext to speechを実行
	 * @brief Textデータを音声データに変換する。
	 * @param[in] StyleId スタイルID
	 * @param[in] Message 音声データに変換するtextデータ
	 * @param[in] bKana aquestalk形式のkanaとしてテキストを解釈する
	 * @param[in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 * @return 音声データを出力する先のポインタ。使用が終わったらvoicevox_wav_freeで開放する必要がある
	 * @details
	 * ※メインスレッドが暫く止まるほど重いので、非同期で処理してください。（UE::Tasks::Launch等）
	 */
	VOICEVOXUECORE_API TArray<uint8> RunTextToSpeech(VoicevoxStyleId StyleId, const FString& Message, bool bKana, bool bEnableInterrogativeUpspeak);

	/**
	 * @brief デフォルトのテキスト音声合成オプションを生成する
	 * @return テキスト音声合成オプション
	 */
	VOICEVOXUECORE_API VoicevoxTtsOptions MakeDefaultTtsOptions();

	//--------------------------------
	// VOICEVOX CORE Synthesis関連
	//--------------------------------
	
	/**
	 * @fn
	 * VOICEVOX COREのvoicevox_synthesisを実行
	 * @brief AudioQueryを音声データに変換する。
	 * @param[in] AudioQueryJson jsonフォーマットされた AudioQuery
	 * @param[in] StyleId スタイルID
	 * @param[in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 * @return 音声データを出力する先のポインタ。使用が終わったらvoicevox_wav_freeで開放する必要がある
	 * @details
	 * ※メインスレッドが暫く止まるほど重いので、非同期で処理してください。（UE::Tasks::Launch等）
	 */
	VOICEVOXUECORE_API TArray<uint8> RunSynthesis(const char* AudioQueryJson, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak);

	/**
	 * @fn
	 * VOICEVOX COREのvoicevox_synthesisを実行
	 * @brief AudioQueryを音声データに変換する。
	 * @param[in] AudioQueryJson jsonフォーマットされた AudioQuery構造体
	 * @param[in] StyleId スタイルID
	 * @param[in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 * @return 音声データを出力する先のポインタ。使用が終わったらvoicevox_wav_freeで開放する必要がある
	 * @details
	 * ※メインスレッドが暫く止まるほど重いので、非同期で処理してください。（UE::Tasks::Launch等）
	 */
	VOICEVOXUECORE_API TArray<uint8> RunSynthesis(const FVoicevoxAudioQuery& AudioQueryJson, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak);

	/**
	 * @brief デフォルトの `voicevox_synthesis` のオプションを生成する
	 * @return デフォルト値が設定された `voicevox_synthesis` のオプション
	 */
	VOICEVOXUECORE_API VoicevoxSynthesisOptions MakeDefaultSynthesisOptions();

	/**
	 * @brief 日本語テキストから、AccentPhrase (アクセント句)の配列を生成する。
	 * @param [in] StyleId スタイルID
	 * @param [in] Text 音声データに変換する日本語テキスト
	 * @param [in] bKana AquesTalk形式のkanaとしてテキストを解釈する
	 * @returns AccentPhrase (アクセント句)の配列
	 */
	VOICEVOXUECORE_API TArray<FVoicevoxAccentPhrase> SynthesizerCreateAccentPhrases(VoicevoxStyleId StyleId, const FString& Text, bool bKana);

	/**
	 * @brief AccentPhraseの配列の指定パラメータを、特定の声で生成しなおす。
	 * @param [in] ReplaceType 実行する再生成APIのタイプ
	 * @param [in] AccentPhrases AccentPhraseの配列
	 * @param [in] StyleId スタイルID
	 * @returns AccentPhrase (アクセント句)の配列
	 */
	VOICEVOXUECORE_API TArray<FVoicevoxAccentPhrase> SynthesizerReplace(EReplaceType ReplaceType, const TArray<FVoicevoxAccentPhrase>& AccentPhrases, VoicevoxStyleId StyleId);
	
	//--------------------------------
	// VOICEVOX CORE Sing関連
	//--------------------------------
	
	/**
	 * @brief 楽譜から歌唱音声合成用のクエリを作成する。
	 *
	 * @param [in] Score  楽譜情報
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 *
	 * @returns 歌唱音声合成用のクエリ（FrameAudioQuery型）　失敗した場合は空のデータが入る
	 */
	VOICEVOXUECORE_API FVoicevoxFrameAudioQuery SynthesizerCreateSingFrameAudioQuery(const FVoicevoxScore& Score, VoicevoxStyleId StyleId);

	/**
	 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとの基本周波数を生成する。
	 *
	 * @param [in] Score 楽譜情報
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 *
	 * @returns フレームごとの基本周波数
	 */
	VOICEVOXUECORE_API TArray<float> SynthesizerCreateSingFrameF0(const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, VoicevoxStyleId StyleId);

	/**
	 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとの音量を生成する。
	 *
	 * @param [in] Score 楽譜情報
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 *
	 * @returns フレームごとの音量
	 */
	VOICEVOXUECORE_API TArray<float> SynthesizerCreateSingFrameVolume(const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, VoicevoxStyleId StyleId);

	/**
	 * @brief 歌唱音声合成を行う。
	 *
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID
	 *
	 * @returns 音声データを出力する先のポインタ。
	 */
	VOICEVOXUECORE_API TArray<uint8> SynthesizerFrameSynthesis(const FVoicevoxFrameAudioQuery& FrameAudioQuery, VoicevoxStyleId StyleId);
	
	//--------------------------------
	// VOICEVOX CORE validate関連
	//--------------------------------
	
	/**
	 * @brief 与えられたJSONが指定した型として不正であるときエラーを返す。
	 * @param [in] Type チェックしたい型の種類
	 * @param [in] Json JSON文字列
	 *
	 * @returns 成功時には ::VOICEVOX_RESULT_OK 、失敗時には対応するエラーコード
	 */
	VOICEVOXUECORE_API VoicevoxResultCode VoicevoxValidate(EVoicevoxCoreValidateType Type, const FString& Json);

	/**
	 * @brief 与えられた2つのJSONの組み合わせが不正であるときエラーを返す。
	 * @param [in] Type チェックしたい組み合わせの種類
	 * @param [in] Json JSON文字列（16.4時点では`Score`型のJSONのみ）
	 * @param [in] Json2 JSON文字列 その２（16.4時点では`FrameAudioQuery`型のJSONのみ）
	 *
	 * @returns 成功時には ::VOICEVOX_RESULT_OK 、失敗時には対応するエラーコード
	 */
	VOICEVOXUECORE_API VoicevoxResultCode VoicevoxValidate(EVoicevoxCoreMultiValidateType Type, const FString& Json, const FString& Json2);
	
	//--------------------------------
	// VOICEVOX CORE Property関連
	//--------------------------------
	
	/**
	 * @fn
	 * メタ情報を取得する
	 * @brief 話者名や話者IDのリストを取得する
	 * @return メタ情報が格納されたjson形式の構造体
	 */
	VOICEVOXUECORE_API TArray<FVoicevoxMeta> GetMetaList();

	/**
	 * @fn
	 * 指定のVoicevoxVoiceModelFileからメタ情報を取得する
	 * @brief 話者名や話者IDのリストを取得する
	 * @param [in] VvmFileName vvmファイル名
	 * @return メタ情報が格納されたjson形式の構造体リスト、ない場合は空のリスト
	 */
	VOICEVOXUECORE_API TArray<FVoicevoxMeta> GetVoiceModelFileMetaList(const FString& VvmFileName);

	/**
	 * @brief 全てのVoicevoxVoiceModelFileからメタ情報を取得する
	 * @param [in] Type : 取得するMetaの種類
	 * @return メタ情報が格納されたjson形式の構造体リスト、ない場合は空のリスト
	 */
	VOICEVOXUECORE_API TArray<FVoicevoxMeta> GetAllVoiceModelFileMetaList(EGetMetaType Type);

	/**
	 * @brief StyleIdをキーとした全てのVoicevoxVoiceModelFile名を格納したTMapを取得
	 * @return StyleIdをキーとしたVoicevoxVoiceModelFile名のTMap
	 */
	VOICEVOXUECORE_API TMap<int, FString> GetVvmFileNameMapToStyleId();
	
	//--------------------------------
	// VOICEVOX CORE Dict関連
	//--------------------------------
	
	/**
	 * @brief VoicevoxUserDictWordを最低限のパラメータで作成する。
	 * @param [in] Surface 表記
	 * @param [in] Pronunciation 読み
	 * @param [in] AccentType アクセント型
	 * @returns VoicevoxUserDictWord
	 */
	VOICEVOXUECORE_API VoicevoxUserDictWord UserDictWordMake(const FString& Surface, const FString& Pronunciation, uintptr_t AccentType);
	
	/**
	 * @brief ユーザー辞書を構築する。
	 * @param [in] DictPath 読み込む辞書ファイルのパス
	 * @returns 初期化が成功したか
	 */
	VOICEVOXUECORE_API bool UserDictInitialize(const FString& DictPath = TEXT(""));
	
	/**
	 * @brief ユーザー辞書に単語を追加する。
	 *
	 * @param [in] Word 追加する単語
	 * @returns 追加した単語のUUID
	 */
	VOICEVOXUECORE_API TArray<uint8_t> UserDictAddWord(const VoicevoxUserDictWord* Word);

	/**
	 * @brief ユーザー辞書の単語を更新する。
	 *
	 * @param [in] WordUuid 更新する単語のUUID
	 * @param [in] Word 新しい単語のデータ
	 * @returns 結果
	 */
	VOICEVOXUECORE_API bool RewriteUserDictWord(const TArray<uint8_t>& WordUuid, const VoicevoxUserDictWord *Word);

	/**
	 * @brief ユーザー辞書から単語を削除する。
	 *
	 * @param [in] WordUuid 削除する単語のUUID
	 * @returns 結果
	 */
	VOICEVOXUECORE_API bool DeleteUserDictWord(const TArray<uint8_t>& WordUuid);
	
	/**
	 * @brief ユーザー辞書の単語を取得する。
	 * @returns 登録したユーザー辞書の単語マップ
	 */
	VOICEVOXUECORE_API TMap<FGuid, FVoicevoxRegisteredUserDictWord> GetUserDictWord();

	/**
	 * @brief ユーザー辞書をファイルに保存する。
	 * @param [in] Path 保存先のファイルパス
	 * @returns 結果
	 */
	VOICEVOXUECORE_API bool UserDictSave(const FString& Path);
	
	/**
	 * @brief ユーザー辞書を<b>破棄</b>する。
	 */
	VOICEVOXUECORE_API void UserDictDelete();
	
public:

	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------
	
	/**
	 * @brief リファレンスオブジェクトをガベージコレクション対象外に登録
	 * @param [in] InThis 登録するオブジェクト。
	 * @param [in] Collector FReferenceCollectorオブジェクト
	 */
	static VOICEVOXUECORE_API void AddReferencedObjects(UObject* InThis, FReferenceCollector& Collector);
};
