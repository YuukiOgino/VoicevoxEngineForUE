// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief VOICEVOX Engine OSSのAPIを実行する基礎Subsystem CPPファイル
 * @author Yuuki Ogino
 */
#include "Subsystems/VoicevoxEngineOssSubsystem.h"
#include "JsonObjectConverter.h"
#include "PlatformHttp.h"
#include "Utilities/VoicevoxJsonObjectConverter.h"

//--------------------------------
// クエリ作成
//--------------------------------
	
/**
 * @brief 音声合成用のクエリを作成する
 */
void UVoicevoxEngineOssSubsystem::RequestAudioQuery(const VoicevoxStyleId StyleId, const FString& Message, const bool bEnableKatakanaEnglish)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("text=%s&"), *FPlatformHttp::UrlEncode(Message));
	QueryString.Appendf(TEXT("speaker=%d&"), StyleId);
	QueryString.Appendf(TEXT("enable_katakana_english=%s"), bEnableKatakanaEnglish ? TEXT("true") : TEXT("false"));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	Send(EVoicevoxHttpApi::Audio_Query, EVoicevoxRequestVerb::POST, QueryString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				FVoicevoxAudioQuery Query;
				FJsonObjectConverter::JsonObjectStringToUStruct(JsonString, &Query);
				ReceiveAudioQueryDelegate.ExecuteIfBound(Query);
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}

/**
 * @brief 音声合成用のクエリをプリセットを用いて作成する
 */
void UVoicevoxEngineOssSubsystem::RequestAudioQueryFromPreset(const int PresetId, const FString& Message, const bool bEnableKatakanaEnglish)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("text=%s&"), *FPlatformHttp::UrlEncode(Message));
	QueryString.Appendf(TEXT("preset_id=%d&"), PresetId);
	QueryString.Appendf(TEXT("enable_katakana_english=%s"), bEnableKatakanaEnglish ? TEXT("true") : TEXT("false"));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	Send(EVoicevoxHttpApi::Audio_Query_From_Preset, EVoicevoxRequestVerb::POST, QueryString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				FVoicevoxAudioQuery Query;
				FJsonObjectConverter::JsonObjectStringToUStruct(JsonString, &Query);
				ReceiveAudioQueryDelegate.ExecuteIfBound(Query);
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}

/**
 * @brief 楽譜から歌唱音声合成用のクエリを作成する。
 */
void UVoicevoxEngineOssSubsystem::RequestSingFrameAudioQuery(const FVoicevoxScore Score, const VoicevoxStyleId StyleId)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("speaker=%d"), StyleId);
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	const FString OutputJson = FVoicevoxJsonObjectConverter::ScoreConverterToJsonString(Score);
	
	Send(EVoicevoxHttpApi::Sing_Frame_Audio_Query, EVoicevoxRequestVerb::POST, QueryString.ToString(), OutputJson, [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				// FJsonObjectConverter::JsonObjectStringToUStructだとphonemesの変換に失敗してしまうため、手動で変換をかける
				const FVoicevoxFrameAudioQuery FrameAudioQuery = FVoicevoxJsonObjectConverter::JsonObjectStringToxFrameAudioQuery(JsonString);
				ReceiveFrameAudioQueryDelegate.ExecuteIfBound(FrameAudioQuery);
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}

//--------------------------------
// クエリ編集
//--------------------------------
	
/**
 * @brief 日本語テキストから、AccentPhrase (アクセント句)の配列を生成する。
 */
void UVoicevoxEngineOssSubsystem::RequestAccentPhrases(const VoicevoxStyleId StyleId, const FString& Text, const bool bKana, const bool bEnableKatakanaEnglish)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("text=%s&"), *FPlatformHttp::UrlEncode(Text));
	QueryString.Appendf(TEXT("speaker=%d&"), StyleId);
	QueryString.Appendf(TEXT("is_kana=%s&"), bKana ? TEXT("true") : TEXT("false"));
	QueryString.Appendf(TEXT("enable_katakana_english=%s"), bEnableKatakanaEnglish ? TEXT("true") : TEXT("false"));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	Send(EVoicevoxHttpApi::Accent_Phrases, EVoicevoxRequestVerb::POST, QueryString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				const TArray<FVoicevoxAccentPhrase> AccentPhrasesLis = FVoicevoxJsonObjectConverter::JsonObjectConverterToAccentPhrase(JsonString);
				ReceiveAccentPhraseDelegate.ExecuteIfBound(AccentPhrasesLis);
				break;
			}
			case 400:
			{
				VoicevoxErrorParseKanaResultNotification(JsonString);
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}

/**
 * @brief AccentPhraseの配列の指定パラメータを、特定の声で生成しなおす。
 */
void UVoicevoxEngineOssSubsystem::RequestReplaceMora(const EReplaceType ReplaceType, const TArray<FVoicevoxAccentPhrase> AccentPhrases, const VoicevoxStyleId StyleId)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("speaker=%d"), StyleId);
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	const FString OutputString = FVoicevoxJsonObjectConverter::AccentPhraseConverterToJsonString(AccentPhrases);
	
	EVoicevoxHttpApi Api = EVoicevoxHttpApi::Mora_Data; 
	switch (ReplaceType)
	{
	case EReplaceType::MoraData:
		Api = EVoicevoxHttpApi::Mora_Data; 
		break;
	case EReplaceType::PhonemeLength:
		Api = EVoicevoxHttpApi::Mora_Length; 
		break;
	case EReplaceType::MoraPitch:
		Api = EVoicevoxHttpApi::Mora_Pitch; 
		break;
	}
	
	Send(Api, EVoicevoxRequestVerb::POST, QueryString.ToString(), OutputString, [this, ReplaceType](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				const TArray<FVoicevoxAccentPhrase> AccentPhrasesLis = FVoicevoxJsonObjectConverter::JsonObjectConverterToAccentPhrase(JsonString);
				ReceiveAccentPhraseReplaceDelegate.ExecuteIfBound(ReplaceType, AccentPhrasesLis);
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
	
}

/**
 * @brief 楽譜と歌唱音声合成用のクエリから、フレームごとのパラメーターを生成する。
 */
void UVoicevoxEngineOssSubsystem::RequestSingFrame(const ESingFrameType Type, const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, const VoicevoxStyleId StyleId)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("speaker=%d"), StyleId);
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	FString OutputString;
	FVoicevoxJsonObjectConverter::SingFrameToJsonObject(Score, FrameAudioQuery, OutputString);
	
	EVoicevoxHttpApi Api = EVoicevoxHttpApi::Sing_Frame_F0; 
	switch (Type)
	{
	case ESingFrameType::F0:
		Api = EVoicevoxHttpApi::Sing_Frame_F0; 
		break;
	case ESingFrameType::Volume:
		Api = EVoicevoxHttpApi::Sing_Frame_Volume; 
		break;
	}
	
	Send(Api, EVoicevoxRequestVerb::POST, QueryString.ToString(), OutputString, [this, Type](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				TArray<float> FrameNumList{};
				const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
				if (TSharedPtr<FJsonValue> JsonValue; FJsonSerializer::Deserialize(Reader, JsonValue) && JsonValue.IsValid())
				{
					if (const TArray<TSharedPtr<FJsonValue>>* JsonArray = nullptr; JsonValue->TryGetArray(JsonArray))
					{
						for (const TSharedPtr<FJsonValue>& Element : *JsonArray)
						{
							FrameNumList.Add(Element->AsNumber());
						}
					}
				}
				ReceiveSingFrameDelegate.ExecuteIfBound(Type, FrameNumList);
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
	
}

/**
 * @brief AudioQueryを音声データに変換する。
 */
void UVoicevoxEngineOssSubsystem::RequestSynthesis(const FVoicevoxAudioQuery& AudioQuery, const VoicevoxStyleId StyleId, const bool bEnableInterrogativeUpspeak) 
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("speaker=%d&"), StyleId);
	QueryString.Appendf(TEXT("enable_interrogative_upspeak=%s"), bEnableInterrogativeUpspeak ? TEXT("true") : TEXT("false"));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	FString OutputString;
	FVoicevoxJsonObjectConverter::AudioQueryToJsonString(AudioQuery, OutputString);
	
	Send(EVoicevoxHttpApi::Synthesis, EVoicevoxRequestVerb::POST, QueryString.ToString(), OutputString, [this](const int Code, const TArray<uint8>& OutBytes, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				ReceiveWavDelegate.ExecuteIfBound(OutBytes);
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}

/**
 * @brief AudioQueryを音声データに変換する。(キャンセル可能)
 */
void UVoicevoxEngineOssSubsystem::RequestSynthesisCancellable(const FVoicevoxAudioQuery& AudioQuery, const VoicevoxStyleId StyleId, const bool bEnableInterrogativeUpspeak)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("speaker=%d&"), StyleId);
	QueryString.Appendf(TEXT("enable_interrogative_upspeak=%s"), bEnableInterrogativeUpspeak ? TEXT("true") : TEXT("false"));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	FString OutputString;
	FVoicevoxJsonObjectConverter::AudioQueryToJsonString(AudioQuery, OutputString);
	
	Send(EVoicevoxHttpApi::Cancellable_Synthesis, EVoicevoxRequestVerb::POST, QueryString.ToString(), OutputString, [this](const int Code, const TArray<uint8>& OutBytes, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				ReceiveWavDelegate.ExecuteIfBound(OutBytes);
				break;
			}
			case 422:
			case 404: // CORE17.1段階では実験機能らしいので404エラーで返ってくる
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}

/**
 * @brief 複数まとめて音声合成する
 */
void UVoicevoxEngineOssSubsystem::RequestMultiSynthesis(const TArray<FVoicevoxAudioQuery>& AudioQueryList, VoicevoxStyleId StyleId, bool bEnableInterrogativeUpspeak) 
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("speaker=%d&"), StyleId);
	QueryString.Appendf(TEXT("enable_interrogative_upspeak=%s"), bEnableInterrogativeUpspeak ? TEXT("true") : TEXT("false"));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	FString OutputString;
	FVoicevoxJsonObjectConverter::AudioQueryToJsonString(AudioQueryList, OutputString);
	
	Send(EVoicevoxHttpApi::Multi_Synthesis, EVoicevoxRequestVerb::POST, QueryString.ToString(), OutputString, [this](const int Code, const TArray<uint8>& OutBytes, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				ReceiveZipDelegate.ExecuteIfBound(OutBytes);
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}

/**
 * @brief ストリーミングで音声合成を実行
 */
void UVoicevoxEngineOssSubsystem::RequestStreamingSynthesis(const FVoicevoxAudioQuery& AudioQuery, const VoicevoxStyleId StyleId, 
	const bool bEnableInterrogativeUpspeak, const float StartOffset, const float SegmentLength)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("speaker=%d&"), StyleId);
	QueryString.Appendf(TEXT("start_offset=%f&"), StartOffset);
	QueryString.Appendf(TEXT("segment_length=%f&"), SegmentLength);
	QueryString.Appendf(TEXT("enable_interrogative_upspeak=%s"), bEnableInterrogativeUpspeak ? TEXT("true") : TEXT("false"));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	FString OutputString;
	FVoicevoxJsonObjectConverter::AudioQueryToJsonString(AudioQuery, OutputString);
	
	Send(EVoicevoxHttpApi::Streaming_Synthesis, EVoicevoxRequestVerb::POST, QueryString.ToString(), OutputString, [this](const int Code, const TArray<uint8>& OutBytes, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				ReceiveWavDelegate.ExecuteIfBound(OutBytes);
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}

/**
 * @brief 歌唱音声合成を行う。
 */
void UVoicevoxEngineOssSubsystem::RequestFrameSynthesis(const FVoicevoxFrameAudioQuery& FrameAudioQuery, const VoicevoxStyleId StyleId)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("speaker=%d"), StyleId);
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}

	const FString OutputString = FVoicevoxJsonObjectConverter::FrameAudioQueryConverterToJsonString(FrameAudioQuery);
	
	Send(EVoicevoxHttpApi::Frame_Synthesis, EVoicevoxRequestVerb::POST, QueryString.ToString(), OutputString, [this](const int Code, const TArray<uint8>& OutBytes, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				ReceiveWavDelegate.ExecuteIfBound(OutBytes);
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}

/**
 * @brief 指定されたベーススタイルに対してエンジン内の各キャラクターがモーフィング機能を利用可能か取得
 */
void UVoicevoxEngineOssSubsystem::RequestMorphableTargets(TArray<int> StyleIds)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT(""));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("core_version=%s"), *CoreVersion);
	}
	
	// JSON値配列を作成
	TArray<TSharedPtr<FJsonValue>> JsonArray;

	for (const auto& StyleId: StyleIds)
	{
		JsonArray.Add(MakeShared<FJsonValueNumber>(StyleId));
	}

	// 配列を書き出し
	FString OutputString;
	const auto Writer = TJsonWriterFactory<>::Create(&OutputString);
	FJsonSerializer::Serialize(JsonArray, Writer);

	Send(EVoicevoxHttpApi::Morphable_Targets, EVoicevoxRequestVerb::POST, QueryString.ToString(), OutputString, [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				ReceiveMorphableTargetDelegate.ExecuteIfBound(FVoicevoxJsonObjectConverter::JsonObjectConverterToMorphableTarget(JsonString));
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}

/**
 * @brief 指定された2種類のスタイルで音声を合成、指定した割合でモーフィングした音声を取得
 */
void UVoicevoxEngineOssSubsystem::RequestSynthesisMorphing(const FVoicevoxAudioQuery& AudioQuery, const VoicevoxStyleId BaseSpeaker,
	const VoicevoxStyleId TargetSpeaker, const float MorphRate, const bool bEnableInterrogativeUpspeak)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("base_speaker=%d&"), BaseSpeaker);
	QueryString.Appendf(TEXT("target_speaker=%d&"), TargetSpeaker);
	QueryString.Appendf(TEXT("morph_rate=%f&"), MorphRate);
	QueryString.Appendf(TEXT("enable_interrogative_upspeak=%s"), bEnableInterrogativeUpspeak ? TEXT("true") : TEXT("false"));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	FString OutputString;
	FVoicevoxJsonObjectConverter::AudioQueryToJsonString(AudioQuery, OutputString);
	
	Send(EVoicevoxHttpApi::Synthesis_Morphing, EVoicevoxRequestVerb::POST, QueryString.ToString(), OutputString, [this](const int Code, const TArray<uint8>& OutBytes, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				ReceiveWavDelegate.ExecuteIfBound(OutBytes);
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}		
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});	
}

//--------------------------------
// その他
//--------------------------------

/**
 * @brief base64エンコードされたwavデータを一纏めにし、wavファイルで取得
 * @param WavDataBase64List : base64エンコードされたWavデータの文字列
 */
void UVoicevoxEngineOssSubsystem::RequestConnectWaves(TArray<FString> WavDataBase64List)
{
	TArray<TSharedPtr<FJsonValue>> JsonArray;
	for (const auto& WavData : WavDataBase64List)
	{
		JsonArray.Add(MakeShared<FJsonValueString>(WavData));
	}
	FString OutputJsonString;
	const auto Writer = TJsonWriterFactory<>::Create(&OutputJsonString);
	FJsonSerializer::Serialize(JsonArray, Writer);
	
	Send(EVoicevoxHttpApi::Connect_Waves, EVoicevoxRequestVerb::POST, TEXT(""), OutputJsonString, [this](const int Code, const TArray<uint8>& OutBytes, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				ReceiveWavDelegate.ExecuteIfBound(OutBytes);
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});	
}

/**
 * @brief テキストがAquesTalk 風記法に従っているかどうかを判定します。
 */
void UVoicevoxEngineOssSubsystem::RequestValidateKana(const FString& Text)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("text=%s"), *FPlatformHttp::UrlEncode(Text));
	
	Send(EVoicevoxHttpApi::Validate_Kana, EVoicevoxRequestVerb::POST, QueryString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				ReceiveValidateKanaDelegate.ExecuteIfBound(JsonString.ToBool());
				break;
			}
			case 400:
			{
				VoicevoxErrorParseKanaResultNotification(JsonString);
				break;
			}			
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});	
}

/**
 * @brief 指定されたスタイルを初期化します。
 */
void UVoicevoxEngineOssSubsystem::RequestInitializeSpeaker(const VoicevoxStyleId StyleId, const bool bSkipReInit)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("speaker=%d&"), StyleId);
	QueryString.Appendf(TEXT("skip_reinit=%s"), bSkipReInit ? TEXT("true") : TEXT("false"));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	Send(EVoicevoxHttpApi::Initialize_Speaker, EVoicevoxRequestVerb::POST, QueryString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 204:
			{
				ReceiveInitializeSpeakerDelegate.ExecuteIfBound();
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});		
}

/**
 * @brief 指定されたスタイルが初期化されているかどうかを取得。
 */
void UVoicevoxEngineOssSubsystem::RequestIsInitializedSpeaker(const VoicevoxStyleId StyleId)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("speaker=%d"), StyleId);
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	Send(EVoicevoxHttpApi::Is_Initialized_Speaker, EVoicevoxRequestVerb::GET, QueryString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				ReceiveIsInitializeSpeakerDelegate.ExecuteIfBound(JsonString.ToBool());
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}

/**
 * @brief 対応デバイスの一覧を取得
 */
void UVoicevoxEngineOssSubsystem::RequestSupportedDevices()
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT(""));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("core_version=%s"), *CoreVersion);
	}
	
	Send(EVoicevoxHttpApi::Supported_Devices, EVoicevoxRequestVerb::GET, QueryString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				FVoicevoxSupportedDevices Devices = {};
				FJsonObjectConverter::JsonObjectStringToUStruct(JsonString, &Devices, 0, 0);
				ReceiveSupportedDevicesDelegate.ExecuteIfBound(Devices);
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});	
}

/**
 * @brief エンジンが保持しているプリセットの設定を取得
 */
void UVoicevoxEngineOssSubsystem::RequestPresets()
{
	Send(EVoicevoxHttpApi::Presets, EVoicevoxRequestVerb::GET, TEXT(""), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				const TArray<FVoicevoxPreset> Presets = FVoicevoxJsonObjectConverter::JsonObjectConverterToPresets(JsonString);
				ReceivePresetsDelegate.ExecuteIfBound(Presets);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});	
}

/**
 * @brief 新しいプリセットを追加
 */
void UVoicevoxEngineOssSubsystem::RequestAddPreset(FVoicevoxPreset& Preset) 
{
	const FString OutputString = FVoicevoxJsonObjectConverter::PresetConverterToJsonString(Preset);
	Send(EVoicevoxHttpApi::Add_Preset, EVoicevoxRequestVerb::POST, TEXT(""), OutputString, [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				ReceivePresetUpdateDelegate.ExecuteIfBound(FCString::Atoi(*JsonString));
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}			
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});	
}

/**
 * @brief 既存のプリセットを更新
 */
void UVoicevoxEngineOssSubsystem::RequestUpdatePreset(FVoicevoxPreset& Preset)
{
	const FString OutputString = FVoicevoxJsonObjectConverter::PresetConverterToJsonString(Preset);
	Send(EVoicevoxHttpApi::Update_Preset, EVoicevoxRequestVerb::POST, TEXT(""), OutputString, [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				ReceivePresetDeleteDelegate.ExecuteIfBound();
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}			
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});		
}

/**
 * @brief 既存のプリセットを削除
 */
void UVoicevoxEngineOssSubsystem::RequestDeletePreset(const int ID)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("id=%d"), ID);
		
	Send(EVoicevoxHttpApi::Delete_Preset, EVoicevoxRequestVerb::POST, QueryString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 204:
			{
				
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});	
}

/**
 * @brief 喋れるキャラクターの情報の一覧を取得
 */
void UVoicevoxEngineOssSubsystem::RequestSpeakers()
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT(""));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("core_version=%s"), *CoreVersion);
	}
	
	Send(EVoicevoxHttpApi::Speakers, EVoicevoxRequestVerb::GET, QueryString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				TArray<FVoicevoxMeta> List;
				FJsonObjectConverter::JsonArrayStringToUStruct(JsonString, &List, 0, 0);
				ReceiveMetasDelegate.ExecuteIfBound(List);
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});	
}

/**
 * @brief UUID で指定された喋れるキャラクターの情報を取得
 */
void UVoicevoxEngineOssSubsystem::RequestSpeakerInfo(const FString SpeakerUuid, EVoicevoxResourceFormat Format)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("speaker_uuid=%s"), *FPlatformHttp::UrlEncode(SpeakerUuid));
	QueryString.Appendf(TEXT("&resource_format=%s"), *StaticEnum<EVoicevoxResourceFormat>()->GetNameStringByValue(static_cast<int64>(Format)));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	Send(EVoicevoxHttpApi::Speaker_Info, EVoicevoxRequestVerb::GET, QueryString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				FVoicevoxSpeakerInfo SpeakerInfo{};
				FJsonObjectConverter::JsonObjectStringToUStruct(JsonString, &SpeakerInfo, 0, 0);
				ReceiveSpeakerInfoDelegate
				.ExecuteIfBound(SpeakerInfo);
				break;
			}
			case 404:
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}
	
/**
 * @brief 歌えるキャラクターの情報の一覧を取得
 */
void UVoicevoxEngineOssSubsystem::RequestSingers()
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT(""));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("core_version=%s"), *CoreVersion);
	}
	
	Send(EVoicevoxHttpApi::Singers, EVoicevoxRequestVerb::GET, QueryString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				TArray<FVoicevoxMeta> List;
				FJsonObjectConverter::JsonArrayStringToUStruct(JsonString, &List, 0, 0);
				ReceiveMetasDelegate.ExecuteIfBound(List);
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});	
}

/**
 * @brief UUID で指定された歌えるキャラクターの情報を取得
 */
void UVoicevoxEngineOssSubsystem::RequestSingerInfo(const FString SpeakerUuid, EVoicevoxResourceFormat Format)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("speaker_uuid=%s"), *FPlatformHttp::UrlEncode(SpeakerUuid));
	QueryString.Appendf(TEXT("&resource_format=%s"), *StaticEnum<EVoicevoxResourceFormat>()->GetNameStringByValue(static_cast<int64>(Format)));
	if (!CoreVersion.IsEmpty())
	{
		QueryString.Appendf(TEXT("&core_version=%s"), *CoreVersion);
	}
	
	Send(EVoicevoxHttpApi::Singer_Info, EVoicevoxRequestVerb::GET, QueryString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				FVoicevoxSpeakerInfo SpeakerInfo{};
				FJsonObjectConverter::JsonObjectStringToUStruct(JsonString, &SpeakerInfo, 0, 0);
				ReceiveSpeakerInfoDelegate
				.ExecuteIfBound(SpeakerInfo);
				break;
			}
			case 404:
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}

/**
 * @brief エンジンのバージョンを取得
 */
void UVoicevoxEngineOssSubsystem::RequestVersion()
{
	Send(EVoicevoxHttpApi::Version, EVoicevoxRequestVerb::GET, TEXT(""), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				ReceiveVersionDelegate.ExecuteIfBound(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});	
}

/**
 * @brief 利用可能なコアのバージョン一覧を取得
 */
void UVoicevoxEngineOssSubsystem::RequestCoreVersions()
{
	Send(EVoicevoxHttpApi::Core_Versions, EVoicevoxRequestVerb::GET, TEXT(""), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				TArray<FString> VersionList{};
				const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
				if (TSharedPtr<FJsonValue> JsonValue; FJsonSerializer::Deserialize(Reader, JsonValue) && JsonValue.IsValid())
				{
					if (const TArray<TSharedPtr<FJsonValue>>* JsonArray = nullptr; JsonValue->TryGetArray(JsonArray))
					{
						for (const TSharedPtr<FJsonValue>& Element : *JsonArray)
						{
							VersionList.Add(Element->AsString());
						}
					}
				}
				ReceiveCoreVersionDelegate.ExecuteIfBound(VersionList);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});	
}

/**
 * @brief エンジンマニフェストを取得
 */
void UVoicevoxEngineOssSubsystem::RequestEngineManifest()
{
	Send(EVoicevoxHttpApi::Engine_Manifest, EVoicevoxRequestVerb::GET, TEXT(""), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				FVoicevoxEngineManifest EngineManifest{};
				FJsonObjectConverter::JsonObjectStringToUStruct(JsonString, &EngineManifest, 0, 0);
				ReceiveEngineManifestDelegate.ExecuteIfBound(EngineManifest);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});	
}

/**
 * @brief ポータルページを返す。
 */
void UVoicevoxEngineOssSubsystem::RequestPortalPage()
{
	LaunchURL(EVoicevoxHttpApi::Get_Portal_Page);
}

//--------------------------------
// ユーザー辞書
//--------------------------------
	
/**
 * @brief ユーザー辞書に登録されている単語の一覧を取得する。
 */
void UVoicevoxEngineOssSubsystem::RequestUserDict()
{
	Send(EVoicevoxHttpApi::User_Dict, EVoicevoxRequestVerb::GET, TEXT(""), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				const TMap<FGuid, FVoicevoxRegisteredUserDictWord> Map = FVoicevoxJsonObjectConverter::JsonObjectConverterToRegisteredUserDictWord(JsonString);
				ReceiveUserDictDelegate.ExecuteIfBound(Map);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}

/**
 * @brief ユーザー辞書に単語を追加する。
 */
void UVoicevoxEngineOssSubsystem::RequestUserDictWord(const FVoicevoxCoreUserDictWord Word) 
{
	static const TCHAR* Names[] = {
		TEXT("PROPER_NOUN"),
		TEXT("COMMON_NOUN"),
		TEXT("VERB"),
		TEXT("ADJECTIVE"),
		TEXT("SUFFIX"),
	};
	
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("surface=%s&"), *FPlatformHttp::UrlEncode(Word.Surface));
	QueryString.Appendf(TEXT("pronunciation=%s&"), *FPlatformHttp::UrlEncode(Word.Pronunciation));
	QueryString.Appendf(TEXT("accent_type=%d&"), Word.AccentType);
	const int32 Index = static_cast<int32>(Word.WordType);
	QueryString.Appendf(TEXT("word_type=%s&"), Names[Index]);
	QueryString.Appendf(TEXT("priority=%d"), Word.Priority);
	
	Send(EVoicevoxHttpApi::User_Dict_Word, EVoicevoxRequestVerb::POST, QueryString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 200:
			{
				const FString UUID = JsonString.Replace(TEXT("\""), TEXT(""));
				ReceiveUserDictWordDelegate.ExecuteIfBound(FGuid(UUID));
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}
	
/**
 * @brief ユーザー辞書の単語を更新する。
 */
void UVoicevoxEngineOssSubsystem::RequestUserDictWordPut(const FGuid& WordUuid, const FVoicevoxCoreUserDictWord Word) 
{
	static const TCHAR* Names[] = {
		TEXT("PROPER_NOUN"),
		TEXT("COMMON_NOUN"),
		TEXT("VERB"),
		TEXT("ADJECTIVE"),
		TEXT("SUFFIX"),
	};
	
	const FString UUID = WordUuid.ToString(EGuidFormats::DigitsWithHyphensLower);
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("%s?"), *FPlatformHttp::UrlEncode(UUID));
	QueryString.Appendf(TEXT("surface=%s&"), *FPlatformHttp::UrlEncode(Word.Surface));
	QueryString.Appendf(TEXT("pronunciation=%s&"), *FPlatformHttp::UrlEncode(Word.Pronunciation));
	QueryString.Appendf(TEXT("accent_type=%d&"), Word.AccentType);
	const int32 Index = static_cast<int32>(Word.WordType);
	QueryString.Appendf(TEXT("word_type=%s&"), Names[Index]);
	QueryString.Appendf(TEXT("priority=%d"), Word.Priority);
	
	Send(EVoicevoxHttpApi::User_Dict_Word_Put, EVoicevoxRequestVerb::PUT, QueryString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 204:
			{
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}

/**
 * @brief ユーザー辞書から単語を削除する。
 */
void UVoicevoxEngineOssSubsystem::RequestUserDictWordDelete(const FGuid& WordUuid) 
{
	const FString UUID = WordUuid.ToString(EGuidFormats::DigitsWithHyphensLower);
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("%s"), *UUID);
	Send(EVoicevoxHttpApi::User_Dict_Word_Delete, EVoicevoxRequestVerb::DELETE, QueryString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 204:
			{
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}
	
/**
 * @brief ユーザー辞書をインポートする。
 */
void UVoicevoxEngineOssSubsystem::RequestImportUserDict(const TMap<FGuid, FVoicevoxRegisteredUserDictWord> UserDict, const bool bOverride)
{
	FStringBuilderBase QueryString;
	QueryString.Appendf(TEXT("override=%s"), bOverride ? TEXT("true") : TEXT("false"));
	const FString OutputJson = FVoicevoxJsonObjectConverter::RegisteredUserDictWordConverterToJsonString(UserDict);
	Send(EVoicevoxHttpApi::Import_User_Dict, EVoicevoxRequestVerb::POST, QueryString.ToString(), OutputJson, [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 204:
			{
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
			{
				ReceiveHttpStatusErrorDelegate.ExecuteIfBound(Code);
				break;
			}
		}
	});
}

//--------------------------------
// 設定
//--------------------------------
	
/**
 * @brief 設定ページを取得する。
 */
void UVoicevoxEngineOssSubsystem::RequestSetting()
{
	LaunchURL(EVoicevoxHttpApi::Setting_Get);
}

/**
 * @brief 設定を更新する。
 */
void UVoicevoxEngineOssSubsystem::RequestSettingPost(const EVoicevoxCorsPolicyMode Mode, const FString AllowOrigin)
{
	FStringBuilderBase BodyString;
	BodyString.Appendf(TEXT("cors_policy_mode=%s"), Mode == EVoicevoxCorsPolicyMode::All ? TEXT("all") : TEXT("localapps"));
	BodyString.Appendf(TEXT("&allow_origin=%s"), *AllowOrigin);
	Send(EVoicevoxHttpApi::Setting_Post, EVoicevoxRequestVerb::POST, TEXT(""), BodyString.ToString(), [this](const int Code, const FString& JsonString)
	{
		switch (Code)
		{
			case 204:
			{
				break;
			}
			case 422:
			{
				VoicevoxErrorResultNotification(JsonString);
				break;
			}
			default:
				break;
		}
	});
}

//--------------------------------	
// VOICEVOX Web Error関連
//--------------------------------

/**
 * @brief エラー結果を通知
 */
void UVoicevoxEngineOssSubsystem::VoicevoxErrorResultNotification(const FString& JsonString) const
{
	const FHTTPValidationError ValidationError = FVoicevoxJsonObjectConverter::JsonObjectConverterToValidationError(JsonString);
	ReceiveValidationErrorDelegate.ExecuteIfBound(ValidationError);
}

/**
 * @brief 読み仮名のパース失敗エラー結果を通知
 * @param [in] JsonString : サーバーから受け取ったエラーのJSON文字列
 */
void UVoicevoxEngineOssSubsystem::VoicevoxErrorParseKanaResultNotification(const FString& JsonString) const
{
	const FParseKanaBadRequestCollapse ParseKanaError = FVoicevoxJsonObjectConverter::JsonObjectConverterToParseKananError(JsonString);
	ReceiveParseKanaErrorDelegate.ExecuteIfBound(ParseKanaError);
}
