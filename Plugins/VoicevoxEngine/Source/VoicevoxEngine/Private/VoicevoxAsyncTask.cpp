// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief  VOICEVOX COREのAPIへ接続するBlueprint公開LatentノードをまとめたCPPファイル
 * @author Yuuki Ogino
 */

#include "VoicevoxAsyncTask.h"

#include "VoicevoxBlueprintLibrary.h"
#include "Engine/Engine.h"
#include "Subsystems/VoicevoxCoreSubsystem.h"
#include "Subsystems/VoicevoxEngineSubsystem.h"

//------------------------------------------------------------------------
// UVoicevoxInitializeAsyncTask
//------------------------------------------------------------------------

/**
 * @brief VOICEVOX CORE 初期化(Blueprint公開ノード)
 */
UVoicevoxInitializeAsyncTask* UVoicevoxInitializeAsyncTask::Initialize(UObject* WorldContextObject,const bool bUseGPU, const int CPUNumThreads)
{
	UVoicevoxInitializeAsyncTask* Task = NewObject<UVoicevoxInitializeAsyncTask>();
	Task->bUseGPU = bUseGPU;
	Task->CPUNumThreads = CPUNumThreads;
	Task->RegisterWithGameInstance(WorldContextObject);
	return Task;
}

/**
 * @brief デリゲートがバインドされた後、アクションをトリガーするために呼び出される
 */
void UVoicevoxInitializeAsyncTask::Activate()
{
	Task = UE::Tasks::Launch<>(TEXT("VoicevoxCoreTask"), [&]
	{
		if (GEngine->GetEngineSubsystem<UVoicevoxCoreSubsystem>()->Initialize(bUseGPU, CPUNumThreads, false))
		{
			OnSuccess.Broadcast();
		}
		else
		{
			OnFail.Broadcast();
		}
		SetReadyToDestroy();
	});
}

/**
 * @brief BeginDestroy
 */
void UVoicevoxInitializeAsyncTask::BeginDestroy()
{
	Task.Wait();
	Super::BeginDestroy();
}

//------------------------------------------------------------------------
// UVoicevoxLoadModelAsyncTask
//------------------------------------------------------------------------

/**
 * @brief VOICEVOX COREのモデルをロード実行
 */	
UVoicevoxLoadModelAsyncTask* UVoicevoxLoadModelAsyncTask::LoadModel(UObject* WorldContextObject, const int32 StyleId)
{
	UVoicevoxLoadModelAsyncTask* Task = NewObject<UVoicevoxLoadModelAsyncTask>();
	Task->StyleId = static_cast<int64>(StyleId);
	Task->RegisterWithGameInstance(WorldContextObject);
	return Task;
}

/**
 * @brief デリゲートがバインドされた後、アクションをトリガーするために呼び出される
 */
void UVoicevoxLoadModelAsyncTask::Activate()
{
	if (GEngine->GetEngineSubsystem<UVoicevoxCoreSubsystem>()->LoadModel(StyleId))
	{
		OnSuccess.Broadcast();
	}
	else
	{
		OnFail.Broadcast();
	}
	SetReadyToDestroy();
}

//------------------------------------------------------------------------
// UVoicevoxLoadVoiceModelAsyncTask
//------------------------------------------------------------------------

/**
 * @brief VOICEVOX COREのVVMをロード実行
 */	
UVoicevoxLoadVoiceModelAsyncTask* UVoicevoxLoadVoiceModelAsyncTask::LoadVoiceModel(UObject* WorldContextObject, FString VvmFileName)
{
	UVoicevoxLoadVoiceModelAsyncTask* Task = NewObject<UVoicevoxLoadVoiceModelAsyncTask>();
	Task->VvmFileName = VvmFileName;
	Task->bAllLoad = false;
	Task->RegisterWithGameInstance(WorldContextObject);
	return Task;
}

/**
 * @brief VOICEVOX COREの全てのVVMをロード
 */	
UVoicevoxLoadVoiceModelAsyncTask* UVoicevoxLoadVoiceModelAsyncTask::AllLoadVoiceModel(UObject* WorldContextObject)
{
	UVoicevoxLoadVoiceModelAsyncTask* Task = NewObject<UVoicevoxLoadVoiceModelAsyncTask>();
	Task->bAllLoad = true;
	Task->RegisterWithGameInstance(WorldContextObject);
	return Task;
}

/**
 * @brief デリゲートがバインドされた後、アクションをトリガーするために呼び出される
 */
void UVoicevoxLoadVoiceModelAsyncTask::Activate()
{
	Task = UE::Tasks::Launch<>(TEXT("VoicevoxCoreTask"), [&]
	{
		if (bAllLoad)
		{
			if (GEngine->GetEngineSubsystem<UVoicevoxCoreSubsystem>()->AllLoadVoiceModel())
			{
				OnSuccess.Broadcast();
			}
			else
			{
				OnFail.Broadcast();
			}
		}
		else
		{
			if (GEngine->GetEngineSubsystem<UVoicevoxCoreSubsystem>()->LoadVoiceModel(VvmFileName))
			{
				OnSuccess.Broadcast();
			}
			else
			{
				OnFail.Broadcast();
			}
		}
		SetReadyToDestroy();
	});
}

/**
 * @brief BeginDestroy
 */
void UVoicevoxLoadVoiceModelAsyncTask::BeginDestroy()
{
	Task.Wait();
	Super::BeginDestroy();
}

//------------------------------------------------------------------------
// UVoicevoxTextToSpeechAsyncTask
//------------------------------------------------------------------------

/**
 * @brief 非同期でVOICEVOX COERで変換した音声データを取得(Blueprint公開ノード)
 */
UVoicevoxTextToSpeechAsyncTask* UVoicevoxTextToSpeechAsyncTask::TextToSpeech(UObject* WorldContextObject, const int32 StyleId, FString Message, const bool bRunKana, const bool bEnableInterrogativeUpspeak)
{
	UVoicevoxTextToSpeechAsyncTask* Task = NewObject<UVoicevoxTextToSpeechAsyncTask>();
	Task->StyleId = StyleId;
	Task->Message = Message;
	Task->bRunKana = bRunKana;
	Task->bEnableInterrogativeUpspeak = bEnableInterrogativeUpspeak;
	Task->bIsUseAudioQuery = false;
	Task->RegisterWithGameInstance(WorldContextObject);
	return Task;
}

/**
 * @brief 非同期で入力したテキストをVOICEVOX COREでAudioQueryに変換後、SoundWaveを生成(Blueprint公開ノード)
 */
UVoicevoxTextToSpeechAsyncTask* UVoicevoxTextToSpeechAsyncTask::TextToAudioQuery(UObject* WorldContextObject, const int32 StyleId, FString Message, const bool bRunKana, const bool bEnableInterrogativeUpspeak)
{
	UVoicevoxTextToSpeechAsyncTask* Task = NewObject<UVoicevoxTextToSpeechAsyncTask>();
	Task->StyleId = StyleId;
	Task->Message = Message;
	Task->bRunKana = bRunKana;
	Task->bEnableInterrogativeUpspeak = bEnableInterrogativeUpspeak;
	Task->bIsUseAudioQuery = true;
	Task->RegisterWithGameInstance(WorldContextObject);
	return Task;
}

/**
 * @brief デリゲートがバインドされた後、アクションをトリガーするために呼び出される
 */	
void UVoicevoxTextToSpeechAsyncTask::Activate()
{
	Task = UE::Tasks::Launch<>(TEXT("VoicevoxCoreTextToSpeechTask"), [&]
	{
		if (USoundWave* Sound = bIsUseAudioQuery ?
			UVoicevoxBlueprintLibrary::TextToAudioQueryOutput(StyleId, Message, bRunKana, bEnableInterrogativeUpspeak) :
			UVoicevoxBlueprintLibrary::TextToSpeechOutput(StyleId, Message, bRunKana, bEnableInterrogativeUpspeak);
			Sound != nullptr)
		{
			OnSuccess.Broadcast(Sound);
		}
		else
		{
			OnFail.Broadcast();
		}
		
		SetReadyToDestroy();
	});

}

/**
 * @brief BeginDestroy
 */
void UVoicevoxTextToSpeechAsyncTask::BeginDestroy()
{
	Task.Wait();
	Super::BeginDestroy();
}

//------------------------------------------------------------------------
// UVoicevoxAudioQueryToSpeechAsyncTask
//------------------------------------------------------------------------

/**
 * @brief 非同期でVOICEVOX COREで取得したAudioQueryを元に音声データを取得(Blueprint公開ノード)
 */
UVoicevoxAudioQueryToSpeechAsyncTask* UVoicevoxAudioQueryToSpeechAsyncTask::AudioQueryOutput(UObject* WorldContextObject, const int32 StyleId, const FVoicevoxAudioQuery AudioQuery, const bool bEnableInterrogativeUpspeak)
{
	UVoicevoxAudioQueryToSpeechAsyncTask* Task = NewObject<UVoicevoxAudioQueryToSpeechAsyncTask>();
	Task->StyleId = StyleId;
	Task->AudioQuery = AudioQuery;
	Task->bEnableInterrogativeUpspeak = bEnableInterrogativeUpspeak;
	Task->RegisterWithGameInstance(WorldContextObject);
	return Task;
}

UVoicevoxAudioQueryToSpeechAsyncTask* UVoicevoxAudioQueryToSpeechAsyncTask::VoicevoxQueryOutput(UObject* WorldContextObject, UVoicevoxQuery* VoicevoxQuery, const bool bEnableInterrogativeUpspeak)
{
	UVoicevoxAudioQueryToSpeechAsyncTask* Task = NewObject<UVoicevoxAudioQueryToSpeechAsyncTask>();
	if (VoicevoxQuery == nullptr)
	{
		Task->StyleId = -1;
		return nullptr;
	}
	Task->StyleId = VoicevoxQuery->StyleId;
	Task->AudioQuery = VoicevoxQuery->VoicevoxAudioQuery;
	Task->bEnableInterrogativeUpspeak = bEnableInterrogativeUpspeak;
	Task->RegisterWithGameInstance(WorldContextObject);
	return Task;
}

/**
 * @brief デリゲートがバインドされた後、アクションをトリガーするために呼び出される
 */	
void UVoicevoxAudioQueryToSpeechAsyncTask::Activate()
{
	if (StyleId < 0)
	{
		OnFail.Broadcast();
		SetReadyToDestroy();
		return;
	}
	
	Task = UE::Tasks::Launch<>(TEXT("VoicevoxCoreTextToSpeechTask"), [&]
	{
		if (USoundWave* Sound = UVoicevoxBlueprintLibrary::AudioQueryOutput(AudioQuery, StyleId, bEnableInterrogativeUpspeak);
			Sound != nullptr)
		{
			OnSuccess.Broadcast(Sound);
		}
		else
		{
			OnFail.Broadcast();
		}
		
		SetReadyToDestroy();
	});

}

/**
 * @brief BeginDestroy
 */
void UVoicevoxAudioQueryToSpeechAsyncTask::BeginDestroy()
{
	Task.Wait();
	Super::BeginDestroy();
}

//------------------------------------------------------------------------
// UVoicevoxFrameSynthesisAsyncTask
//------------------------------------------------------------------------

/**
 * @brief 非同期でVOICEVOX COREで取得したFrameAudioQueryを元に音声データを取得(Blueprint公開ノード)
 */
UVoicevoxFrameSynthesisAsyncTask* UVoicevoxFrameSynthesisAsyncTask::FrameSynthesisOutput(UObject* WorldContextObject, const int32 StyleId, const FVoicevoxFrameAudioQuery FrameAudioQuery)
{
	UVoicevoxFrameSynthesisAsyncTask* Task = NewObject<UVoicevoxFrameSynthesisAsyncTask>();
	Task->StyleId = StyleId;
	Task->FrameAudioQuery = FrameAudioQuery;
	Task->RegisterWithGameInstance(WorldContextObject);
	return Task;
}

/**
 * @brief 非同期でフレームごとの音声合成用のクエリアセットを元に音声データを取得(Blueprint公開ノード)
 */
UVoicevoxFrameSynthesisAsyncTask* UVoicevoxFrameSynthesisAsyncTask::VoicevoxSingFrameQueryOutput(UObject* WorldContextObject, UVoicevoxSingFrameQuery* FrameAudioQuery)
{
	UVoicevoxFrameSynthesisAsyncTask* Task = NewObject<UVoicevoxFrameSynthesisAsyncTask>();
	Task->StyleId = FrameAudioQuery->StyleId;
	Task->FrameAudioQuery = FrameAudioQuery->FrameAudioQuery;
	Task->RegisterWithGameInstance(WorldContextObject);
	return Task;
}


/**
 * @brief デリゲートがバインドされた後、アクションをトリガーするために呼び出される
 */	
void UVoicevoxFrameSynthesisAsyncTask::Activate()
{
	if (StyleId < 0)
	{
		OnFail.Broadcast();
		SetReadyToDestroy();
		return;
	}
	
	Task = UE::Tasks::Launch<>(TEXT("VoicevoxCoreFrameSynthesisTask"), [&]
	{
		if (USoundWave* Sound = UVoicevoxBlueprintLibrary::FrameSynthesisOutput(FrameAudioQuery, StyleId);
			Sound != nullptr)
		{
			OnSuccess.Broadcast(Sound);
		}
		else
		{
			OnFail.Broadcast();
		}
		
		SetReadyToDestroy();
	});

}

/**
 * @brief BeginDestroy
 */
void UVoicevoxFrameSynthesisAsyncTask::BeginDestroy()
{
	Task.Wait();
	Super::BeginDestroy();
}

//------------------------------------------------------------------------
// UVoicevoxHttpApiSynthesisTask
//------------------------------------------------------------------------

/**
 * @brief HTTP APIで音声合成を行う(Blueprint公開ノード)
 */
UVoicevoxHttpApiSynthesisTask* UVoicevoxHttpApiSynthesisTask::RequestSynthesis(UObject* WorldContextObject, const int32 StyleId, const FVoicevoxAudioQuery AudioQuery, const bool bEnableInterrogativeUpspeak)
{
	UVoicevoxHttpApiSynthesisTask* Task = NewObject<UVoicevoxHttpApiSynthesisTask>();
	Task->RequestType = 0;
	Task->StyleId = StyleId;
	Task->AudioQuery = AudioQuery;
	Task->bEnableInterrogativeUpspeak = bEnableInterrogativeUpspeak;
	Task->RegisterWithGameInstance(WorldContextObject);
	return Task;
}

/**
 * @brief HTTP APIで歌唱音声合成を行う(Blueprint公開ノード)
 */
UVoicevoxHttpApiSynthesisTask* UVoicevoxHttpApiSynthesisTask::RequestFrameSynthesis(UObject* WorldContextObject, const int32 StyleId, const FVoicevoxFrameAudioQuery FrameAudioQuery)
{
	UVoicevoxHttpApiSynthesisTask* Task = NewObject<UVoicevoxHttpApiSynthesisTask>();
	Task->RequestType = 1;
	Task->StyleId = StyleId;
	Task->FrameAudioQuery = FrameAudioQuery;
	Task->RegisterWithGameInstance(WorldContextObject);
	return Task;
}

/**
 * @brief HTTP APIでAudioQueryを音声データに変換する。(キャンセル可能)(Blueprint公開ノード)
 */
UVoicevoxHttpApiSynthesisTask* UVoicevoxHttpApiSynthesisTask::RequestSynthesisCancellable(UObject* WorldContextObject, int StyleId, const FVoicevoxAudioQuery AudioQuery, bool bEnableInterrogativeUpspeak)
{
	UVoicevoxHttpApiSynthesisTask* Task = NewObject<UVoicevoxHttpApiSynthesisTask>();
	Task->RequestType = 2;
	Task->StyleId = StyleId;
	Task->AudioQuery = AudioQuery;
	Task->bEnableInterrogativeUpspeak = bEnableInterrogativeUpspeak;
	Task->RegisterWithGameInstance(WorldContextObject);
	return Task;
}

/**
 * @brief HTTP APIでストリーミングで音声合成を実行(Blueprint公開ノード)
 */
UVoicevoxHttpApiSynthesisTask* UVoicevoxHttpApiSynthesisTask::RequestStreamingSynthesis(UObject* WorldContextObject, const FVoicevoxAudioQuery& AudioQuery, int StyleId, 
	bool bEnableInterrogativeUpspeak, float StartOffset, float SegmentLength)
{
	UVoicevoxHttpApiSynthesisTask* Task = NewObject<UVoicevoxHttpApiSynthesisTask>();
	Task->RequestType = 4;
	Task->StyleId = StyleId;
	Task->AudioQuery = AudioQuery;
	Task->StartOffset = StartOffset;
	Task->SegmentLength = SegmentLength;
	Task->bEnableInterrogativeUpspeak = bEnableInterrogativeUpspeak;
	Task->RegisterWithGameInstance(WorldContextObject);
	return Task;
}

/**
 * @brief HTTP APIで指定された2種類のスタイルで音声を合成、指定した割合でモーフィングした音声を取得(Blueprint公開ノード)
 */
UVoicevoxHttpApiSynthesisTask* UVoicevoxHttpApiSynthesisTask::RequestSynthesisMorphing(UObject* WorldContextObject, const FVoicevoxAudioQuery& AudioQuery, 
	const int BaseSpeaker, const int TargetSpeaker, const float MorphRate, const bool bEnableInterrogativeUpspeak)
{
	UVoicevoxHttpApiSynthesisTask* Task = NewObject<UVoicevoxHttpApiSynthesisTask>();
	Task->RequestType = 3;
	Task->StyleId = BaseSpeaker;
	Task->TargetSpeaker= TargetSpeaker;
	Task->MorphRate= MorphRate;
	Task->AudioQuery = AudioQuery;
	Task->bEnableInterrogativeUpspeak = bEnableInterrogativeUpspeak;
	Task->RegisterWithGameInstance(WorldContextObject);
	return Task;
}

/**
 * @brief デリゲートがバインドされた後、アクションをトリガーするために呼び出される
 */	
void UVoicevoxHttpApiSynthesisTask::Activate()
{
	if (!GEngine || StyleId < 0)
	{
		OnFail.Broadcast();
		SetReadyToDestroy();
		return;
	}
	
	UVoicevoxEngineSubsystem* Subsystem = GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>();
	OnCompleteHandle = Subsystem->ReceiveWavNative.AddLambda([this](const TArray<uint8>& Binary)
	{
		USoundWave* SoundWave= UVoicevoxBlueprintLibrary::CreateSoundWave(Binary);
		OnSuccess.Broadcast(SoundWave);
		SetReadyToDestroy();
	});
	OnFailureHandle = Subsystem->ReceiveValidationErrorNative.AddLambda([this](FHTTPValidationError Error)
	{
		OnFail.Broadcast();
		SetReadyToDestroy();
	});
	OnHttpErrorHandle = Subsystem->ReceiveHttpStatusErrorNative.AddLambda([this](const int HttpStatusCode)
	{
		OnFail.Broadcast();
		SetReadyToDestroy();
	});
	
	if (RequestType == 0)
	{
		Subsystem->RequestSynthesis(AudioQuery, StyleId, bEnableInterrogativeUpspeak);
	}
	else if (RequestType == 1)
	{
		Subsystem->RequestFrameSynthesis(FrameAudioQuery, StyleId);
	}
	else if (RequestType == 2)
	{
		Subsystem->RequestSynthesisCancellable(AudioQuery, StyleId, bEnableInterrogativeUpspeak);
	}
	else if (RequestType == 3)
	{
		Subsystem->RequestSynthesisMorphing(AudioQuery, StyleId, TargetSpeaker, MorphRate, bEnableInterrogativeUpspeak);
	}
	else if (RequestType == 4)
	{
		Subsystem->RequestStreamingSynthesis(AudioQuery, StyleId, bEnableInterrogativeUpspeak, StartOffset, SegmentLength);
	}
}

/**
 * @brief BeginDestroy
 */
void UVoicevoxHttpApiSynthesisTask::BeginDestroy()
{
	if (!GEngine)
	{
		if (OnCompleteHandle.IsValid())
		{
			GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>()->ReceiveWavNative.Remove(OnCompleteHandle);
		}
		if (OnFailureHandle.IsValid())
		{
			GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>()->ReceiveValidationErrorNative.Remove(OnFailureHandle);
		}
		if (OnHttpErrorHandle.IsValid())
		{
			GEngine->GetEngineSubsystem<UVoicevoxEngineSubsystem>()->ReceiveHttpStatusErrorNative.Remove(OnHttpErrorHandle);
		}
	}
	Super::BeginDestroy();
}