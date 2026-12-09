// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxApiDefined.h
 * @brief  VOICEVOX COREで使用している構造体、列挙体の定義をまとめたヘッダーファイル
 * @author Yuuki Ogino
 */

#pragma once

//------------------------------------------------------------------------
// enum
//------------------------------------------------------------------------

/**
 * @enum VoicevoxAccelerationMode
 * @brief ハードウェアアクセラレーションモードを設定する設定値
 */
enum class VoicevoxAccelerationMode : int32_t
{
    /**
     * 実行環境に合った適切なハードウェアアクセラレーションモードを選択する
     */
    VOICEVOX_ACCELERATION_MODE_AUTO = 0,
    /**
     * ハードウェアアクセラレーションモードを"CPU"に設定する
     */
    VOICEVOX_ACCELERATION_MODE_CPU = 1,
    /**
     * ハードウェアアクセラレーションモードを"GPU"に設定する
     */
    VOICEVOX_ACCELERATION_MODE_GPU = 2,
};

/**
 * @enum VoicevoxResultCode
 * @brief 処理結果を示す結果コード
 */
enum class VoicevoxResultCode : int32_t
{
    /**
    * 成功
    */
    VOICEVOX_RESULT_OK = 0,
    /**
    * open_jtalk辞書ファイルが読み込まれていない
    */
    VOICEVOX_RESULT_NOT_LOADED_OPENJTALK_DICT_ERROR = 1,
    /**
    * サポートされているデバイス情報取得に失敗した
    */
    VOICEVOX_RESULT_GET_SUPPORTED_DEVICES_ERROR = 3,
    /**
    * GPUモードがサポートされていない
    */
    VOICEVOX_RESULT_GPU_SUPPORT_ERROR = 4,
    /**
    * 推論ライブラリのロードまたは初期化ができなかった
    */
    VOICEVOX_RESULT_INIT_INFERENCE_RUNTIME_ERROR = 29,
    /**
    * スタイルIDに対するスタイルが見つからなかった
    */
    VOICEVOX_RESULT_STYLE_NOT_FOUND_ERROR = 6,
    /**
    * 音声モデルIDに対する音声モデルが見つからなかった
    */
    VOICEVOX_RESULT_MODEL_NOT_FOUND_ERROR = 7,
    /**
    * 推論に失敗した、もしくは推論結果が異常
    */
    VOICEVOX_RESULT_RUN_MODEL_ERROR = 8,
    /**
    * 入力テキストの解析に失敗した
    */
    VOICEVOX_RESULT_ANALYZE_TEXT_ERROR = 11,
    /**
    * 無効なutf8文字列が入力された
    */
    VOICEVOX_RESULT_INVALID_UTF8_INPUT_ERROR = 12,
    /**
    * AquesTalk風記法のテキストの解析に失敗した
    */
    VOICEVOX_RESULT_PARSE_KANA_ERROR = 13,
    /**
    * 無効なAudioQuery
    */
    VOICEVOX_RESULT_INVALID_AUDIO_QUERY_ERROR = 14,
    /**
    * 無効なAccentPhrase
    */
    VOICEVOX_RESULT_INVALID_ACCENT_PHRASE_ERROR = 15,
    /**
    * ZIPファイルを開くことに失敗した
    */
    VOICEVOX_RESULT_OPEN_ZIP_FILE_ERROR = 16,
    /**
    * ZIP内のファイルが読めなかった
    */
    VOICEVOX_RESULT_READ_ZIP_ENTRY_ERROR = 17,
    /**
    * モデルの形式が不正
    */
    VOICEVOX_RESULT_INVALID_MODEL_HEADER_ERROR = 28,
    /**
    * すでに読み込まれている音声モデルを読み込もうとした
    */
    VOICEVOX_RESULT_MODEL_ALREADY_LOADED_ERROR = 18,
    /**
    * すでに読み込まれているスタイルを読み込もうとした
    */
    VOICEVOX_RESULT_STYLE_ALREADY_LOADED_ERROR = 26,
    /**
    * 無効なモデルデータ
    */
    VOICEVOX_RESULT_INVALID_MODEL_DATA_ERROR = 27,
    /**
    * ユーザー辞書を読み込めなかった
    */
    VOICEVOX_RESULT_LOAD_USER_DICT_ERROR = 20,
    /**
    * ユーザー辞書を書き込めなかった
    */
    VOICEVOX_RESULT_SAVE_USER_DICT_ERROR = 21,
    /**
    * ユーザー辞書に単語が見つからなかった
    */
    VOICEVOX_RESULT_USER_DICT_WORD_NOT_FOUND_ERROR = 22,
    /**
    * OpenJTalkのユーザー辞書の設定に失敗した
    */
    VOICEVOX_RESULT_USE_USER_DICT_ERROR = 23,
    /**
    * ユーザー辞書の単語のバリデーションに失敗した
    */
    VOICEVOX_RESULT_INVALID_USER_DICT_WORD_ERROR = 24,
    /**
     * UUIDの変換に失敗した
     */
    VOICEVOX_RESULT_INVALID_UUID_ERROR = 25,
    /**
     * 無効なMora
     */
    VOICEVOX_RESULT_INVALID_MORA_ERROR = 30,
    /**
     * 無効な楽譜
     */
    VOICEVOX_RESULT_INVALID_SCORE_ERROR = 31,
    /**
     * 無効なノート
     */
    VOICEVOX_RESULT_INVALID_NOTE_ERROR = 32,
    /**
     * 無効なFrameAudioQuery
     */
    VOICEVOX_RESULT_INVALID_FRAME_AUDIO_QUERY_ERROR = 33,
    /**
     * 無効なFramePhoneme
     */
    VOICEVOX_RESULT_INVALID_FRAME_PHONEME_ERROR = 34,
    /**
     * 楽譜とFrameAudioQueryの組み合わせが不正
     */
    VOICEVOX_RESULT_INCOMPATIBLE_QUERIES_ERROR = 35,
};

/**
 * @enum VoicevoxUserDictWordType
 * @brief ユーザー辞書の単語の種類。
 */
enum VoicevoxUserDictWordType : int32_t
{
    /**
     * 固有名詞。
     */
    VOICEVOX_USER_DICT_WORD_TYPE_PROPER_NOUN = 0,
    /**
     * 一般名詞。
     */
    VOICEVOX_USER_DICT_WORD_TYPE_COMMON_NOUN = 1,
    /**
     * 動詞。
     */
    VOICEVOX_USER_DICT_WORD_TYPE_VERB = 2,
    /**
     * 形容詞。
     */
    VOICEVOX_USER_DICT_WORD_TYPE_ADJECTIVE = 3,
    /**
     * 接尾辞。
     */
    VOICEVOX_USER_DICT_WORD_TYPE_SUFFIX = 4,
};

/**
 * @enum VoicevoxWebApi
 * @brief WebAPIのEnum
 */
enum class VoicevoxWebApi : int32_t
{
    /**
     * 音声合成用のクエリを作成する
     */
    Audio_Query,
    /**
     * 音声合成用のクエリの初期値を取得
     */
    Audio_Query_From_Preset,
    /**
     * 歌唱音声合成用のクエリを作成する
     */
    Sing_Frame_Audio_Query,
    /**
     * テキストからアクセント句を取得
     */
    Accent_Phrases,
    /**
     * アクセント句から音素の長さと音高を取得
     */
    Mora_Data,
    /**
	 * アクセント句から音素の長さを取得
	 */
    Mora_Length,
    /**
	 * アクセント句から音高を取得
	 */
    Mora_Pitch,
    /**
	 * 楽譜・歌唱音声合成用のクエリからフレームごとの基本周波数を取得
	 */
    Sing_Frame_F0,
    /**
	 * 楽譜・歌唱音声合成用のクエリからフレームごとの音量を取得
	 */
    Sing_Frame_Volume,
    /**
	 * 音声合成する
	 */
    Synthesis,
    /**
	 * 音声合成する（キャンセル可能）
	 */
    Cancellable_Synthesis,
    /**
	 * 複数まとめて音声合成する
	 */
    Multi_Synthesis,
	/**
	 * ストリーミングで音声合成する
	 */
    Streaming_Synthesis,
	/**
	 * 歌唱音声合成
	 */
    Frame_Synthesis,
	/**
	 * 指定したスタイルに対してエンジン内のキャラクターがモーフィングが可能か判定する
	 */
    Morphable_Targets,
	/**
	 * 2種類のスタイルでモーフィングした音声を合成する
	 */
    Synthesis_Morphing,
    /**
     * base64エンコードされた複数のwavデータを一つに結合する
     */
    Connect_Waves,
	/**
	 * テキストがAquesTalk 風記法に従っているか判定する
	 */
	Validate_Kana,
	/**
	 * 指定されたスタイルを初期化
	 */
	Initialize_Speaker,
	/**
	 * 指定されたスタイルが初期化されているか
	 */
	Is_Initialized_Speaker,
	/**
	 * 対応デバイスの一覧を取得
	 */
	Supported_Devices,
	/**
	 * エンジンが保持しているプリセットの設定を取得
	 */
	Presets,
	/**
	 * 新しいプリセットを追加
	 */
	Add_Preset,
	/**
	 * 既存のプリセットを更新
	 */
	Update_Preset,
	/**
	 * 既存のプリセットを削除
	 */
	Delete_Preset,
	/**
	 * 喋れるキャラクターの情報の一覧を取得
	 */
	Speakers,
	/**
	 * UUID で指定された喋れるキャラクターの情報を取得
	 */
	Speaker_Info,
	/**
	 * 歌えるキャラクターの情報の一覧を取得
	 */
	Singers,
	/**
	 * UUID で指定された歌えるキャラクターの情報を取得
	 */
	Singer_Info,
	/**
	 * エンジンのバージョンを取得
	 */
	Version,
	/**
	 * 利用可能なコアのバージョン一覧を取得
	 */
	Core_Versions,
	/**
	 * エンジンマニフェストを取得
	 */
	Engine_Manifest,
	/**
	 * ポータルページを取得
	 */
	Get_Portal_Page,
	/**
	 * ユーザー辞書に登録されている単語の一覧を取得
	 */
	User_Dict,
	/**
	 * ユーザー辞書に言葉を追加
	 */
	User_Dict_Word,
	/**
	 * ユーザー辞書に登録されている言葉を更新
	 */
	User_Dict_Word_Put,
	/**
	 * ユーザー辞書に登録されている言葉を削除
	 */
	User_Dict_Word_Delete,
	/**
	 * 他のユーザー辞書をインポート
	 */
	Import_User_Dict,
	/**
	 * 設定ページを取得
	 */
	Setting_Get,
	/**
	 * 設定を更新
	 */
	Setting_Post,
};

//------------------------------------------------------------------------
// typedef
//------------------------------------------------------------------------

/**
 * @typedef VoicevoxVoiceModelId
 * @brief 音声モデルID。VoicevoxSynthesizer はこのIDをキーとして、音声モデルのロード・アンロードを行う。
 */
using VoicevoxVoiceModelId = const uint8_t (*)[16];

/**
 * @typedef VoicevoxStyleId
 * @brief スタイルID。VOICEVOXにおける、ある<i>キャラクター</i>のある<i>スタイル</i>を指す。
 */
using VoicevoxStyleId = uint32_t;

/**
 * @typedef OpenJtalkRc
 * @struct OpenJtalkRc
 * @brief テキスト解析器としてのOpen JTalk。
 * <b>構築</b>(_construction_)は ::voicevox_open_jtalk_rc_new で行い、<b>破棄</b>(_destruction_)は ::voicevox_open_jtalk_rc_delete で行う。
 * 参照カウント方式のスマートポインタ(reference-counted smart pointer)であり、
 * ::voicevox_synthesizer_new に渡されるときには参照カウンタがインクリメントされる形でオブジェクトの共有が行われる。
 */
using OpenJtalkRc = struct OpenJtalkRc;

/**
 * @typedef VoicevoxOnnxruntime
 * @struct VoicevoxOnnxruntime
 * @brief  ONNX Runtime。シングルトンであり、インスタンスは高々一つ。
 */
using VoicevoxOnnxruntime = struct VoicevoxOnnxruntime ;

/**
 * @typedef VoicevoxSynthesizer
 * @struct VoicevoxSynthesizer
 * @brief 音声シンセサイザ。
 * <b>構築</b>(_construction_)は ::voicevox_synthesizer_new で行い、<b>破棄</b>(_destruction_)は ::voicevox_synthesizer_delete で行う。
 */
using VoicevoxSynthesizer = struct VoicevoxSynthesizer ;

/**
 * @typedef VoicevoxUserDict
 * @struct VoicevoxUserDict
 * @brief ユーザー辞書。
 */
using VoicevoxUserDict = struct VoicevoxUserDict ;

/**
 * @typedef VoicevoxVoiceModelFile
 * @struct VoicevoxVoiceModelFile
 * @brief 音声モデルファイル。VVMファイルと対応する。
 * <b>構築</b>(_construction_)は ::voicevox_voice_model_file_open で行い、<b>破棄</b>(_destruction_)は ::voicevox_voice_model_file_delete で行う。
 */
using VoicevoxVoiceModelFile = struct VoicevoxVoiceModelFile ;

//------------------------------------------------------------------------
// struct
//------------------------------------------------------------------------

/**
 * @struct VoicevoxLoadOnnxruntimeOptions
 * @brief voicevox_onnxruntime_load_once のオプション。
 */
struct VoicevoxLoadOnnxruntimeOptions
{
    /**
     * ONNX Runtimeのファイル名（モジュール名）もしくはファイルパスを指定する。
     *
     * `dlopen`/[`LoadLibraryExW`](https://learn.microsoft.com/en-us/windows/win32/api/libloaderapi/nf-libloaderapi-loadlibraryexw)の引数に使われる。デフォルトは ::voicevox_get_onnxruntime_lib_versioned_filename と同じ。
     */
    const char *filename;
};

/**
 * @struct VoicevoxInitializeOptions
 * @brief 初期化オプション
 */
struct VoicevoxInitializeOptions
{
    /**
     * ハードウェアアクセラレーションモード
     */
    VoicevoxAccelerationMode acceleration_mode;
    /**
     * CPU利用数を指定
     * 0を指定すると環境に合わせたCPUが利用される
     */
    uint16_t cpu_num_threads;
};

/**
 * @struct VoicevoxSynthesisOptions
 * @brief `voicevox_synthesis` のオプション
 */
struct VoicevoxSynthesisOptions
{
    /**
     * 疑問文の調整を有効にする
     */
    bool enable_interrogative_upspeak;
};

/**
 * @struct VoicevoxTtsOptions
 * @brief テキスト音声合成オプション
 */
struct VoicevoxTtsOptions
{
    /**
     * 疑問文の調整を有効にする
     */
    bool enable_interrogative_upspeak;
};

/**
 * @struct VoicevoxUserDictWord
 * @brief ユーザー辞書の単語。
 */
struct VoicevoxUserDictWord
{
    /**
     * 表記
     */
    const char *surface;
    /**
     * 読み
     */
    const char *pronunciation;
    /**
     * アクセント型
     */
    uintptr_t accent_type;
    /**
     * 単語の種類
     */
    VoicevoxUserDictWordType word_type;
    /**
     * 優先度
     */
    uint32_t priority;
};

