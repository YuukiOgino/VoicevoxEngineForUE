// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxCoreSubsystem.h
 * @brief  各VOICEVOX COREのAPIを呼び出すSubsystemヘッダーファイル
 * @author Yuuki Ogino
 */

#pragma once

#include "CoreMinimal.h"
#include "VoicevoxCoreApiObject.h"
#include "VoicevoxUEDefined.h"
#include "VoicevoxQuery.h"
#include "VoicevoxSingFrameQuery.h"
#include "VoicevoxSingScore.h"
#include "VoicevoxUserDictWord.h"
#include "Subsystems/EngineSubsystem.h"
#include "VoicevoxWebApiObject.h"
#include "VoicevoxCoreSubsystem.generated.h"

//----------------------------------------------------------------
// class
//----------------------------------------------------------------

class UVoicevoxCoreApiObject;

/**
 * @class UVoicevoxCoreSubsystem
 * @brief 各VOICEVOX COREのAPIを呼び出すEngineSubsystemクラス
 */
UCLASS()
class VOICEVOXUECORE_API UVoicevoxCoreSubsystem : public UEngineSubsystem
{
	GENERATED_BODY()

	//----------------------------------------------------------------
	// friend class
	//----------------------------------------------------------------
	
	friend class UVoicevoxCoreApiObject;
	friend class UVoicevoxWebApiObject;
	
	//----------------------------------------------------------------
	// Variable
	//----------------------------------------------------------------

	//! VOICEVOX COREライブラリ参照プラグイン名リスト
	UPROPERTY()
	TArray<FString> CoreNameList;

	//! サポートデバイス情報リスト
	UPROPERTY()
	TMap<FString, FVoicevoxSupportedDevices> SupportedDevicesMap;

	//! VOICEVOX COREライブラリバージョンリスト
	UPROPERTY()
	TMap<FString, FString> VoicevoxCoreVersionMap;

	//! GPUモードリスト
	UPROPERTY()
	TMap<FString, bool> IsGpuModeMap;

	//! VoicevoxNativeCoreSubsystem管理インスタンス 
	UPROPERTY()
	TObjectPtr<UVoicevoxCoreApiObject> NativeInstance;

	//! VoicevoxNativeCoreSubsystem管理インスタンス 
	UPROPERTY()
	TObjectPtr<UVoicevoxWebApiObject> WebInstance;
	
	//! 初期化済みフラグ
	UPROPERTY()
	bool bIsInitialized = false;

	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------
	
	/**
	 * @fn
	 * 各VOICEVOX COREの設定情報を内部メモリに加える
	 * @brief 各VOICEVOX COREの話者名や話者IDのリスト、サポートデバイス、バージョン情報、GPUモード状態を各変数へ追加
	 * @param [in] CoreName : プラグインに定義したコア名
	 * @param [in] SupportedDevices
	 * @param [in] Version
	 * @param [in] bIsGpuMode
	 */
	void AddVoicevoxConfigData(const FString& CoreName, FVoicevoxSupportedDevices SupportedDevices, const FString& Version, const bool bIsGpuMode);
	
public:

	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------
	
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
	// Subsystem管理インスタンス初期化
	//--------------------------------

	/**
	 * @brief VoicevoxNativeCoreSubsystem管理インスタンスの初期化処理実行
	 */
	void NativeInitialize() const;

	/**
	 * @brief VoicevoxWebApiSubsystem管理インスタンスの初期化処理実行
	 */
	void WebInitialize() const;
	
	//----------------------------------------------------------------
	// VOICEVOX CORE APIアクセス関数
	//----------------------------------------------------------------
	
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
     * @detail
     * VOICEVOXの初期化処理は何度も実行可能。use_gpuを変更して実行しなおすことも可能。
     * 最後に実行したuse_gpuに従って他の関数が実行される。
     * 初期化処理はUE::Tasks::Launchで非同期に行われる
     *
     * ※メインスレッドが暫く止まるほど重いので、非同期で処理してください。（UE::Tasks::Launch等）
     */
    bool Initialize(bool bUseGPU, int CPUNumThreads = 0, bool bLoadAllModels = false);

	/**
	 * @brief 全てのVOICEVOX CORE 初期化が完了しているか
	 * @return 全て初期化済みであればtrue、何かしらのCOREの初期化が失敗したらfalse
	 */
	bool GetIsInitialize() const;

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
	void Finalize();

	//--------------------------------
	// VOICEVOX CORE OpenJtake関連
	//--------------------------------
	
	/**
	 * @brief 日本語のテキストを解析する。
	 * @param [in] Text 日本語テキスト
	 * @returns OpenJTakから解析されたAccentPhrase (アクセント句)の配列
	 */
	TArray<FVoicevoxAccentPhrase> OpenJTalkRcAnalyze(const FString& Text) const;
	
	//--------------------------------
	// VOICEVOX CORE LoadModel関連(旧API)
	//--------------------------------

	/**
	 * @fn
	 * VOICEVOX COREのモデルをロード実行
	 * @brief モデルをロードする。
	 * @param StyleId スタイルID
	 * @detail
	 * 必ずしも話者とモデルが1:1対応しているわけではない。
	 *
	 * ※モデルによってはメインスレッドが暫く止まるほど重いので、その場合は非同期で処理してください。（UE::Tasks::Launch等）
	 */
	bool LoadModel(VoicevoxStyleId StyleId) const;

	//--------------------------------
	// VOICEVOX CORE VMM関連
	//--------------------------------
	
	/**
	 * @brief　VVMファイルのロード実行
	 * @param [in] VvmFileName vvmファイル名
	 * @returns 読み込み結果
	 */
	bool LoadVoiceModel(const FString& VvmFileName) const;

	/**
	 * @brief　全てのVVMファイルを開く。
	 * @returns 読み込み結果
	 */
	bool AllLoadVoiceModel() const;

	/**
	 * @breaf 音声モデルの読み込みを解除する。
	 * @param [in] VvmFileName vvmファイル名
	 * @returns 解除処理の結果
	 */
	 bool UnloadVoiceModel(const FString& VvmFileName) const;

	/**
	 * @breaf 指定したvvmファイル名が読み込まれているか判定する。
	 * @param [in] VvmFileName vvmファイル名
	 * @returns モデルが読み込まれているかどうか
	 */
	bool IsLoadedVoiceModel(const FString& VvmFileName) const;
	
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
	FVoicevoxAudioQuery GetAudioQuery(VoicevoxStyleId StyleId, const FString& Message, bool bKana) const;

	/**
	 * @brief AccentPhraseの配列からAudioQueryを作る
	 * @param [in] AccentPhrases AccentPhraseの配列
	 * @return AudioQuery情報が格納されたjson形式の構造体
	 */
	FVoicevoxAudioQuery GetAudioQueryFromAccentPhrases(const TArray<FVoicevoxAccentPhrase>& AccentPhrases) const;
	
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
	TArray<uint8> RunTextToSpeech(VoicevoxStyleId StyleId, const FString& Message, bool bKana, bool bEnableInterrogativeUpspeak) const;
	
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
	TArray<uint8> RunSynthesis(const char* AudioQueryJson, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak) const;

	/**
	 * @fn
	 * VOICEVOX COREのvoicevox_synthesisを実行
	 * @brief AudioQueryを音声データに変換する。
	 * @param[in] AudioQuery jsonフォーマットされた AudioQuery構造体
	 * @param[in] StyleId スタイルID
	 * @param[in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 * @return 音声データを出力する先のポインタ。使用が終わったらvoicevox_wav_freeで開放する必要がある
	 * @details
	 * ※メインスレッドが暫く止まるほど重いので、非同期で処理してください。（UE::Tasks::Launch等）
	 */
	TArray<uint8> RunSynthesis(const FVoicevoxAudioQuery& AudioQuery, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak) const;

	/**
	 * @fn
	 * VOICEVOX COREのvoicevox_synthesisを実行
	 * @brief AudioQueryアセットデータを音声データに変換する。
	 * @param[in] VoicevoxQuery AudioQueryアセットデータ
	 * @param[in] bEnableInterrogativeUpspeak 疑問文の調整を有効にする
	 * @return 音声データを出力する先のポインタ。使用が終わったらvoicevox_wav_freeで開放する必要がある
	 * @details
	 * ※メインスレッドが暫く止まるほど重いので、非同期で処理してください。（UE::Tasks::Launch等）
	 */
	TArray<uint8> RunSynthesis(const UVoicevoxQuery& VoicevoxQuery, bool bEnableInterrogativeUpspeak) const;

	/**
	 * @brief 日本語テキストから、AccentPhrase (アクセント句)の配列を生成する。
	 * @param [in] StyleId スタイルID
	 * @param [in] Text 音声データに変換する日本語テキスト
	 * @param [in] bKana AquesTalk形式のkanaとしてテキストを解釈する
	 * @returns AccentPhrase (アクセント句)の配列
	 */
	TArray<FVoicevoxAccentPhrase> SynthesizerCreateAccentPhrases(VoicevoxStyleId StyleId, const FString& Text, bool bKana) const;

	/**
	 * @brief AccentPhraseの配列の指定パラメータを、特定の声で生成しなおす。
	 * @param [in] ReplaceType 実行する再生成APIのタイプ
	 * @param [in] AccentPhrases AccentPhraseの配列
	 * @param [in] StyleId スタイルID
	 * @returns AccentPhrase (アクセント句)の配列
	 */
	TArray<FVoicevoxAccentPhrase> SynthesizerReplace(EReplaceType ReplaceType, const TArray<FVoicevoxAccentPhrase>& AccentPhrases, VoicevoxStyleId StyleId) const;
	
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
	 FVoicevoxFrameAudioQuery SynthesizerCreateSingFrameAudioQuery(const FVoicevoxScore& Score, VoicevoxStyleId StyleId) const;

	/**
	 * @brief 楽譜から歌唱音声合成用のクエリを作成する。
	 *
	 * @param [in] Score  楽譜情報アセット
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 *
	 * @returns 歌唱音声合成用のクエリ（FrameAudioQuery型）　失敗した場合は空のデータが入る
	 */
	FVoicevoxFrameAudioQuery SynthesizerCreateSingFrameAudioQuery(const UVoicevoxSingScore& Score, VoicevoxStyleId StyleId) const;
	
	/**
	 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとの基本周波数を生成する。
	 *
	 * @param [in] Score 楽譜情報
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 *
	 * @returns フレームごとの基本周波数
	 */
	 TArray<float> SynthesizerCreateSingFrameF0(const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, VoicevoxStyleId StyleId) const;

	/**
	 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとの基本周波数を生成する。
	 *
	 * @param [in] Score 楽譜情報
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリアセット
	 *
	 * @returns フレームごとの基本周波数
	 */
	TArray<float> SynthesizerCreateSingFrameF0(const FVoicevoxScore& Score, const UVoicevoxSingFrameQuery& FrameAudioQuery) const;
	
	/**
	 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとの基本周波数を生成する。
	 *
	 * @param [in] Score 楽譜情報アセット
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリアセット
	 *
	 * @returns フレームごとの基本周波数
	 */
	TArray<float> SynthesizerCreateSingFrameF0(const UVoicevoxSingScore& Score, const UVoicevoxSingFrameQuery& FrameAudioQuery) const;
	
	/**
	 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとの音量を生成する。
	 *
	 * @param [in] Score 楽譜情報
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 *
	 * @returns フレームごとの音量
	 */
	 TArray<float> SynthesizerCreateSingFrameVolume(const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, VoicevoxStyleId StyleId) const;

	/**
	 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとの音量を生成する。
	 *
	 * @param [in] Score 楽譜情報
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリアセット
	 *
	 * @returns フレームごとの音量
	 */
	TArray<float> SynthesizerCreateSingFrameVolume(const FVoicevoxScore& Score, const UVoicevoxSingFrameQuery& FrameAudioQuery) const;
	
	/**
	 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとの音量を生成する。
	 *
	 * @param [in] Score 楽譜情報アセット
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリアセット
	 *
	 * @returns フレームごとの音量
	 */
	TArray<float> SynthesizerCreateSingFrameVolume(const UVoicevoxSingScore& Score, const UVoicevoxSingFrameQuery& FrameAudioQuery) const;
	
	/**
	 * @brief 歌唱音声合成を行う。
	 *
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID
	 *
	 * @returns 音声データを出力する先のポインタ。
	 */
	 TArray<uint8> SynthesizerFrameSynthesis(const FVoicevoxFrameAudioQuery& FrameAudioQuery, VoicevoxStyleId StyleId) const;
	
	/**
	 * @brief 歌唱音声合成を行う。
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリアセット
	 * @returns 音声データを出力する先のポインタ。
	 */
	TArray<uint8> SynthesizerFrameSynthesis(const UVoicevoxSingFrameQuery& FrameAudioQuery) const;
	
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
	 VoicevoxResultCode VoicevoxValidate(EVoicevoxCoreValidateType Type, const FString& Json) const;

	/**
	 * @brief 与えられた2つのJSONの組み合わせが不正であるときエラーを返す。
	 * @param [in] Type チェックしたい組み合わせの種類
	 * @param [in] Json JSON文字列（16.4時点では`Score`型のJSONのみ）
	 * @param [in] Json2 JSON文字列 その２（16.4時点では`FrameAudioQuery`型のJSONのみ）
	 *
	 * @returns 成功時には ::VOICEVOX_RESULT_OK 、失敗時には対応するエラーコード
	 */
	 VoicevoxResultCode VoicevoxValidate(EVoicevoxCoreMultiValidateType Type, const FString& Json, const FString& Json2) const;
	
	//--------------------------------
	// VOICEVOX CORE LipSync関連
	//--------------------------------
	
	/**
	 * @brief VOICEVOX COREで取得したAudioQuery元に、中品質なLipSyncに必要なデータリストを取得(Blueprint公開ノード)
	 * @param[in] AudioQuery AudioQuery構造体
	 * @param[in] bIsSimple 簡易のリップシンクで再生するか
	 * @param[in] PitchModulation USoundWave再生時のピッチ
	 * @return AudioQuery情報を元に生成した、中品質のLipSyncに必要なデータリスト
	 */
	static TArray<FVoicevoxLipSync> GetLipSyncList(FVoicevoxAudioQuery AudioQuery, bool bIsSimple = false, float PitchModulation = 1.0f);
	
	//--------------------------------
	// VOICEVOX CORE Meta関連
	//--------------------------------
	
	/**
	 * @fn
	 * メタ情報を取得する
	 * @brief 話者名や話者IDのリストを取得する
	 * @return メタ情報が格納されたjson形式の構造体
	 */
	TArray<FVoicevoxMeta> GetMetaList() const;

	/**
	 * @fn
	 * 指定のVoicevoxVoiceModelFileからメタ情報を取得する
	 * @brief 話者名や話者IDのリストを取得する
	 * @param [in] VvmFileName vvmファイル名
	 * @return メタ情報が格納されたjson形式の構造体リスト、ない場合は空のリスト
	 */
	TArray<FVoicevoxMeta> GetVoiceModelFileMetaList(const FString& VvmFileName) const;

	/**
	 * @brief 全てのVoicevoxVoiceModelFileからメタ情報を取得する
	 * @param [in] Type : 取得するMetaの種類
	 * @return メタ情報が格納されたjson形式の構造体リスト、ない場合は空のリスト
	 */
	TArray<FVoicevoxMeta> GetAllVoiceModelFileMetaList(EGetMetaType Type) const;
	
	/**
	 * @fn
	 * メタ情報から指定したStyleIdの名前を取得する
	 * @brief 指定したStyleIdの名前を取得する
	 * @return 指定したStyleId名前
	 */
	FString GetMetaName(VoicevoxStyleId StyleId) const;

	/**
	 * @brief StyleIdをキーとした全てのVoicevoxVoiceModelFile名を格納したTMapを取得
	 * @return StyleIdをキーとしたVoicevoxVoiceModelFile名のTMap
	 */
	TMap<int, FString> GetVvmFileNameMapToStyleId() const;
	
	//--------------------------------
	// VOICEVOX CORE Version関連
	//--------------------------------
	
	/**
	 * @brief VOICEVOX COREのバージョンを取得する
	 * @return SemVerでフォーマットされたバージョン
	 */
	 FString GetVoicevoxVersion(const FString& CoreName);

	//--------------------------------
	// VOICEVOX CORE GpuMode関連
	//--------------------------------
	
	/**
	 * @brief ハードウェアアクセラレーションがGPUモードか判定する
	 * @return GPUモードならtrue、そうでないならfalse
	 */
	bool IsGpuMode(const FString& CoreName);

	//--------------------------------
	// VOICEVOX CORE SupportedDevices関連
	//--------------------------------
	
	/**
	 * @brief サポートデバイス情報を取得する
	 * @return サポートデバイス情報の構造体
	 */
	FVoicevoxSupportedDevices GetSupportedDevices(const FString& CoreName);

	//--------------------------------
	// VOICEVOX CORE プラグイン名取得
	//--------------------------------
	
	/**
	 * @brief 初期化済みのネイティブコア名を取得
	 * @return 初期化済みのネイティブコア名のリスト
	 */
	TArray<FString> GetCoreNameList();
	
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
	VoicevoxUserDictWord UserDictWordMake(const FString& Surface, const FString& Pronunciation, uintptr_t AccentType) const;
	
	/**
	 * @brief ユーザー辞書を構築する。
	 * @param [in] DictPath 読み込む辞書ファイルのパス
	 * @returns 初期化が成功したか
	 */
	bool UserDictInitialize(const FString& DictPath = TEXT("")) const;
	
	/**
	 * @brief ユーザー辞書アセットから単語を登録する
	 * @param [in] UserDictWordAsset ユーザー辞書アセット
	 * @returns 追加した単語のUUIDをキーとしたMap
	 */
	TMap<FGuid, FVoicevoxCoreUserDictWord> UserDictAssetAddWord(UVoicevoxUserDictWord& UserDictWordAsset) const;
	
	/**
	 * @brief ユーザー辞書に単語を追加する。
	 *
	 * @param [in] Word 追加する単語
	 * @returns 追加した単語のUUID
	 */
	TArray<uint8_t> UserDictAddWord(const VoicevoxUserDictWord* Word) const;

	/**
	 * @brief ユーザー辞書に単語を追加する。
	 *
	 * @param [in] Word 追加する単語
	 * @returns 追加した単語のUUID
	 */
	FGuid UserDictAddWordToCreateGuid(const VoicevoxUserDictWord* Word) const;
	
	/**
	 * @brief ユーザー辞書の単語を更新する。
	 *
	 * @param [in] WordUuid 更新する単語のUUID
	 * @param [in] Word 新しい単語のデータ
	 * @returns 結果
	 */
	bool RewriteUserDictWord(const TArray<uint8_t>& WordUuid, const VoicevoxUserDictWord *Word) const;

	/**
	 * @brief ユーザー辞書の単語を更新する。
	 *
	 * @param [in] WordUuid 更新する単語のUUID
	 * @param [in] Word 新しい単語のデータ
	 * @returns 結果
	 */
	bool RewriteUserDictWord(FGuid WordUuid, const VoicevoxUserDictWord *Word) const;
	
	/**
	 * @brief ユーザー辞書から単語を削除する。
	 *
	 * @param [in] WordUuid 削除する単語のUUID
	 * @returns 結果
	 */
	bool DeleteUserDictWord(const TArray<uint8_t>& WordUuid) const;
	
	/**
	 * @brief ユーザー辞書から単語を削除する。
	 *
	 * @param [in] WordUuid 削除する単語のUUID
	 * @returns 結果
	 */
	bool DeleteUserDictWord(FGuid WordUuid) const;
	
	/**
	 * @brief ユーザー辞書の単語を取得する。
	 * @returns 登録したユーザー辞書の単語マップ
	 */
	TMap<FGuid, FVoicevoxRegisteredUserDictWord> GetUserDictWord() const;

	/**
	 * @brief ユーザー辞書をファイルに保存する。
	 * @param [in] Path 保存先のファイルパス
	 * @returns 結果
	 */
	bool UserDictSave(const FString& Path) const;
	
	/**
	 * @brief ユーザー辞書を破棄する。
	 */
	void UserDictDelete() const;
};