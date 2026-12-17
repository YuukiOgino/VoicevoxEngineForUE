// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxUEDefined.h
 * @brief  VOICEVOXをUE5内で共通に使用する構造体、列挙体の定義をまとめたヘッダーファイル
 * @author Yuuki Ogino
 */

#pragma once

#include "VoicevoxUEDefined.generated.h"

//------------------------------------------------------------------------
// enum
//------------------------------------------------------------------------

/**
 * @enum ELipSyncVowelType
 * @brief リップシンク用の母音を示す列挙体
 */
UENUM(BlueprintType)
enum class ELipSyncVowelType : uint8
{
	A		UMETA(DisplayName = "母音:あ",	ToolTip = "母音:あ（a）"),
	I		UMETA(DisplayName = "母音:い",	ToolTip = "母音:い（i）"),
	U		UMETA(DisplayName = "母音:う",	ToolTip = "母音:う（u）"),
	E		UMETA(DisplayName = "母音:え",	ToolTip = "母音:え（e）"),
	O		UMETA(DisplayName = "母音:お",	ToolTip = "母音:お（o）"),
	CL		UMETA(DisplayName = "子音:っ",	ToolTip = "子音:っ（cl）"),
	Simple  UMETA(DisplayName = "簡易",		ToolTip = "簡易の口パク"),
	Non		UMETA(DisplayName = "無音",		ToolTip = "無音（句読点の待機時間）"),
};

/**
 * @enum EReplaceType
 * @brief 再変換の実行APIを示す列挙体
 */
UENUM(BlueprintType)
enum class EReplaceType : uint8
{
	MoraData		UMETA(DisplayName = "音高・音素長",	ToolTip = "音高・音素長を、特定の声で生成しなおす"),
	PhonemeLength	UMETA(DisplayName = "音素長",		ToolTip = "音素長を、特定の声で生成しなおす"),
	MoraPitch		UMETA(DisplayName = "音高",			ToolTip = "音高を、特定の声で生成しなおす。"),
};

/**
 * @enum ESingFrameType
 * @brief フレーム毎のパラメーター取得APIを示す列挙体
 */
UENUM(BlueprintType)
enum class ESingFrameType : uint8
{
	F0		UMETA(DisplayName = "基本周波数",		ToolTip = "フレーム毎の基本周波数"),
	Volume	UMETA(DisplayName = "音量",			ToolTip = "フレーム毎の音量")
};

/**
 * @enum EVoicevoxCoreUserDictWordType
 * @brief ユーザー辞書の単語の種類。
 */
UENUM(BlueprintType)
enum class EVoicevoxCoreUserDictWordType : uint8
{
	ProperNoun		UMETA(DisplayName = "固有名詞",	ToolTip = "固有名詞"),
	CommonNoun 		UMETA(DisplayName = "一般名詞",	ToolTip = "一般名詞"),
	Verb 			UMETA(DisplayName = "動詞",		ToolTip = "動詞"),
	Adjective 		UMETA(DisplayName = "形容詞",	ToolTip = "形容詞"),
	Suffix 			UMETA(DisplayName = "接尾辞",	ToolTip = "接尾辞"),
};

/**
 * @enum EVoicevoxCoreValidateType
 * @brief 型チェックの種類
 */
UENUM(BlueprintType)
enum class EVoicevoxCoreValidateType : uint8
{
	AudioQuery			UMETA(DisplayName = "AudioQuery型",			ToolTip = "AudioQuery型"),
	AccentPhrase 		UMETA(DisplayName = "AccentPhrase型",		ToolTip = "AccentPhrase型"),
	Mora 				UMETA(DisplayName = "Mora型",				ToolTip = "Mora型"),
	Score 				UMETA(DisplayName = "Score型",				ToolTip = "Score型"),
	Note 				UMETA(DisplayName = "Note型",				ToolTip = "Note型"),
	FrameAudioQuery 	UMETA(DisplayName = "FrameAudioQuery型",	ToolTip = "FrameAudioQuery型"),
	FramePhoneme		UMETA(DisplayName = "FramePhoneme型",		ToolTip = "FramePhoneme型"),
};

/**
 * @enum EVoicevoxCoreMultiValidateType
 * @brief 組み合わせチェックの種類
 */
UENUM(BlueprintType)
enum class EVoicevoxCoreMultiValidateType : uint8
{
	EnsureCompatible		UMETA(DisplayName = "楽譜と歌唱合成",		ToolTip = "楽譜と歌唱合成用クエリの組み合わせ"),
};

/**
 * @enum EGetMetaType
 * @brief 取得するMeta情報を示す列挙体
 */
UENUM(BlueprintType)
enum class EGetMetaType : uint8
{
	All		UMETA(DisplayName = "全て",		ToolTip = "全てのMetaを取得する"),
	Talk	UMETA(DisplayName = "トーク",	ToolTip = "トークに対応したMetaを取得"),
	Song	UMETA(DisplayName = "ソング",	ToolTip = "ソングに対応したMetaを取得"),
};

/**
 * @enum EVoicevoxHttpApi
 * @brief VOICEVOX ENGINE HTTP APIのEnum
 */
UENUM()
enum class EVoicevoxHttpApi : uint8
{
	//! 音声合成用のクエリを作成する
    Audio_Query,
	//! 音声合成用のクエリの初期値を取得
    Audio_Query_From_Preset,
	//! 歌唱音声合成用のクエリを作成する
    Sing_Frame_Audio_Query,
	//! テキストからアクセント句を取得
    Accent_Phrases,
	//! アクセント句から音素の長さと音高を取得
    Mora_Data,
	//! アクセント句から音素の長さを取得
    Mora_Length,
	//! アクセント句から音高を取得
    Mora_Pitch,
	//! 楽譜・歌唱音声合成用のクエリからフレームごとの基本周波数を取得
    Sing_Frame_F0,
	//! 楽譜・歌唱音声合成用のクエリからフレームごとの音量を取得
    Sing_Frame_Volume,
	//! 音声合成する
    Synthesis,
	//! 音声合成する（キャンセル可能）
    Cancellable_Synthesis,
	//! 複数まとめて音声合成する
    Multi_Synthesis,
	//! ストリーミングで音声合成する
    Streaming_Synthesis,
	//! 歌唱音声合成
    Frame_Synthesis,
	//! 指定したスタイルに対してエンジン内のキャラクターがモーフィングが可能か判定する
    Morphable_Targets,
	//! 2種類のスタイルでモーフィングした音声を合成する
    Synthesis_Morphing,
	//! base64エンコードされた複数のwavデータを一つに結合する
    Connect_Waves,
	//! テキストがAquesTalk 風記法に従っているか判定する
	Validate_Kana,
	//! 指定されたスタイルを初期化
	Initialize_Speaker,
	//! 指定されたスタイルが初期化されているか
	Is_Initialized_Speaker,
	//! 対応デバイスの一覧を取得
	Supported_Devices,
	//! エンジンが保持しているプリセットの設定を取得
	Presets,
	//! 新しいプリセットを追加
	Add_Preset,
	//! 既存のプリセットを更新
	Update_Preset,
	//! 既存のプリセットを削除
	Delete_Preset,
	//! 喋れるキャラクターの情報の一覧を取得
	Speakers,
	//! UUID で指定された喋れるキャラクターの情報を取得
	Speaker_Info,
	//! 歌えるキャラクターの情報の一覧を取得
	Singers,
	//! UUID で指定された歌えるキャラクターの情報を取得
	Singer_Info,
	//! エンジンのバージョンを取得
	Version,
	//! 利用可能なコアのバージョン一覧を取得
	Core_Versions,
	//! エンジンマニフェストを取得
	Engine_Manifest,
	//! ポータルページを取得
	Get_Portal_Page,
	//! ユーザー辞書に登録されている単語の一覧を取得
	User_Dict,
	//! ユーザー辞書に言葉を追加
	User_Dict_Word,
	//! ユーザー辞書に登録されている言葉を更新
	User_Dict_Word_Put,
	//! ユーザー辞書に登録されている言葉を削除
	User_Dict_Word_Delete,
	//! 他のユーザー辞書をインポート
	Import_User_Dict,
	//! 設定ページを取得
	Setting_Get,
	//! 設定を更新
	Setting_Post,
};

/**
 * @enum EVoicevoxRequestVerb
 * @brief VOICEVOX WEB APIで使用すｒHTTPリクエストメソッドを示す列挙体
 */
UENUM()
enum class EVoicevoxRequestVerb : uint8
{
	GET,
	PUT,
	POST,
	DELETE,
};

/**
 * @enum EVoicevoxCorsPolicyMode
 * @brief CORSの許可モード設定Enum
 */
UENUM(BlueprintType)
enum class EVoicevoxCorsPolicyMode : uint8
{
	All,
	Localapps
};

/**
 * @enum EVoicevoxResourceFormat
 * @brief リソースフォーマットEnum
 */
UENUM(BlueprintType)
enum class EVoicevoxResourceFormat : uint8
{
	base64, 
	url
};

//------------------------------------------------------------------------
// struct
//------------------------------------------------------------------------

/**
 * @struct FVoicevoxStyle
 * @brief VOICEVOXのモデルスタイル情報構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxStyle
{
	GENERATED_USTRUCT_BODY()

	//! スタイル名
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString Name;

	//! スタイルID
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	int32 Id = 0;
	
	//! スタイルの種類
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString Type;
	
	//! 並び順
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX CORE")
	int32 Order = 0;
};

/**
 * @brief キャラクターの対応機能構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxSupportedFeatures
{
	GENERATED_USTRUCT_BODY()
	
	//! モーフィング機能への対応。'ALL' は「全て許可」、'SELF_ONLY' は「同じキャラクター内でのみ許可」、'NOTHING' は「全て禁止」
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString Permitted_Synthesis_Morphing;
};

/**
 * @struct FVoicevoxMeta
 * @brief VOICEVOXのメタ情報構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxMeta
{
	GENERATED_USTRUCT_BODY()

	//! モデル名
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString Name;

	//! スタイル情報リスト
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	TArray<FVoicevoxStyle> Styles;

	//! スピーカーユニークID
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString Speaker_uuid;

	//! バージョン情報
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString Version;
	
	//! キャラクターの対応機能
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FVoicevoxSupportedFeatures Supported_Features;
};

/**
 * @struct FVoicevoxStyleInfo
 * @brief スタイルの追加情報構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxStyleInfo
{
	GENERATED_USTRUCT_BODY()
	
	//! スタイルID
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX ENGINE")
	int ID;
	
	//! このスタイルのアイコンをbase64エンコードしたもの、あるいはURL
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX ENGINE")
	FString Icon;
	
	//! このスタイルの立ち絵画像をbase64エンコードしたもの、あるいはURL
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX ENGINE")
	FString Portrait;
	
	//! サンプル音声をbase64エンコードしたもの、あるいはURL
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX ENGINE")
	TArray<FString> Voice_Samples;
};

/**
 * @struct FVoicevoxSpeakerInfo
 * @brief キャラクターの追加情報構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxSpeakerInfo
{
	GENERATED_USTRUCT_BODY()
	
	//! policy.md
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX ENGINE")
	FString Policy;
	
	//! 立ち絵画像をbase64エンコードしたもの、あるいはURL
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX ENGINE")
	FString Portrait;
	
	//! スタイルの追加情報
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX ENGINE")
	TArray<FVoicevoxStyleInfo> Style_Infos;
};

/**
 * @struct FVoicevoxSupportedDevices
 * @brief VOICEVOXの対応デバイス情報構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxSupportedDevices
{
	GENERATED_USTRUCT_BODY()

	//! CPU使用可フラグ
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	bool Cpu = false;

	//! GPU(cuda)使用可フラグ
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	bool Cuda = false;

	//! GPU(dml)使用可フラグ
	UPROPERTY(BlueprintReadOnly, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	bool Dml = false;
};

/**
 * @struct FVoicevoxMora
 * @brief VOICEVOXのモーラ情報構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxMora
{
	GENERATED_USTRUCT_BODY()

	//! カナ文字（１～２文字）
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString Text;

	//! 子音
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString Consonant;

	//! 子音長さ
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	float Consonant_Length = 0;

	//! 母音
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString Vowel;

	//! 母音長さ
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	float Vowel_Length = 0;

	//! イントネーション
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	float Pitch = 0;
};

/**
 * @struct FVoicevoxAccentPhrase
 * @brief VOICEVOXのアクセント情報構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxAccentPhrase
{
	GENERATED_USTRUCT_BODY()

	//! モーラ情報リスト
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	TArray<FVoicevoxMora> Moras;

	//! アクセント場所
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	int Accent = 0;

	//! 句読点モーラ情報（カナで句読点が存在する場合、無音時間が格納）
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FVoicevoxMora Pause_Mora;

	//! 疑問文か
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	bool bIs_Interrogative = false;
};

/**
 * @struct FVoicevoxAudioQuery
 * @brief VOICEVOXのAudioQuery情報構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxAudioQuery
{
	GENERATED_USTRUCT_BODY()
	
	//! アクセントリスト
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	TArray<FVoicevoxAccentPhrase> Accent_Phrases;

	//! 話速
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE", meta = (ClampMin = "0.5", ClampMax = "2.0", UIMin = "0.5", UIMax = "2.0"))
	float SpeedScale = 0;
	
	//! 音高
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE", meta = (ClampMin = "-0.15", ClampMax = "0.15", UIMin = "-0.15", UIMax = "0.15"))
	float PitchScale = 0;

	//! 抑揚
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE", meta = (ClampMin = "0", ClampMax = "2.0", UIMin = "0", UIMax = "2.0"))
	float IntonationScale = 0;

	//! 音量
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE", meta = (ClampMin = "0", ClampMax = "2.0", UIMin = "0", UIMax = "2.0"))
	float VolumeScale = 0;

	//! 開始無音
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE",  meta = (ClampMin = "0", ClampMax = "1.5", UIMin = "0", UIMax = "1.5"))
	float PrePhonemeLength = 0;

	//! 終了無音
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE", meta = (ClampMin = "0", ClampMax = "1.5", UIMin = "0", UIMax = "1.5"))
	float PostPhonemeLength = 0;

	//! 句読点などの無音時間
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE", meta = (ClampMin = "0", ClampMax = "2.0", UIMin = "0", UIMax = "2.0"))
	float PauseLength = 1.0f;
	
	//! 句読点などの無音時間（倍率）
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE", meta = (ClampMin = "0", ClampMax = "2.0", UIMin = "0", UIMax = "2.0"))
	float PauseLengthScale = 1.0f;
	
	//! 出力サンプリングレート
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	int OutputSamplingRate = 0;

	//! 出力時にステレオにするか
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	bool bOutputStereo = false;

	//! カナ（AquesTalkライクな記法）
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString Kana;
};

/**
 * @struct FVoicevoxNote
 * @brief VOICEVOXのNote構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxNote
{
	GENERATED_USTRUCT_BODY()
	
	//! ID
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString ID;
	
	//! 音階
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	int Key = 0;
	
	//! 音符のフレーム長
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	int Frame_Length = 0;
	
	//! 音符の歌詞
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString Lyric;
};

/**
 * @struct FVoicevoxScore
 * @brief VOICEVOXのScore構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxScore
{
	GENERATED_USTRUCT_BODY()
	
	//! 音符のリスト
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	TArray<FVoicevoxNote> Notes;
};

/**
 * @struct FVoicevoxFramePhoneme
 * @brief VOICEVOXのFramePhoneme構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxFramePhoneme 
{
	GENERATED_USTRUCT_BODY()
	
	//! 音素
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString Phoneme;
	
	//! 音素のフレーム長
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	int Frame_Length = 0;
	
	//! 音符のID
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString Note_ID;
};

/**
 * @struct FVoicevoxFrameAudioQuery
 * @brief VOICEVOXのFrameAudioQuery構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxFrameAudioQuery 
{
	GENERATED_USTRUCT_BODY()
	
	//! フレームごとの基本周波数
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	TArray<float> F0;

	//! フレームごとの音量
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	TArray<float> Volume;
	
	//! 音素のリスト
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	TArray<FVoicevoxFramePhoneme> Phoneme;

	//! 全体の音量
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	float VolumeScale = 0;
	
	//! 音声データの出力サンプリングレート
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	int OutputSamplingRate = 0;
	
	//! 音声データをステレオ出力するか否か
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")		
	bool bOutputStereo = true;
};

/**
 * @struct FVoicevoxAudioQuery
 * @brief VOICEVOXのAudioQueryからリップシンクに必要な情報をまとめた構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxLipSync
{
	GENERATED_USTRUCT_BODY()

	//! 母音
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	ELipSyncVowelType VowelType = ELipSyncVowelType::Non;
	
	//! 長さ
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	float Length = 0;

	//! 子音の発音であるか
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	bool IsConsonant = false;

	//! 口唇音、もしくは破裂音か（口を閉じて発音するか）
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	bool IsLabialOrPlosive = false;
};

/**
 * @struct FVoicevoxPreset
 * @brief プリセット情報構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxPreset
{
	GENERATED_USTRUCT_BODY()
	
	//! プリセットID
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	int ID;
	
	//!　プリセット名
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString Name;
	
	//! キャラクターのUUID
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString Speaker_UUID;
	
	//! スタイルID
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	int Style_ID;
	
	//! 全体の話速
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	float SpeedScale;
	
	//! 全体の音高
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	float PitchScale;
	
	//! 全体の抑揚
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	float IntonationScale;
	
	//! 全体の音量
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	float VolumeScale;
	
	//! 音声の前の無音時間
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	float PrePhonemeLength;
	
	//! 音声の後の無音時間
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	float PostPhonemeLength;
	
	//! 句読点などの無音時間
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	float PauseLength;
	
	//! 句読点などの無音時間（倍率）
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	float PauseLengthScale;
};

/**
 * @struct FVoicevoxCoreProperty
 * @brief VOICEVOXのプロパティ情報をまとめた構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxCoreProperty
{
	GENERATED_USTRUCT_BODY()

	//! VOICEVOX CORE バージョン
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString Version;

	//! サポートデバイス情報
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FVoicevoxSupportedDevices SupportedDevices;

	//! GPUモードフラグ
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	bool IsGpuMode = false;
};

/**
 * @struct FVoicevoxCoreUserDictWord
 * @brief ユーザー辞書の単語。(blueprint用)
 */
USTRUCT(BlueprintType)
struct FVoicevoxCoreUserDictWord
{
	GENERATED_USTRUCT_BODY()
	
	//! 表記
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE", meta = (DisplayName = "単語",  ToolTip = "単語は全角と半角の区別はしません"))
	FString Surface;
	
	//! 読み
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE", meta = (DisplayName = "単語の読み", ToolTip = "読みに使える文字はひらがなとカタカナのみ"))
	FString Pronunciation;
	
	//! アクセント型
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE", meta = (DisplayName = "アクセント", ToolTip = "アクセント調整。音が下がる場所を指定"))
	int64 AccentType = 0;
	
	//! 単語の種類
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE", meta = (DisplayName = "単語の種類", ToolTip = "単語の種類"))
	EVoicevoxCoreUserDictWordType WordType = EVoicevoxCoreUserDictWordType::ProperNoun;
	
	//! 優先度
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE", meta = (DisplayName = "単語の優先度", ToolTip = "単語の優先度（0から10までの整数）。数字が大きいほど優先度が高くなる。1から9までの値を指定することを推奨"))
	int Priority = 5;
};

/**
 * @struct FVoicevoxRegisteredUserDictWord
 * @brief ユーザー辞書に登録済み単語。
 */
USTRUCT(BlueprintType)
struct FVoicevoxRegisteredUserDictWord
{
	GENERATED_USTRUCT_BODY()
	
	//! 表層形
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString surface;
	
	//! 優先度
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	int priority = 0;
	
	//! 文脈ID
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	int context_ID = 0;
	
	//! 品詞
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString part_of_speech;
	
	//! 品詞細分類1
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString part_of_speech_detail_1;
	
	//! 品詞細分類2
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString part_of_speech_detail_2;

	//! 品詞細分類3
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString part_of_speech_detail_3;
	
	//! 活用型
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString inflectional_type;
	
	//! 活用形
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString inflectional_form;
	
	//! 原形
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString stem;
	
	//! 読み
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString yomi;
	
	//! 発音
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString pronunciation;
	
	//! アクセント型
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	int accent_type = 0;
	
	//! モーラ数
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	int mora_count = 0;
	
	//! アクセント結合規則
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX CORE|VOICEVOX ENGINE")
	FString accent_associative_rule;
};

/**
 * @struct FVoicevoxReceiveUserDict
 * @brief ユーザー辞書に登録済み単語一覧。
 */
USTRUCT(BlueprintType)
struct FVoicevoxReceiveUserDict
{
	GENERATED_USTRUCT_BODY()
	
	//! ユーザー辞書に登録されている単語の一覧
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="VOICEVOX ENGINE")
	TMap<FGuid, FVoicevoxRegisteredUserDictWord> UserDict;
};

/**
 * @struct FValidationError
 * @brief バリデーションエラーの構造体
 */
USTRUCT(BlueprintType)
struct FValidationError
{
	GENERATED_USTRUCT_BODY()
	
	//! バリデーションエラーパラメーター
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	TArray<FString> Loc;
	
	//! エラーメッセージ
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString Msg;
	
	//! エラー種類
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString Type;
	
	//! 入力値エラー
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString Input;
	
	// 内容不明のため、JsonObjectのまま格納
	TSharedPtr<FJsonObject> Ctx;
};

/**
 * @struct FMorphableTarget
 * @brief モーフィング可能情報の構造体
 */
USTRUCT(BlueprintType)
struct FAdditionalProperties
{
	GENERATED_USTRUCT_BODY()
	
	//! 指定したキャラクターに対してモーフィングの可否
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	TMap<int, bool> Is_MorphableCollapse;
};

/**
 * @struct FMorphableTarget
 * @brief モーフィング可能情報の構造体
 */
USTRUCT(BlueprintType)
struct FMorphableTarget
{
	GENERATED_USTRUCT_BODY()
	
	//! モーフィング相手としての情報。
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	TArray<FAdditionalProperties> AdditionalProperties;
};

/**
 * @struct FHTTPValidationError
 * @brief バリデーションエラー一覧の構造体
 */
USTRUCT(BlueprintType)
struct FHTTPValidationError
{
	GENERATED_USTRUCT_BODY()
	
	//! バリデーションエラー詳細リスト
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	TArray<FValidationError> Detail;
	
	//! エラー詳細メッセージ
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString DetailMessage;
};

/**
 * @struct FParseKanaBadRequestCollapse
 * @brief 読み仮名のパース失敗エラーの構造体
 */
USTRUCT(BlueprintType)
struct FParseKanaBadRequestCollapse
{
	GENERATED_USTRUCT_BODY()
	
	//! エラー文言
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString Text;
	
	//! エラー名
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString ErrorName;
	
	//! 引数エラー詳細
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	TMap<FString, FString> ErrorArgs;
};

/**
 * @struct FVoicevoxSupportedFeature
 * @brief エンジンが持つ機能の情報をまとめた構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxSupportedFeature
{
	GENERATED_USTRUCT_BODY()
	
	//! モーラごとの音高の調整
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	bool Adjust_Mora_Pitch;
	
	//! 音素ごとの長さの調整
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	bool Adjust_Phoneme_Length;
	
	//! 全体の話速の調整
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	bool Adjust_Speed_Scale;
	
	//! 全体の音高の調整
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	bool Adjust_Pitch_Scale;
	
	//! 全体の抑揚の調整
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	bool Adjust_Intonation_Scale;
	
	//! 全体の音量の調整
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	bool Adjust_Volume_Scale;
	
	//! 句読点などの無音時間の調整
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	bool Adjust_Pause_Length;
	
	//! 疑問文の自動調整
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	bool Interrogative_Upspeak;
	
	//! 2種類のスタイルでモーフィングした音声を合成
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	bool Synthesis_Morphing;
	
	//! 歌唱音声合成
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	bool Sing;
	
	//! 音声ライブラリのインストール・アンインストール
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	bool Manage_Library;
	
	//! キャラクター情報のリソースをURLで返送
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	bool Return_Resource_URL;
	
	//! 未知の英単語をカタカナ読みに変換
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	bool Apply_Katakana_English;
	
	//! ストリーミング音声合成
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	bool Streaming_Synthesis;
};

/**
 * @struct FVoicevoxDependencyLicenses
 * @brief 依存関係のライセンス情報をまとめた構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxDependencyLicenses
{
	GENERATED_USTRUCT_BODY()
	
	//! 依存ライブラリ名
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString Name;
	
	//! 依存ライブラリのバージョン
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString Version;
	
	//! 依存ライブラリのライセンス名
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString License;
	
	//! 依存ライブラリのライセンス本文
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString Text;
};

/**
 * @struct FVoicevoxUpdateInfo
 * @brief VOICEVOX ENGINEのアップデート情報をまとめた構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxUpdateInfo
{
	GENERATED_USTRUCT_BODY()
	
	//! エンジンのバージョン名
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString Version;
	
	//! アップデートの詳細についての説明
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	TArray<FString> Descriptions;
	
	//! 貢献者名
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	TArray<FString> Contributors;
};

/**
 * @struct FVoicevoxEngineManifest
 * @brief VOICEVOX ENGINE自体に関する情報をまとめた構造体
 */
USTRUCT(BlueprintType)
struct FVoicevoxEngineManifest
{
	GENERATED_USTRUCT_BODY()
	
	//! マニフェストのバージョン
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString Manifest_Version;
	
	//! エンジン名
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString Name;
	
	//! ブランド名
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString Brand_Name;
	
	//! エンジンのUUID
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString UUID;
	
	//! エンジンのURL
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString URL;
	
	//! エンジンのアイコンをBASE64エンコードしたもの
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString Icon;
	
	//! デフォルトのサンプリング周波数
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	int Default_Sampling_Rate;
	
	//! エンジンのフレームレート
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	float Frame_Rate;
	
	//! エンジンの利用規約
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString Terms_Of_Service;
	
	//! エンジンのアップデート情報
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	TArray<FVoicevoxUpdateInfo> Update_Infos;
	
	//! 依存関係のライセンス情報
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	TArray<FVoicevoxDependencyLicenses> Dependency_Licenses;
	
	//! エンジンが対応するvvlibのバージョン
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FString Supported_Vvlib_Manifest_Version;
	
	//! エンジンが持つ機能
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="VOICEVOX ENGINE")
	FVoicevoxSupportedFeature Supported_Features;
};