// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief  複数のVOICEVOX COREライブラリへアクセスするSubsystemを管理し、各APIへアクセスするCPPファイル
 * @author Yuuki Ogino
 */

#include "VoicevoxCoreApiObject.h"

#include "Engine/Engine.h"
#include "Subsystems/VoicevoxCoreSubsystem.h"
#include "Subsystems/VoicevoxNativeCoreSubsystem.h"
#include "Runtime/Launch/Resources/Version.h"

/**
 * @brief サブシステム管理オブジェクト初期化
 */
void UVoicevoxCoreApiObject::Init()
{
#if (ENGINE_MAJOR_VERSION == 5 && ENGINE_MINOR_VERSION == 0)
	VoicevoxSubsystemCollection.Initialize(this);
#else
	if (!VoicevoxSubsystemCollection.IsInitialized())
	{
		VoicevoxSubsystemCollection.Initialize(this);
	}
#endif
	const UClass* BaseType = UVoicevoxNativeCoreSubsystem::StaticClass();
	GetDerivedClasses(BaseType, SubsystemClasses, true);
}

/**
 * @brief サブシステム管理オブジェクト破棄
 */
void UVoicevoxCoreApiObject::Shutdown()
{
	VoicevoxSubsystemCollection.Deinitialize();
	SubsystemClasses.Empty();
}

/**
 * @brief リファレンスオブジェクトをガベージコレクション対象外に登録
 */
void UVoicevoxCoreApiObject::AddReferencedObjects(UObject* InThis, FReferenceCollector& Collector)
{
	UVoicevoxCoreApiObject* This = CastChecked<UVoicevoxCoreApiObject>(InThis);
#if (ENGINE_MAJOR_VERSION == 5 && ENGINE_MINOR_VERSION == 0)
	This->VoicevoxSubsystemCollection.AddReferencedObjects(Collector);
#else
	This->VoicevoxSubsystemCollection.AddReferencedObjects(This, Collector);
#endif
	UObject::AddReferencedObjects(This, Collector);
}

//--------------------------------
// VOICEVOX CORE APIアクセス関数
//--------------------------------

//--------------------------------
// VOICEVOX CORE Initialize関連
//--------------------------------
	
/**
 * @brief 音声合成するための初期化を行う。VOICEVOXのAPIを正しく実行するには先に初期化が必要
 */
bool UVoicevoxCoreApiObject::CoreInitialize(const bool bUseGPU, const int CPUNumThreads, const bool bLoadAllModels)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (const auto bIsSuccess = Subsystem->ApiInitialize(bUseGPU, CPUNumThreads, bLoadAllModels); !bIsSuccess)
		{
			return false;
		}

		GEngine->GetEngineSubsystem<UVoicevoxCoreSubsystem>()->AddVoicevoxConfigData(
				Subsystem->GetVoicevoxCoreName(),
				Subsystem->GetSupportedDevices(),
				Subsystem->GetVoicevoxVersion(),
				Subsystem->IsGpuMode());
	}

	return true;
}

/**
 * @brief デフォルトの初期化オプションを生成する
 * @return デフォルト値が設定された初期化オプション
 */
VoicevoxInitializeOptions UVoicevoxCoreApiObject::MakeDefaultInitializeOptions()
{
	// デフォルト値は最初に処理したSubsystemの値を返す
	const auto Element = *SubsystemClasses.begin();
	const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
	return Subsystem->MakeDefaultInitializeOptions();
}

//--------------------------------
// VOICEVOX CORE Finalize関連
//--------------------------------
	
/**
 * @brief 終了処理を行う。以降VOICEVOXのAPIを利用するためには再度Initializeメソッドを行う必要がある。
 */
void UVoicevoxCoreApiObject::Finalize()
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = VoicevoxSubsystemCollection.GetSubsystem(Element);
		static_cast<UVoicevoxNativeCoreSubsystem*>(Subsystem)->Finalize();
	}
}

//--------------------------------
// VOICEVOX CORE OpenJtake関連
//--------------------------------
	
/**
 * @brief 日本語のテキストを解析する。
 */
TArray<FVoicevoxAccentPhrase> UVoicevoxCoreApiObject::OpenJTalkRcAnalyze(const FString& Text)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (TArray<FVoicevoxAccentPhrase> Analyze = Subsystem->OpenJTalkRcAnalyze(Text); !Analyze.IsEmpty())
		{
			return Analyze;
		}
	}

	return TArray<FVoicevoxAccentPhrase>();
}

//--------------------------------
// VOICEVOX CORE Model関連(旧API)
//--------------------------------

/**
 * @brief モデルをロードする。
 */
bool UVoicevoxCoreApiObject::LoadModel(const VoicevoxStyleId StyleId)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (const auto bIsSuccess = Subsystem->LoadModel(StyleId); bIsSuccess)
		{
			return true;
		}
	}

	return false;
}

//--------------------------------
// VOICEVOX CORE VMM関連
//--------------------------------

/**
 * @brief　VVMファイルのロード実行
 */
bool UVoicevoxCoreApiObject::LoadVoiceModel(const FString& VvmFileName)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (const auto bIsSuccess = Subsystem->LoadVoiceModel(VvmFileName); bIsSuccess)
		{
			return true;
		}
	}

	return false;
}

/**
 * @brief　全てのVVMファイルを開く。
 * @returns 読み込み結果
 */
bool UVoicevoxCoreApiObject::AllLoadVoiceModel()
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (const auto bIsSuccess = Subsystem->AllLoadVoiceModel(); bIsSuccess)
		{
			return true;
		}
	}

	return false;
}

/**
 * @breaf 音声モデルの読み込みを解除する。
 */
bool UVoicevoxCoreApiObject::UnloadVoiceModel(const FString& VvmFileName)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (const auto bIsSuccess = Subsystem->UnloadVoiceModel(VvmFileName); bIsSuccess)
		{
			return true;
		}
	}

	return false;
}

/**
 * @breaf 指定したIDの音声モデルが読み込まれているか判定する。
 */
bool UVoicevoxCoreApiObject::IsLoadedVoiceModel(const FString& VvmFileName)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (const auto bIsSuccess = Subsystem->IsLoadedVoiceModel(VvmFileName); bIsSuccess)
		{
			return true;
		}
	}

	return false;
}

//--------------------------------
// VOICEVOX CORE AudioQuery関連
//--------------------------------

/**
 * @brief AudioQuery を取得する。
 */
FVoicevoxAudioQuery UVoicevoxCoreApiObject::GetAudioQuery(const VoicevoxStyleId StyleId, const FString& Message, const bool bKana)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (FVoicevoxAudioQuery AudioQuery = Subsystem->GetAudioQuery(StyleId, Message, bKana); !AudioQuery.Kana.IsEmpty()) return AudioQuery;
	}

	return FVoicevoxAudioQuery();
}

/**
 * @brief  AccentPhraseの配列からAudioQueryを作る。
 */
FVoicevoxAudioQuery UVoicevoxCoreApiObject::GetAudioQueryFromAccentPhrases(const TArray<FVoicevoxAccentPhrase>& AccentPhrases)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (FVoicevoxAudioQuery AudioQuery = Subsystem->GetAudioQueryFromAccentPhrases(AccentPhrases); !AudioQuery.Accent_Phrases.IsEmpty()) return AudioQuery;
	}

	return FVoicevoxAudioQuery();
}

//--------------------------------
// VOICEVOX CORE TextToSpeech関連
//--------------------------------

/**
 * @brief Textデータを音声データに変換する。
 */
TArray<uint8> UVoicevoxCoreApiObject::RunTextToSpeech(const VoicevoxStyleId StyleId, const FString& Message, bool bKana, bool bEnableInterrogativeUpspeak)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (TArray<uint8> Wav = Subsystem->RunTextToSpeech(StyleId, Message, bKana, bEnableInterrogativeUpspeak); !Wav.IsEmpty()) return Wav;
	}

	return TArray<uint8>();
}

/**
 * @brief デフォルトのテキスト音声合成オプションを生成する
 * @return テキスト音声合成オプション
 */
VoicevoxTtsOptions UVoicevoxCoreApiObject::MakeDefaultTtsOptions()
{
	// デフォルト値は最初に処理したSubsystemの値を返す
	const auto Element = *SubsystemClasses.begin();
	const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
	return Subsystem->MakeDefaultTtsOptions();
}

//--------------------------------
// VOICEVOX CORE Synthesis関連
//--------------------------------

/**
 * @brief AudioQueryを音声データに変換する。
 */
TArray<uint8> UVoicevoxCoreApiObject::RunSynthesis(const char* AudioQueryJson, const VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (TArray<uint8> Wav = Subsystem->RunSynthesis(AudioQueryJson, StyleId, bEnableInterrogativeUpspeak); !Wav.IsEmpty()) return Wav;
	}

	return TArray<uint8>();
}

/**
 * @brief AudioQueryを音声データに変換する。
 */
TArray<uint8> UVoicevoxCoreApiObject::RunSynthesis(const FVoicevoxAudioQuery& AudioQueryJson, const VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (TArray<uint8> Wav = Subsystem->RunSynthesis(AudioQueryJson, StyleId, bEnableInterrogativeUpspeak); !Wav.IsEmpty()) return Wav;
	}

	return TArray<uint8>();
}

/**
 * @brief デフォルトの `voicevox_synthesis` のオプションを生成する
 */
VoicevoxSynthesisOptions UVoicevoxCoreApiObject::MakeDefaultSynthesisOptions()
{
	// デフォルト値は最初に処理したSubsystemの値を返す
	const auto Element = *SubsystemClasses.begin();
	const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
	return Subsystem->MakeDefaultSynthesisOptions();
}

/**
 * @brief 日本語テキストから、AccentPhrase (アクセント句)の配列を生成する。
 */
TArray<FVoicevoxAccentPhrase> UVoicevoxCoreApiObject::SynthesizerCreateAccentPhrases(const VoicevoxStyleId StyleId, const FString& Text, const bool bKana)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (TArray<FVoicevoxAccentPhrase> Analyze = Subsystem->SynthesizerCreateAccentPhrases(StyleId, Text, bKana); !Analyze.IsEmpty())
		{
			return Analyze;
		}
	}

	return TArray<FVoicevoxAccentPhrase>();
}

/**
 * @brief AccentPhraseの配列の指定パラメータを、特定の声で生成しなおす。
 */
TArray<FVoicevoxAccentPhrase> UVoicevoxCoreApiObject::SynthesizerReplace(const EReplaceType ReplaceType, const TArray<FVoicevoxAccentPhrase>& AccentPhrases, const VoicevoxStyleId StyleId)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (TArray<FVoicevoxAccentPhrase> Analyze = Subsystem->SynthesizerReplace(ReplaceType, AccentPhrases, StyleId); !Analyze.IsEmpty())
		{
			return Analyze;
		}
	}

	return TArray<FVoicevoxAccentPhrase>();
}

//--------------------------------
// VOICEVOX CORE Sing関連
//--------------------------------

/**
 * @brief 楽譜から歌唱音声合成用のクエリを作成する。
 */
FVoicevoxFrameAudioQuery UVoicevoxCoreApiObject::SynthesizerCreateSingFrameAudioQuery(const FVoicevoxScore& Score, const VoicevoxStyleId StyleId)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (FVoicevoxFrameAudioQuery FrameAudioQuery = Subsystem->SynthesizerCreateSingFrameAudioQuery(Score, StyleId); FrameAudioQuery.OutputSamplingRate != 0)
		{
			return FrameAudioQuery;
		}
	}

	return FVoicevoxFrameAudioQuery{};
}

/**
 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとの基本周波数を生成する。
 */
TArray<float> UVoicevoxCoreApiObject::SynthesizerCreateSingFrameF0(const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, const VoicevoxStyleId StyleId)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (TArray<float> F0 = Subsystem->SynthesizerCreateSingFrameF0(Score, FrameAudioQuery, StyleId); !F0.IsEmpty())
		{
			return F0;
		}
	}

	return  TArray<float>();
}

/**
 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとの音量を生成する。
 */
TArray<float> UVoicevoxCoreApiObject::SynthesizerCreateSingFrameVolume(const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, const VoicevoxStyleId StyleId)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (TArray<float> Volumes = Subsystem->SynthesizerCreateSingFrameVolume(Score, FrameAudioQuery, StyleId); !Volumes.IsEmpty())
		{
			return Volumes;
		}
	}

	return  TArray<float>();
}

/**
 * @brief 歌唱音声合成を行う。
 */
TArray<uint8> UVoicevoxCoreApiObject::SynthesizerFrameSynthesis(const FVoicevoxFrameAudioQuery& FrameAudioQuery, const VoicevoxStyleId StyleId)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (TArray<uint8> Wav = Subsystem->SynthesizerFrameSynthesis(FrameAudioQuery, StyleId); !Wav.IsEmpty()) return Wav;
	}

	return TArray<uint8>();
}
	
//--------------------------------
// VOICEVOX CORE validate関連
//--------------------------------

/**
 * @brief 与えられたJSONが指定した型として不正であるときエラーを返す。
 */
VoicevoxResultCode UVoicevoxCoreApiObject::VoicevoxValidate(const EVoicevoxCoreValidateType Type, const FString& Json)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (const VoicevoxResultCode Code = Subsystem->VoicevoxValidate(Type, Json); Code != VoicevoxResultCode::VOICEVOX_RESULT_ANALYZE_TEXT_ERROR) return Code;
	}

	return VoicevoxResultCode::VOICEVOX_RESULT_ANALYZE_TEXT_ERROR;
}

/**
 * @brief 与えられた2つのJSONの組み合わせが不正であるときエラーを返す。
 */
VoicevoxResultCode UVoicevoxCoreApiObject::VoicevoxValidate(const EVoicevoxCoreMultiValidateType Type, const FString& Json, const FString& Json2)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (const VoicevoxResultCode Code = Subsystem->VoicevoxValidate(Type, Json, Json2); Code != VoicevoxResultCode::VOICEVOX_RESULT_ANALYZE_TEXT_ERROR) return Code;
	}

	return VoicevoxResultCode::VOICEVOX_RESULT_ANALYZE_TEXT_ERROR;
}

//--------------------------------
// VOICEVOX CORE Property関連
//--------------------------------

/**
 * @brief 話者名や話者IDのリストを取得する
 */
TArray<FVoicevoxMeta> UVoicevoxCoreApiObject::GetMetaList()
{
	TArray<FVoicevoxMeta> MetaList;
	for (const auto Element : SubsystemClasses)
	{
		for (const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
			auto Meta : Subsystem->GetMetaList())
		{
			MetaList.Emplace(Meta);
		}
	}

	return MetaList;
}

/**
 * @brief 指定のVoicevoxVoiceModelFileからメタ情報を取得する
 */
TArray<FVoicevoxMeta> UVoicevoxCoreApiObject::GetVoiceModelFileMetaList(const FString& VvmFileName)
{
	TArray<FVoicevoxMeta> MetaList;
	for (const auto Element : SubsystemClasses)
	{
		for (const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
			auto Meta : Subsystem->GetVoiceModelFileMetaList(VvmFileName))
		{
			MetaList.Emplace(Meta);
		}
	}

	return MetaList;
}

/**
 * @brief 全てのVoicevoxVoiceModelFileからメタ情報を取得する
 */
TArray<FVoicevoxMeta> UVoicevoxCoreApiObject::GetAllVoiceModelFileMetaList(const EGetMetaType Type)
{
	TArray<FVoicevoxMeta> MetaList;
	for (const auto Element : SubsystemClasses)
	{
		for (const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
			auto Meta : Subsystem->GetAllVoiceModelFileMetaList(Type))
		{
			MetaList.Emplace(Meta);
		}
	}

	return MetaList;
}

/**
 * @brief StyleIdをキーとした全てのVoicevoxVoiceModelFile名を格納したTMapを取得
 */
TMap<int, FString> UVoicevoxCoreApiObject::GetVvmFileNameMapToStyleId()
{
	TMap<int, FString> Map;
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		Map.Append(Subsystem->GetVvmFileNameMapToStyleId());
	}

	return Map;
}

//--------------------------------
// VOICEVOX CORE Dict関連
//--------------------------------

/**
 * @brief VoicevoxUserDictWordを最低限のパラメータで作成する。
 */
VoicevoxUserDictWord UVoicevoxCoreApiObject::UserDictWordMake(const FString& Surface, const FString& Pronunciation, uintptr_t AccentType)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		return Subsystem->UserDictWordMake(Surface, Pronunciation, AccentType);
	}

	return VoicevoxUserDictWord{};
}
	
/**
 * @brief ユーザー辞書を構築する。
 */
bool UVoicevoxCoreApiObject::UserDictInitialize(const FString& DictPath)
{
	const VoicevoxUserDict* ParentUserDict = nullptr;
	for (const auto Element : SubsystemClasses)
	{
		if (const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element)); 
			Subsystem->UserDictInitialize(DictPath, ParentUserDict))
		{
			if (!ParentUserDict)
			{
				ParentUserDict = Subsystem->GetNativeUserDict();
			}
		}
		else
		{
			return false;
		}
	}
	return true;
}

/**
 * @brief ユーザー辞書に単語を追加する。
 */
TArray<uint8_t> UVoicevoxCoreApiObject::UserDictAddWord(const VoicevoxUserDictWord* Word)
{
	TArray<uint8_t> UUID;
	const VoicevoxUserDict* ParentUserDict = nullptr;
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		if (ParentUserDict != nullptr)
		{
			//　他のネイティブプラグインはユーザー辞書をインポートする
			Subsystem->AddUserDictWord(Word, ParentUserDict);
		}
		else
		{
			UUID = Subsystem->AddUserDictWord(Word);
			// 登録失敗した場合は即時に空の配列を返す
			if (UUID.IsEmpty()) return TArray<uint8_t>();
			ParentUserDict = Subsystem->GetNativeUserDict();
		}
	}
	return UUID;
}

/**
 * @brief ユーザー辞書の単語を更新する。
 *
 * @param [in] WordUuid 更新する単語のUUID
 * @param [in] Word 新しい単語のデータ
 * @returns 結果
 */
 bool UVoicevoxCoreApiObject::RewriteUserDictWord(const TArray<uint8_t>& WordUuid, const VoicevoxUserDictWord *Word)
{
	for (const auto Element : SubsystemClasses)
	{
		if (const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element)); 
			!Subsystem->UserDictUpdateWord(WordUuid, Word))
		{
			return false;
		}
	}
	
	return true;
}

/**
 * @brief ユーザー辞書から単語を削除する。
 */
bool UVoicevoxCoreApiObject::DeleteUserDictWord(const TArray<uint8_t>& WordUuid)
{
	for (const auto Element : SubsystemClasses)
	{
		if (const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element)); 
			!Subsystem->UserDictRemoveWord(WordUuid))
		{
			return false;
		}
	}
	
	return true;
}

/**
 * @brief ユーザー辞書の単語を取得する。
 */
TMap<FGuid, FVoicevoxRegisteredUserDictWord> UVoicevoxCoreApiObject::GetUserDictWord()
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		return Subsystem->GetUserDictWord();
	}
	
	return TMap<FGuid, FVoicevoxRegisteredUserDictWord>();
}

/**
 * @brief ユーザー辞書をファイルに保存する。
 */
bool UVoicevoxCoreApiObject::UserDictSave(const FString& Path)
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		return Subsystem->UserDictSave(Path);
	}
	
	return false;
}
	
/**
 * @brief ユーザー辞書を破棄する。
 */
void UVoicevoxCoreApiObject::UserDictDelete()
{
	for (const auto Element : SubsystemClasses)
	{
		const auto Subsystem = static_cast<UVoicevoxNativeCoreSubsystem*>(VoicevoxSubsystemCollection.GetSubsystem(Element));
		return Subsystem->NativeUserDictDelete();
	}
}