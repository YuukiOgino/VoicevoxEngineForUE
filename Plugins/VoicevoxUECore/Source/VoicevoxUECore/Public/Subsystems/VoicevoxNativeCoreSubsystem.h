// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxNativeCoreSubsystem.h
 * @brief VOICEVOX COREのネイティブライブラリのAPIを実行する基礎Subsystemヘッダーファイル
 * @author Yuuki Ogino
 */

#pragma once

#include "CoreMinimal.h"
#include "VoicevoxCoreApiSubsystem.h"
#include "Subsystems/Subsystem.h"
#include "VoicevoxNativeCoreSubsystem.generated.h"

/**
 * @class UVoicevoxNativeCoreSubsystem
 * @brief VOICEVOX COREのネイティブライブラリのAPIを実行する基礎Subsystemクラス
 */
UCLASS(Abstract, MinimalAPI)
class UVoicevoxNativeCoreSubsystem : public UVoicevoxCoreApiSubsystem
{
	GENERATED_BODY()
protected:
	
	//----------------------------------------------------------------
	// Variable
	//----------------------------------------------------------------

	//! VOICEVOX COREライブラリハンドル
	void* CoreLibraryHandle = nullptr;

	//! 音声シンセサイザ
	VoicevoxSynthesizer* Synthesizer = nullptr;

	//! テキスト解析器としてのOpen JTalk。
	OpenJtalkRc* OpenJTalk = nullptr;

	//! 読み込んだモデルIDマップ 
	TMap<FString, TArray<uint8>> ModelIdMap;
	
	//! ネイティブ用ユーザ辞書ポインタ
	VoicevoxUserDict* NativeUserDict = nullptr;
	
	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------

public:
	
	//--------------------------------
	// コンストラクタ
	//--------------------------------

	/**
	 * @brief コンストラクタ
	 */
	UVoicevoxNativeCoreSubsystem() = default;
	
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
	VOICEVOXUECORE_API virtual bool ApiInitialize(bool bUseGPU, int CPUNumThreads = 0, bool bLoadAllModels = false) override;

	/**
	 * @brief デフォルトの初期化オプションを生成する
	 * @return デフォルト値が設定された初期化オプション
	 */
	VOICEVOXUECORE_API virtual VoicevoxInitializeOptions MakeDefaultInitializeOptions() override;

	//--------------------------------
	// VOICEVOX CORE Finalize関連
	//--------------------------------
	
	/**
	 * @fn
	 * VOICEVOX CORE 終了処理
	 * @brief 終了処理を行う。以降VOICEVOXのAPIを利用するためには再度Initializeメソッドを行う必要がある。
	 */
	VOICEVOXUECORE_API virtual void Finalize() override;

protected:

	/**
	 * @brief VoicevoxSynthesizer を<b>構築</b>する。
	 * @param [in] OnnxRuntime
	 * @param[in] bUseGPU			trueならGPU用、falseならCPU用の初期化を行う
	 * @param[in] CPUNumThreads		推論に用いるスレッド数を設定する。0の場合論理コア数の半分か、物理コア数が設定される
	 * @returns 結果
	 */
	VOICEVOXUECORE_API bool SynthesizerNew(const VoicevoxOnnxruntime& OnnxRuntime, bool bUseGPU, int CPUNumThreads);
	
	/**
	 * @brief VoicevoxSynthesizer を<b>破棄</b>する。
	 * 破棄対象への他スレッドでのアクセスが存在する場合、それらがすべて終わるのを待ってから破棄する。
	 * この関数の呼び出し後に破棄し終えた対象にアクセスすると、プロセスを異常終了する。
	 */
	VOICEVOXUECORE_API void SynthesizerDelete();
	
	//--------------------------------
	// VOICEVOX CORE ONNX Runtime関連
	//--------------------------------
	
	/**
	 * @brief VoicevoxOnnxruntime のインスタンスを得る。
	 * @returns VoicevoxOnnxruntime のインスタンス
	 */
	VOICEVOXUECORE_API const VoicevoxOnnxruntime* SynthesizerGetOnnxRuntime();
	
	/**
	 * @brief VoicevoxOnnxruntime のインスタンスが既に作られているならそれを得る。 作られていなければ`NULL`を返す。
	 * @returns VoicevoxOnnxruntime のインスタンス
	 */
	VOICEVOXUECORE_API const VoicevoxOnnxruntime* GetOnnxRuntime();

	/**
	 * @brief ONNX Runtimeをロードして初期化する。
	 * 一度成功したら、以後は引数を無視して同じ参照を返す。
	 *
	 * @param [in] Option オプション
	 * @returns VoicevoxOnnxruntime のインスタンス
	 */
	VOICEVOXUECORE_API const VoicevoxOnnxruntime* OnnxRuntimeLoadOnce(const VoicevoxLoadOnnxruntimeOptions& Option);
	
	/**
	 * @brief ONNX Runtimeを初期化する。
	 * 一度成功したら以後は同じ参照を返す。
	 *
	 * @returns VoicevoxOnnxruntime のインスタンス
	 */
	VOICEVOXUECORE_API const VoicevoxOnnxruntime* OnnxRuntimeInitOnce();

	/**
	 * @brief デフォルトのvoicevox_onnxruntime_load_once のオプションを生成する。
	 * @return デフォルトのvoicevox_onnxruntime_load_once のオプション
	 */
	VOICEVOXUECORE_API VoicevoxLoadOnnxruntimeOptions MakeDefaultLoadOnnxRuntimeOptions();
	
public:
	
	/**
	 * @brief ONNX Runtimeの動的ライブラリの、バージョン付きのファイル名を取得。
	 * WindowsとAndroidでは ::voicevox_get_onnxruntime_lib_unversioned_filename と同じ。
	 * @return ONNX Runtimeの動的ライブラリの、バージョン付きのファイル名
	 */
	VOICEVOXUECORE_API FString GetOnnxRuntimeLibVersionedFilename();

	/**
	 * @brief ONNX Runtimeの動的ライブラリの、バージョン無しのファイル名を取得。
	 * @return ONNX Runtimeの動的ライブラリの、バージョン無しのファイル名。
	 */
	VOICEVOXUECORE_API FString GetOnnxRuntimeLibUnversionedFilename();

	//--------------------------------
	// VOICEVOX CORE OpenJtake関連
	//--------------------------------
	
protected:
	
	/**
	 * @brief OpenJtakeのディレクトリ名を取得
	 * @return OpenJtakeのディレクトリ名
	 */
	virtual FString GetOpenJTakeDirectoryName() { return FString(); }

	/**
	 * @brief テキスト解析器としてのOpen JTalkを作成する。
	 * @return 取得結果
	 */
	VOICEVOXUECORE_API bool OpenJTalkRcNew();
	
	/**
	 * @brief OpenJtalkRc を<b>破棄</b>(_destruct_)する。
	 * 破棄対象への他スレッドでのアクセスが存在する場合、それらがすべて終わるのを待ってから破棄する。
	 * この関数の呼び出し後に破棄し終えた対象にアクセスすると、プロセスを異常終了する。
	 */
	VOICEVOXUECORE_API void OpenJTalkRcDelete();

	/**
	 * @brief OpenJtalkの使うユーザー辞書を設定する。
	 * この関数を呼び出した後にユーザー辞書を変更した場合、再度この関数を呼び出す必要がある。
	 * @param [in] UserDict ユーザー辞書
	 */
	VOICEVOXUECORE_API bool OpenJTalkRcUseUserDict(const VoicevoxUserDict* UserDict);
	
public:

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
	VOICEVOXUECORE_API virtual bool LoadModel(VoicevoxStyleId StyleId) override;

	/**
	 * @fn
	 * VOICEVOX COREに該当のスピーカーモデルが存在するか
	 * @brief 使用するCOREにスピーカーモデルが存在するか
	 * @param StyleId スタイルID
	 * @return 存在したらtrue、無い場合はfalse
	 */
	VOICEVOXUECORE_API virtual bool IsModel(VoicevoxStyleId StyleId) override;

	//--------------------------------
	// VOICEVOX CORE VMM関連
	//--------------------------------

protected:
	/**
	 * @brief VVMファイルを開く。
	 *
	 * @param [in] Path vvmファイルへのUTF-8のファイルパス
	 * @param [out] Model 構築先
	 *
	 * @returns 結果
	 */
	VOICEVOXUECORE_API bool VoiceModelFileOpen(const FString& Path, VoicevoxVoiceModelFile** Model);

	/**
	 * 音声モデルを読み込む。
	 * @param [in] Model 音声モデル
	 *
	 * @returns 結果
	 */
	VOICEVOXUECORE_API bool SynthesizerLoadVoiceModel(const VoicevoxVoiceModelFile& Model);
	
	/**
	 * @brief VoicevoxVoiceModelFile を、所有しているファイルディスクリプタを閉じた上で<b>破棄</b>(_destruct_)する。ファイルの削除(_delete_)<b>ではない</b>。
	 * 破棄対象への他スレッドでのアクセスが存在する場合、それらがすべて終わるのを待ってから破棄する。
	 * この関数の呼び出し後に破棄し終えた対象にアクセスすると、プロセスを異常終了する。
	 *
	 * @param [in] Model 破棄対象。nullable
	 */
	VOICEVOXUECORE_API void VoiceModelFileDelete(VoicevoxVoiceModelFile& Model);

	/**
	 * @brief  VoicevoxVoiceModelFile からIDを取得する。
	 *
	 * @param [in] Model 音声モデル
	 * @return 音声モデルID。
	 */
	VOICEVOXUECORE_API TArray<uint8_t> VoiceModelFileId(const VoicevoxVoiceModelFile& Model);

public:
	
	/**
	 * @brief　VVMファイルのロード実行
	 * @param [in] VvmFileName vvmファイル名
	 * @returns 読み込み結果
	 *
	 * @detail
	 * モデルによってはメインスレッドが暫く止まるほど重いので、その場合は非同期で処理してください。（UE::Tasks::Launch等）
	 */
	VOICEVOXUECORE_API virtual bool LoadVoiceModel(const FString VvmFileName) override;

	/**
	 * @brief　全てのVVMファイルを開く。
	 * @returns 読み込み結果
	 *
	 * @detail
	 * メインスレッドが暫く止まるほど重いので、その場合は非同期で処理してください。（UE::Tasks::Launch等）
	 */
	VOICEVOXUECORE_API virtual bool AllLoadVoiceModel() override;

	/**
	 * @breaf 音声モデルの読み込みを解除する。
	 * @param [in] VvmFileName vvmファイル名
	 * @returns 解除処理の結果
	 */
	VOICEVOXUECORE_API virtual bool UnloadVoiceModel(FString VvmFileName) override;

	/**
	 * @breaf 指定したIDの音声モデルが読み込まれているか判定する。
	 * @param [in] VvmFileName vvmファイル名
	 * @returns モデルが読み込まれているかどうか
	 */
	VOICEVOXUECORE_API virtual bool IsLoadedVoiceModel(FString VvmFileName) override;
	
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
	VOICEVOXUECORE_API virtual FVoicevoxAudioQuery GetAudioQuery(VoicevoxStyleId StyleId, const FString& Message, bool bKana) override;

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
	VOICEVOXUECORE_API virtual TArray<uint8> RunTextToSpeech(VoicevoxStyleId StyleId, const FString& Message, bool bKana, bool bEnableInterrogativeUpspeak) override;

	/**
	 * @brief デフォルトのテキスト音声合成オプションを生成する
	 * @return テキスト音声合成オプション
	 */
	VOICEVOXUECORE_API virtual VoicevoxTtsOptions MakeDefaultTtsOptions() override;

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
	VOICEVOXUECORE_API virtual TArray<uint8> RunSynthesis(const char* AudioQueryJson, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak) override;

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
	VOICEVOXUECORE_API virtual TArray<uint8> RunSynthesis(const FVoicevoxAudioQuery& AudioQuery, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak) override;

	/**
	 * @brief 日本語テキストから、AccentPhrase (アクセント句)の配列を生成する。
	 * @param [in] StyleId スタイルID
	 * @param [in] Text 音声データに変換する日本語テキスト
	 * @param [in] bKana AquesTalk形式のkanaとしてテキストを解釈する
	 * @returns AccentPhrase (アクセント句)の配列
	 */
	VOICEVOXUECORE_API virtual TArray<FVoicevoxAccentPhrase> SynthesizerCreateAccentPhrases(VoicevoxStyleId StyleId, const FString& Text, bool bKana) override;

	/**
	 * @brief AccentPhraseの配列の指定パラメータを、特定の声で生成しなおす。
	 * @param [in] ReplaceType 実行する再生成APIのタイプ
	 * @param [in] AccentPhrases AccentPhraseの配列
	 * @param [in] StyleId スタイルID
	 * @returns AccentPhrase (アクセント句)の配列
	 */
	VOICEVOXUECORE_API virtual TArray<FVoicevoxAccentPhrase> SynthesizerReplace(EReplaceType ReplaceType, TArray<FVoicevoxAccentPhrase> AccentPhrases, VoicevoxStyleId StyleId) override;
	
	/**
	 * @brief デフォルトの `voicevox_synthesis` のオプションを生成する
	 * @return デフォルト値が設定された `voicevox_synthesis` のオプション
	 */
	VOICEVOXUECORE_API virtual VoicevoxSynthesisOptions MakeDefaultSynthesisOptions() override;
	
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
	VOICEVOXUECORE_API virtual FVoicevoxFrameAudioQuery SynthesizerCreateSingFrameAudioQuery(FVoicevoxScore Score, VoicevoxStyleId StyleId) override;

	/**
	 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとの基本周波数を生成する。
	 *
	 * @param [in] Score 楽譜情報
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 *
	 * @returns フレームごとの基本周波数
	 */
	VOICEVOXUECORE_API virtual TArray<float> SynthesizerCreateSingFrameF0(FVoicevoxScore Score, FVoicevoxFrameAudioQuery FrameAudioQuery, VoicevoxStyleId StyleId) override;

	/**
	 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとの音量を生成する。
	 *
	 * @param [in] Score 楽譜情報
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID(Typeがsingのみ)
	 *
	 * @returns フレームごとの音量
	 */
	VOICEVOXUECORE_API virtual TArray<float> SynthesizerCreateSingFrameVolume(FVoicevoxScore Score, FVoicevoxFrameAudioQuery FrameAudioQuery, VoicevoxStyleId StyleId) override;

	/**
	 * @brief 歌唱音声合成を行う。
	 *
	 * @param [in] FrameAudioQuery フレームごとの音声合成用のクエリ
	 * @param [in] StyleId スタイルID
	 *
	 * @returns 音声データを出力する先のポインタ。
	 */
	VOICEVOXUECORE_API virtual TArray<uint8> SynthesizerFrameSynthesis(FVoicevoxFrameAudioQuery FrameAudioQuery, VoicevoxStyleId StyleId) override;
	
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
	
protected:

	/**
	 * @brief VoicevoxVoiceModelFile からメタ情報を取得する。
	 * @param [in] Model 音声モデル
	 * @returns VoicevoxVoiceModelFileのメタ情報
	 */
	VOICEVOXUECORE_API TArray<FVoicevoxMeta> VoiceModelFileCreateMetas(const VoicevoxVoiceModelFile& Model);

	/**
	 * @brief コアライブラリをロード済みか
	 * @return ローダ済みで参照可能な場合はtrue、それ以外はfalse
	 */
	VOICEVOXUECORE_API bool IsValidCoreLibraryHandle();

	/**
	 * @brief プラットフォームのフォルダ名を取得
	 * @return プラットフォームのフォルダ名。空の場合は非対応
	 */
	VOICEVOXUECORE_API FString GetPlatformFolderName();
	
public:
	/**
	 * @fn
	 * メタ情報を取得する
	 * @brief 話者名や話者IDのリストを取得する
	 * @return メタ情報が格納されたjson形式の構造体リスト
	 */
	VOICEVOXUECORE_API virtual TArray<FVoicevoxMeta> GetMetaList() override;

	/**
	 * @fn
	 * 指定のVoicevoxVoiceModelFileからメタ情報を取得する
	 * @brief 話者名や話者IDのリストを取得する
	 * @param [in] VvmFileName vvmファイル名
	 * @return メタ情報が格納されたjson形式の構造体リスト、ない場合は空のリスト
	 */
	VOICEVOXUECORE_API virtual TArray<FVoicevoxMeta> GetVoiceModelFileMetaList(const FString VvmFileName) override;

	/**
	 * @brief 全てのVoicevoxVoiceModelFileからメタ情報を取得する
	 * @return メタ情報が格納されたjson形式の構造体リスト、ない場合は空のリスト
	 */
	VOICEVOXUECORE_API virtual TArray<FVoicevoxMeta> GetAllVoiceModelFileMetaList(EGetMetaType Type) override;

	/**
	 * @brief StyleIdをキーとした全てのVoicevoxVoiceModelFile名を格納したTMapを取得
	 * @return StyleIdをキーとしたVoicevoxVoiceModelFile名のTMap
	 */
	VOICEVOXUECORE_API virtual TMap<int, FString> GetVvmFileNameMapToStyleId();
	
	/**
	 * @brief サポートデバイス情報を取得する
	 * @return サポートデバイス情報の構造体
	 */
	VOICEVOXUECORE_API virtual FVoicevoxSupportedDevices GetSupportedDevices() override;

	/**
	 * @brief VOICEVOX COREのバージョンを取得する
	 * @return SemVerでフォーマットされたバージョン
	 */
	VOICEVOXUECORE_API virtual FString GetVoicevoxVersion() override;

	/**
	 * @brief ハードウェアアクセラレーションがGPUモードか判定する
	 * @return GPUモードならtrue、そうでないならfalse
	 */
	VOICEVOXUECORE_API virtual bool IsGpuMode() override;

	//--------------------------------
	// VOICEVOX CORE Free関連
	//--------------------------------

protected:
	
	/**
	 * @fn
	 * VOICEVOX COREのvoicevox_ttsで生成した音声データを開放
	 * @brief voicevox_tts等で生成した音声データを開放する
	 * @param Wav 開放する音声データのポインタ
	 */
	VOICEVOXUECORE_API void WavFree(uint8* Wav);

	/**
	 * @brief JSON文字列を解放する。
	 *
	 * @param [in] JsonData 解放するJSON文字列。nullable
	 */
	VOICEVOXUECORE_API void JsonFree(char* JsonData);

	//--------------------------------
	// VOICEVOX CORE Dict関連
	//--------------------------------

public:
	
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
	 * @param [in] ParentUserDict コピーする別のライブラリのユーザー辞書ポインタ
	 * @returns 初期化が成功したか
	 */
	VOICEVOXUECORE_API bool UserDictInitialize(const FString& DictPath = TEXT(""), const VoicevoxUserDict* ParentUserDict = nullptr);
	
	/**
	 * @brief 生成したユーザー辞書を構築する。
	 * @returns VoicevoxUserDict
	 */
	VOICEVOXUECORE_API VoicevoxUserDict* GetNativeUserDict() const;
	
	/**
	 * @brief 生成したユーザー辞書を破棄する。
	 */
	VOICEVOXUECORE_API void NativeUserDictDelete();

	/**
	 * @brief ユーザー辞書に単語を追加する。
	 *
	 * @param [in] Word 追加する単語
	 * @param [in] ParentUserDict コピーする別のライブラリのユーザー辞書ポインタ
	 * @returns 追加した単語のUUID
	 */
	VOICEVOXUECORE_API TArray<uint8_t> AddUserDictWord(const VoicevoxUserDictWord* Word, const VoicevoxUserDict* ParentUserDict = nullptr);
	
protected:
	
	/**
	 * @brief ユーザー辞書を構築する。
	 * @returns VoicevoxUserDict
	 */
	VOICEVOXUECORE_API VoicevoxUserDict* UserDictNew();

	/**
	 * @brief ユーザー辞書にファイルを読み込ませる。
	 * @param [in] UserDict ユーザー辞書
	 * @param [in] DictPath 読み込む辞書ファイルのパス
	 * @returns 結果
	 */
	VOICEVOXUECORE_API bool UserDictLoad(const VoicevoxUserDict* UserDict, const FString& DictPath);
	
	/**
	 * @brief ユーザー辞書に単語を追加する。
	 *
	 * @param [in] Word 追加する単語
	 * @returns 追加した単語のUUID
	 */
	VOICEVOXUECORE_API TArray<uint8_t> UserDictAddWord(const VoicevoxUserDictWord* Word);

public:
	
	/**
	 * @brief ユーザー辞書の単語を更新する。
	 *
	 * @param [in] WordUuid 更新する単語のUUID
	 * @param [in] Word 新しい単語のデータ
	 * @returns 結果
	 */
	VOICEVOXUECORE_API bool UserDictUpdateWord(const TArray<uint8_t>& WordUuid, const VoicevoxUserDictWord *Word);

	/**
	 * @brief ユーザー辞書から単語を削除する。
	 *
	 * @param [in] WordUuid 削除する単語のUUID
	 * @returns 結果
	 */
	VOICEVOXUECORE_API bool UserDictRemoveWord(const TArray<uint8_t>& WordUuid);
	
	/**
	 * @brief ユーザー辞書の単語を取得する。
	 * @returns 登録したユーザー辞書の単語マップ
	 */
	VOICEVOXUECORE_API TMap<FGuid, FVoicevoxRegisteredUserDictWord> GetUserDictWord();
	
protected:
	
	/**
	 * @brief ユーザー辞書の単語をJSON形式で出力する。
	 * @returns output_json
	 */
	VOICEVOXUECORE_API FString UserDictToJson();
	
	/**
	 * @brief 他のユーザー辞書をインポートする。
	 * @param [in] UserDict ユーザー辞書
	 * @param [in] OtherDict インポートするユーザー辞書
	 * @returns 結果
	 */
	VOICEVOXUECORE_API bool UserDictImport(const VoicevoxUserDict* UserDict, const  VoicevoxUserDict* OtherDict);

public:
	
	/**
	 * @brief ユーザー辞書をファイルに保存する。
	 * @param [in] Path 保存先のファイルパス
	 * @returns 結果
	 */
	VOICEVOXUECORE_API bool UserDictSave(const FString& Path);
	
protected:
	
	/**
	 * @brief ユーザー辞書を<b>破棄</b>する。
	 * @param [in] UserDict 破棄対象。nullable
	 */
	VOICEVOXUECORE_API void UserDictDelete(VoicevoxUserDict* UserDict);
	
	//--------------------------------
	// VOICEVOX CORE Error関連
	//--------------------------------
	
	/**
	 * @brief エラー結果をメッセージに変換して表示
	 * @param[in] ApiName : エラーを起こしたAPI名
	 * @param [in] ResultCode メッセージに変換するエラーコード
	 */
	VOICEVOXUECORE_API void VoicevoxShowErrorResultMessage(const FString& ApiName, VoicevoxResultCode ResultCode);

	/**
	 * @brief DLL読み込み失敗をメッセージに変換して表示
	 * @param[in] ApiName : エラーを起こしたAPI名
	 */
	VOICEVOXUECORE_API void ShowDllErrorMessage(const FString& ApiName);
	
};

DECLARE_LOG_CATEGORY_EXTERN(LogVoicevoxNativeCore, Log, All);