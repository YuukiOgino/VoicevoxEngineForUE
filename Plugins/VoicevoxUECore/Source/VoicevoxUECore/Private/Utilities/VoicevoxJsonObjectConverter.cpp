// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief VOICEVOXのJSON変換を実行する CPPファイル
 * @author Yuuki Ogino
 */
#include "Utilities/VoicevoxJsonObjectConverter.h"
#include "JsonObjectConverter.h"
#include "Subsystems/VoicevoxCoreApiSubsystem.h"

/**
 * @brief AudioQueryをJSON(AudioQuery型)へ変換する
 */
bool FVoicevoxJsonObjectConverter::AudioQueryToJsonString(const FVoicevoxAudioQuery& AudioQuery, FString& OutJsonString)
{
	const TSharedRef<FJsonObject> JsonObject = AudioQueryToJsonObject(AudioQuery);
	const auto Writer = TJsonWriterFactory<>::Create(&OutJsonString);
	FJsonSerializer::Serialize(JsonObject, Writer);
	return true;
}

/**
 * @brief AudioQueryの配列をJSON(AudioQuery型の配列)へ変換する
 * @param [in] AudioQueryList : 音声合成用のクエリの配列
 * @param [out] OutJsonString : JSON(AudioQuery型の配列)
 * @return 出力処理が成功したか
 */
bool FVoicevoxJsonObjectConverter::AudioQueryToJsonString(const TArray<FVoicevoxAudioQuery>& AudioQueryList, FString& OutJsonString)
{
	// JSON値配列を作成
	TArray<TSharedPtr<FJsonValue>> JsonArray;
	for (auto Value : AudioQueryList)
	{
		JsonArray.Add(MakeShared<FJsonValueObject>(AudioQueryToJsonObject(Value)));
	}
		
	const auto Writer = TJsonWriterFactory<>::Create(&OutJsonString);
	FJsonSerializer::Serialize(JsonArray, Writer);
	return true;
}

/**
 * @brief AudioQueryをJJsonObjectへ変換する
 */
TSharedRef<FJsonObject> FVoicevoxJsonObjectConverter::AudioQueryToJsonObject(const FVoicevoxAudioQuery& AudioQuery)
{
	const TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
	
	TArray<TSharedPtr<FJsonValue>> AccentPhrasesJsonArray;
	for (auto Value : AudioQuery.Accent_Phrases)
	{
		TSharedRef<FJsonObject> Obj = AccentPhrasesToJsonObject(Value);
		AccentPhrasesJsonArray.Add(MakeShared<FJsonValueObject>(Obj));
	}
	
	JsonObject->SetArrayField(TEXT("accent_phrases"), AccentPhrasesJsonArray);
	JsonObject->SetNumberField(TEXT("speedScale"),  AudioQuery.SpeedScale);
	JsonObject->SetNumberField(TEXT("pitchScale"),  AudioQuery.PitchScale);
	JsonObject->SetNumberField(TEXT("intonationScale"),  AudioQuery.IntonationScale);
	JsonObject->SetNumberField(TEXT("volumeScale"),  AudioQuery.VolumeScale);
	JsonObject->SetNumberField(TEXT("prePhonemeLength"),  AudioQuery.PrePhonemeLength);
	JsonObject->SetNumberField(TEXT("postPhonemeLength"),  AudioQuery.PostPhonemeLength);
	JsonObject->SetNumberField(TEXT("pauseLength"),  AudioQuery.PauseLength);
	JsonObject->SetNumberField(TEXT("pauseLengthScale"),  AudioQuery.PauseLengthScale);
	JsonObject->SetNumberField(TEXT("outputSamplingRate"),  AudioQuery.OutputSamplingRate);
	JsonObject->SetBoolField(TEXT("outputStereo"),  AudioQuery.bOutputStereo);
	JsonObject->SetStringField(TEXT("kana"),  AudioQuery.Kana);
	return JsonObject;
}

/**
 * @brief AccentPhraseをJSON(AccentPhrase型)へ変換する
 */
bool FVoicevoxJsonObjectConverter::AccentPhrasesToJsonObject(const FVoicevoxAccentPhrase& AccentPhrase, FString& OutJsonString)
{
	const auto Writer = TJsonWriterFactory<>::Create(&OutJsonString);
	FJsonSerializer::Serialize(AccentPhrasesToJsonObject(AccentPhrase), Writer);
	return true;
}

/**
 * @brief AccentPhraseの配列を無名配列のJSONに変換する
 */
FString FVoicevoxJsonObjectConverter::AccentPhraseConverterToJsonString(TArray<FVoicevoxAccentPhrase> AccentPhrases)
{
	// JSON値配列を作成
	TArray<TSharedPtr<FJsonValue>> JsonArray;

	for (const auto& AccentPhrase: AccentPhrases)
	{
		JsonArray.Add(MakeShared<FJsonValueObject>(AccentPhrasesToJsonObject(AccentPhrase)));
	}

	// 配列を書き出し
	FString OutputString;
	const auto Writer = TJsonWriterFactory<>::Create(&OutputString);
	FJsonSerializer::Serialize(JsonArray, Writer);

	return OutputString;
}

/**
 * @brief AccentPhraseをJsonObjectへ変換する
 */
TSharedRef<FJsonObject> FVoicevoxJsonObjectConverter::AccentPhrasesToJsonObject(const FVoicevoxAccentPhrase& AccentPhrase)
{
	TSharedRef<FJsonObject> Obj = MakeShared<FJsonObject>();
	TArray<TSharedPtr<FJsonValue>> MoraJsonArray;

	for (const FVoicevoxMora& Mora : AccentPhrase.Moras)
	{
		MoraJsonArray.Add(MakeShared<FJsonValueObject>(MoraToJsonObject(Mora)));
	}
	Obj->SetArrayField(TEXT("moras"), MoraJsonArray);
	Obj->SetNumberField(TEXT("accent"), AccentPhrase.Accent);

	if (AccentPhrase.Pause_Mora.Text.IsEmpty())
	{
		Obj->SetObjectField(TEXT("pause_mora"), nullptr);
	}
	else
	{
		Obj->SetObjectField(TEXT("pause_mora"), MoraToJsonObject(AccentPhrase.Pause_Mora));
	}
		
	Obj->SetBoolField(TEXT("is_interrogative"), AccentPhrase.bIs_Interrogative);
	
	return Obj;
}

/**
 * @brief MoraをJSON(Mora型)へ変換する
 */
bool FVoicevoxJsonObjectConverter::MoraToJsonObject(const FVoicevoxMora& Mora, FString& OutJsonString)
{
	const auto Writer = TJsonWriterFactory<>::Create(&OutJsonString);
	FJsonSerializer::Serialize(MoraToJsonObject(Mora), Writer);
	return true;
}

/**
 * @brief MoraをJsonObjectへ変換する
 */
TSharedRef<FJsonObject> FVoicevoxJsonObjectConverter::MoraToJsonObject(const FVoicevoxMora& Mora)
{
	TSharedRef<FJsonObject> Obj = MakeShared<FJsonObject>();
	Obj->SetStringField(TEXT("text"),  Mora.Text);
	Obj->SetStringField(TEXT("vowel"),  Mora.Vowel);
	Obj->SetNumberField(TEXT("vowel_length"),Mora.Vowel_Length);
	
	if (Mora.Vowel == TEXT("pau"))
	{
		// pause_moraは子音のパラメータ（consonant、consonant_length）にnull以外が入るとインデックス範囲外エラーが起きる
		Obj->SetObjectField(TEXT("consonant"),  nullptr);
		Obj->SetObjectField(TEXT("consonant_length"),  nullptr);
		Obj->SetNumberField(TEXT("pitch"),  0);
	}
	else if (Mora.Vowel == TEXT("N"))
	{
		// Nは子音のパラメータ（consonant、consonant_length）にnull以外が入ると型チェックが通らなくなる
		Obj->SetObjectField(TEXT("consonant"),  nullptr);
		Obj->SetObjectField(TEXT("consonant_length"),  nullptr);
		Obj->SetNumberField(TEXT("pitch"),  Mora.Pitch);
	}
	else if (Mora.Consonant.IsEmpty())
	{
		// 母音のみは子音のパラメータ（consonant、consonant_length）にnull以外が入ると型チェックが通らなくなる
		Obj->SetObjectField(TEXT("consonant"),  nullptr);
		Obj->SetObjectField(TEXT("consonant_length"),  nullptr);
		Obj->SetNumberField(TEXT("pitch"),  Mora.Pitch);
	}
	else
	{
		Obj->SetStringField(TEXT("consonant"),  Mora.Consonant);
		Obj->SetNumberField(TEXT("consonant_length"),  Mora.Consonant_Length);
		Obj->SetNumberField(TEXT("pitch"),  Mora.Pitch);
	}

	return Obj;
}

/**
 * @brief 音符情報をJSON(Note型)に変換する
 */
bool FVoicevoxJsonObjectConverter::NoteToJsonObject(const FVoicevoxNote& Note, FString& OutJsonString)
{
	const auto Writer = TJsonWriterFactory<>::Create(&OutJsonString);
	FJsonSerializer::Serialize(NoteToJsonObject(Note), Writer);
	return true;
}

/**
 * @brief 音符情報をJsonObjectへ変換する
 */
TSharedRef<FJsonObject> FVoicevoxJsonObjectConverter::NoteToJsonObject(const FVoicevoxNote& Note)
{
	TSharedRef<FJsonObject> NoteObj = MakeShared<FJsonObject>();
		
	// IDにnullか文字列を入れる必要があるため、UStructToJsonObjectは使用しない
	if (Note.ID.IsEmpty())
	{
		NoteObj->SetObjectField(TEXT("id"), nullptr);
	}
	else
	{
		NoteObj->SetStringField(TEXT("id"),  Note.ID);
	}
	
	if (Note.Key < 0)
	{
		NoteObj->SetObjectField(TEXT("key"), nullptr);
	}
	else
	{
		NoteObj->SetNumberField(TEXT("key"),  Note.Key);
	}
	
	NoteObj->SetNumberField(TEXT("frame_length"),  Note.Frame_Length);
	NoteObj->SetStringField(TEXT("lyric"),  Note.Lyric);
	
	return NoteObj;
}

/**
 * @brief 楽譜情報をJSON(Score型)に変換する
 */
FString FVoicevoxJsonObjectConverter::ScoreConverterToJsonString(const FVoicevoxScore& Score)
{
	FString OutputString;
	const auto Writer = TJsonWriterFactory<>::Create(&OutputString);
	FJsonSerializer::Serialize(ScoreConverterToJsonObject(Score), Writer);
	
	return OutputString;
}

/**
 * @brief 楽譜情報ををJsonObjectへ変換する
 */
TSharedRef<FJsonObject> FVoicevoxJsonObjectConverter::ScoreConverterToJsonObject(FVoicevoxScore Score)
{
	const TSharedRef<FJsonObject> Obj = MakeShared<FJsonObject>();
	TArray<TSharedPtr<FJsonValue>> NoteJsonArray;
	
	for (const auto& Note: Score.Notes)
	{
		NoteJsonArray.Add(MakeShared<FJsonValueObject>(NoteToJsonObject(Note)));
	}
	
	Obj->SetArrayField(TEXT("notes"), NoteJsonArray);
	
	return Obj;
}

/**
 * @brief フレームごとの音声合成用のクエリをJSON(FrameAudioQuery型)に変換する
 */
FString FVoicevoxJsonObjectConverter::FrameAudioQueryConverterToJsonString(const FVoicevoxFrameAudioQuery& FrameAudioQuery)
{
	FString OutputString;
	const auto Writer = TJsonWriterFactory<>::Create(&OutputString);
	FJsonSerializer::Serialize(FrameAudioQueryConverterToJsonObject(FrameAudioQuery), Writer);
		
	return OutputString;
}

/**
 * @brief フレームごとの音声合成用のクエリをJsonObjectへ変換する
 */
TSharedRef<FJsonObject> FVoicevoxJsonObjectConverter::FrameAudioQueryConverterToJsonObject(FVoicevoxFrameAudioQuery FrameAudioQuery)
{
	const TSharedRef<FJsonObject> Obj = MakeShared<FJsonObject>();
	
	TArray<TSharedPtr<FJsonValue>> F0JsonArray;
	for (const float& f : FrameAudioQuery.F0)
	{
		F0JsonArray.Add(MakeShared<FJsonValueNumber>(f));
	}
	
	Obj->SetArrayField(TEXT("f0"), F0JsonArray);
	
	TArray<TSharedPtr<FJsonValue>> VolumeJsonArray;
	for (const float& v : FrameAudioQuery.Volume)
	{
		VolumeJsonArray.Add(MakeShared<FJsonValueNumber>(v));
	}
	
	Obj->SetArrayField(TEXT("volume"), VolumeJsonArray);
	
	TArray<TSharedPtr<FJsonValue>> PhonemeJsonArray;
	for (const auto& FramePhoneme : FrameAudioQuery.Phoneme)
	{
		PhonemeJsonArray.Add(MakeShared<FJsonValueObject>(FramePhonemeToJsonObject(FramePhoneme)));
	}
	
	Obj->SetArrayField(TEXT("phonemes"), PhonemeJsonArray);
	Obj->SetNumberField(TEXT("volumeScale"), FrameAudioQuery.VolumeScale);
	Obj->SetNumberField(TEXT("outputSamplingRate"), FrameAudioQuery.OutputSamplingRate);
	Obj->SetBoolField(TEXT("outputStereo"), FrameAudioQuery.bOutputStereo);
	
	return Obj;
}

/**
 * @brief JSON(FrameAudioQuery型)をフレームごとの音声合成用のクエリに変換する
 */
FVoicevoxFrameAudioQuery FVoicevoxJsonObjectConverter::JsonObjectStringToxFrameAudioQuery(const FString& JsonString)
{
	FVoicevoxFrameAudioQuery FrameAudioQuery{};
	
	const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
	if (TSharedPtr<FJsonValue> JsonValue; FJsonSerializer::Deserialize(Reader, JsonValue) && JsonValue.IsValid())
	{
		if (JsonValue.IsValid() && JsonValue->Type == EJson::Object)
		{
			const TSharedPtr<FJsonObject> JsonObject = JsonValue->AsObject();

			for (const TArray<TSharedPtr<FJsonValue>> F0JsonArray = JsonObject->GetArrayField(TEXT("f0"));
				const TSharedPtr<FJsonValue>& Element : F0JsonArray)
			{
				if (float F0 = 0.f; Element->TryGetNumber(F0))
				{
					FrameAudioQuery.F0.Add(F0);
				}
			}
					
			for (const TArray<TSharedPtr<FJsonValue>> VolumeJsonArray = JsonObject->GetArrayField(TEXT("volume"));
				const TSharedPtr<FJsonValue>& Element : VolumeJsonArray)
			{
				if (float Volume = 0.f; Element->TryGetNumber(Volume))
				{
					FrameAudioQuery.Volume.Add(Volume);
				}
			}
					
			for (const TArray<TSharedPtr<FJsonValue>> PhonemesJsonArray = JsonObject->GetArrayField(TEXT("phonemes"));
				const TSharedPtr<FJsonValue>& Element : PhonemesJsonArray)
			{
				FVoicevoxFramePhoneme Phoneme;
				if (FJsonObjectConverter::JsonObjectToUStruct(Element->AsObject().ToSharedRef(), FVoicevoxFramePhoneme::StaticStruct(), &Phoneme))
				{
					FrameAudioQuery.Phoneme.Add(Phoneme);
				}
			}
					
			FrameAudioQuery.bOutputStereo = JsonObject->GetBoolField(TEXT("outputStereo"));
			FrameAudioQuery.OutputSamplingRate = JsonObject->GetIntegerField(TEXT("outputSamplingRate"));
			FrameAudioQuery.VolumeScale = JsonObject->GetNumberField(TEXT("volumeScale"));
		}
				
	}
	
	return FrameAudioQuery;
}

/**
 * @brief 音素情報をJSON(FramePhoneme型)に変換する
 */
bool FVoicevoxJsonObjectConverter::FramePhonemeToJsonObject(const FVoicevoxFramePhoneme& FramePhoneme, FString& OutJsonString)
{
	const auto Writer = TJsonWriterFactory<>::Create(&OutJsonString);
	FJsonSerializer::Serialize(FramePhonemeToJsonObject(FramePhoneme), Writer);
	return true;
}

/**
 * @brief 音素情報をJSON(SingFrame型)に変換する
 */
bool FVoicevoxJsonObjectConverter::SingFrameToJsonObject(const FVoicevoxScore& Score, const FVoicevoxFrameAudioQuery& FrameAudioQuery, FString& OutJsonString)
{
	const TSharedRef<FJsonObject> Obj = MakeShared<FJsonObject>();
	Obj->SetObjectField(TEXT("score"), ScoreConverterToJsonObject(Score));
	Obj->SetObjectField(TEXT("frame_audio_query"), FrameAudioQueryConverterToJsonObject(FrameAudioQuery));
	const auto Writer = TJsonWriterFactory<>::Create(&OutJsonString);
	FJsonSerializer::Serialize(Obj, Writer);
	return true;
}

/**
 * @brief 音素情報をJsonObjectへ変換する
 */
TSharedRef<FJsonObject> FVoicevoxJsonObjectConverter::FramePhonemeToJsonObject(const FVoicevoxFramePhoneme& FramePhoneme)
{
	TSharedRef<FJsonObject> FramePhonemeObj = MakeShared<FJsonObject>();
		
	// note_idにnullか文字列を入れる必要があるため、UStructToJsonObjectは使用しない
	if (FramePhoneme.Note_ID.IsEmpty())
	{
		FramePhonemeObj->SetObjectField(TEXT("note_id"), nullptr);
	}
	else
	{
		FramePhonemeObj->SetStringField(TEXT("note_id"),  FramePhoneme.Note_ID);
	}
		
	FramePhonemeObj->SetStringField(TEXT("phoneme"),  FramePhoneme.Phoneme);
	FramePhonemeObj->SetNumberField(TEXT("frame_length"),  FramePhoneme.Frame_Length);
	
	return FramePhonemeObj;
}

/**
 * @brief VOICEVOXから受信したAccentPhraseの無名配列のJSONを変換する
 */
TArray<FVoicevoxAccentPhrase> FVoicevoxJsonObjectConverter::JsonObjectConverterToAccentPhrase(const FString& JsonString)
{
	TArray<FVoicevoxAccentPhrase> AccentPhrases;
	const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
	if (TSharedPtr<FJsonValue> JsonValue; FJsonSerializer::Deserialize(Reader, JsonValue) && JsonValue.IsValid())
	{
		if (const TArray<TSharedPtr<FJsonValue>>* JsonArray = nullptr; JsonValue->TryGetArray(JsonArray))
		{
			for (const TSharedPtr<FJsonValue>& Element : *JsonArray)
			{
				FVoicevoxAccentPhrase AccentPhrase;
				if (FJsonObjectConverter::JsonObjectToUStruct(Element->AsObject().ToSharedRef(), FVoicevoxAccentPhrase::StaticStruct(), &AccentPhrase))
				{
					AccentPhrases.Add(AccentPhrase);
				}
			}
		}
	}
	return AccentPhrases;
}


/**
 * @brief VOICEVOXから受信したRegisteredUserDictWordの連想配列のJSONを変換する
 */
TMap<FGuid, FVoicevoxRegisteredUserDictWord> FVoicevoxJsonObjectConverter::JsonObjectConverterToRegisteredUserDictWord(const FString& JsonString)
{
	TMap<FGuid, FVoicevoxRegisteredUserDictWord> Result;
	TSharedPtr<FJsonObject> RootObject;
	if (const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString); !FJsonSerializer::Deserialize(Reader, RootObject) || !RootObject.IsValid())
	{
		UE_LOG(LogVoicevoxApi, Error, TEXT("JSON Deserialize failed"));
		return Result;
	}
	
	for (const auto& Pair : RootObject->Values)
	{
		FString Key = GetData(Pair.Key);

		TSharedPtr<FJsonObject> EntryObj = Pair.Value->AsObject();
		if (!EntryObj.IsValid()) continue;

		FVoicevoxRegisteredUserDictWord UserDict;
		if (FJsonObjectConverter::JsonObjectToUStruct(EntryObj.ToSharedRef(), FVoicevoxRegisteredUserDictWord::StaticStruct(), &UserDict))
		{
			Result.Add(FGuid(Key), UserDict);
		}
	}
	
	return Result;
}

/**
 * @brief RegisteredUserDictWordの連想配列をJSON文字列に変換する
 */
FString FVoicevoxJsonObjectConverter::RegisteredUserDictWordConverterToJsonString(const TMap<FGuid, FVoicevoxRegisteredUserDictWord>& UserDict)
{
	FString OutputString;
	const auto Writer = TJsonWriterFactory<>::Create(&OutputString);
	const TSharedRef<FJsonObject> Obj = MakeShared<FJsonObject>();
	TArray<TSharedPtr<FJsonValue>> NoteJsonArray;
	
	for (const TPair<FGuid, FVoicevoxRegisteredUserDictWord>& Pair : UserDict)
	{
		TSharedPtr<FJsonObject> EntryObj = FJsonObjectConverter::UStructToJsonObject( Pair.Value);
		Obj->SetObjectField(Pair.Key.ToString(EGuidFormats::DigitsWithHyphensLower), EntryObj);
	}
	
	FJsonSerializer::Serialize(Obj, Writer);
	
	return OutputString;
}

/**
 * @brief VOICEVOXから受信したモーフィング相手としての情報のJSONを変換する
 * @param [in] JsonString : モーフィング相手としての情報のJSON
 * @retun FMorphableTarget
 */
FMorphableTarget FVoicevoxJsonObjectConverter::JsonObjectConverterToMorphableTarget(const FString& JsonString)
{
	FMorphableTarget MorphableTarget{};
	const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
	if (TSharedPtr<FJsonValue> JsonValue; FJsonSerializer::Deserialize(Reader, JsonValue) && JsonValue.IsValid())
	{
		if (TArray<TSharedPtr<FJsonValue>>* JsonArray = nullptr; JsonValue->TryGetArray(JsonArray))
		{
			for (const TSharedPtr<FJsonValue>& Element : *JsonArray)
			{
				if (TSharedPtr<FJsonObject>* Object; Element->TryGetObject(Object))
				{
					FAdditionalProperties AdditionalProperties;
					for (const TPair<FString, TSharedPtr<FJsonValue>>& Value : Object->ToSharedRef()->Values)
					{
						TSharedPtr<FJsonObject>* IsMorphableObject;
						if (Value.Value->TryGetObject(IsMorphableObject))
						{
							int32 StyleId = FCString::Atoi(*Value.Key);
							AdditionalProperties.Is_MorphableCollapse.Add({StyleId, IsMorphableObject->ToSharedRef()->GetBoolField(TEXT("is_morphable"))}); 
						}
					}
					
					MorphableTarget.AdditionalProperties.Add(AdditionalProperties);
				}
			}
		}
	}
	
	return MorphableTarget;
}

/**
 * @brief VOICEVOXから受信したプリセット情報の配列のJSONを変換する
 */
TArray<FVoicevoxPreset> FVoicevoxJsonObjectConverter::JsonObjectConverterToPresets(const FString& JsonString)
{
	TArray<FVoicevoxPreset> Presets;
	FJsonObjectConverter::JsonArrayStringToUStruct(JsonString, &Presets, 0, 0);
	return Presets;
}

/**
 * @brief プリセット情報をJSON文字列へ変換する
 */
FString FVoicevoxJsonObjectConverter::PresetConverterToJsonString(const FVoicevoxPreset& Preset)
{
	FString OutputString;
	const auto Writer = TJsonWriterFactory<>::Create(&OutputString);
	const TSharedRef<FJsonObject> Obj = PresetToJsonObject(Preset);
	FJsonSerializer::Serialize(Obj, Writer);
	return OutputString;
}

/**
 * プリセットをJsonObjectへ変換する
 */
TSharedRef<FJsonObject> FVoicevoxJsonObjectConverter::PresetToJsonObject(const FVoicevoxPreset& Preset)
{
	const TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
	
	JsonObject->SetNumberField(TEXT("id"), Preset.ID);
	JsonObject->SetStringField(TEXT("name"), Preset.Name);
	JsonObject->SetStringField(TEXT("speaker_uuid"), Preset.Speaker_UUID);
	JsonObject->SetNumberField(TEXT("style_id"), Preset.Style_ID);
	JsonObject->SetNumberField(TEXT("speedScale"), Preset.SpeedScale);
	JsonObject->SetNumberField(TEXT("pitchScale"), Preset.PitchScale);
	JsonObject->SetNumberField(TEXT("volumeScale"), Preset.VolumeScale);
	JsonObject->SetNumberField(TEXT("prePhonemeLength"), Preset.PrePhonemeLength);
	JsonObject->SetNumberField(TEXT("postPhonemeLength"), Preset.PostPhonemeLength);
	JsonObject->SetNumberField(TEXT("pauseLength"), Preset.PauseLength);
	JsonObject->SetNumberField(TEXT("pauseLengthScale"), Preset.PauseLengthScale);
	return JsonObject;
}

/**
 * @brief VOICEVOXから受信したValidationErrorのJSONを変換する
 */
FHTTPValidationError FVoicevoxJsonObjectConverter::JsonObjectConverterToValidationError(const FString& JsonString)
{
	FHTTPValidationError ValidationError{};
	const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
	if (TSharedPtr<FJsonValue> JsonValue; FJsonSerializer::Deserialize(Reader, JsonValue) && JsonValue.IsValid())
	{
		if (JsonValue.IsValid() && JsonValue->Type == EJson::Object)
		{
			const TSharedPtr<FJsonObject> JsonObject = JsonValue->AsObject();
			if (!JsonObject->TryGetStringField(TEXT("detail"), ValidationError.DetailMessage))
			{
				for (const TArray<TSharedPtr<FJsonValue>> DetailJsonArray = JsonObject->GetArrayField(TEXT("detail"));
						const TSharedPtr<FJsonValue>& Element : DetailJsonArray)
				{
					FValidationError Error;
					Error.Type = Element->AsObject()->GetStringField(TEXT("type"));
					Error.Msg = Element->AsObject()->GetStringField(TEXT("msg"));
					Error.Input = Element->AsObject()->GetStringField(TEXT("input"));
					for (const TArray<TSharedPtr<FJsonValue>> LocJsonArray = JsonObject->GetArrayField(TEXT("loc"));
						const TSharedPtr<FJsonValue>& LocElement : LocJsonArray)
					{
						// locはStringかIntのどちらかが入っているので、文字列変換に失敗した場合は数値を文字列変換する
						FString Output;
						LocElement->TryGetString(Output);
						if (!Output.IsEmpty())
						{
							Error.Loc.Add(Output);
							continue;
						}
					
						int Loc;
						LocElement->TryGetNumber(Loc);
						Error.Loc.Add(FString::FromInt(Loc));
					}
				
					if (Element->AsObject()->HasField(TEXT("ctx")))
					{
						Error.Ctx = Element->AsObject()->GetObjectField(TEXT("ctx"));
					}
					else
					{
						Error.Ctx.Reset();
					}
				
					ValidationError.Detail.Add(Error);
				}
			}
		}
	}
	
	return ValidationError;
}

/**
 * @brief VOICEVOXから受信した読み仮名のパース失敗エラーのJSONを変換する
 */
FParseKanaBadRequestCollapse FVoicevoxJsonObjectConverter::JsonObjectConverterToParseKananError(const FString& JsonString)
{
	FParseKanaBadRequestCollapse ParseKanaError{};
	const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
	if (TSharedPtr<FJsonValue> JsonValue; FJsonSerializer::Deserialize(Reader, JsonValue) && JsonValue.IsValid())
	{
		if (JsonValue.IsValid() && JsonValue->Type == EJson::Object)
		{
			const TSharedPtr<FJsonObject> JsonObject = JsonValue->AsObject();
			ParseKanaError.ErrorName = JsonObject->GetStringField(TEXT("error_name"));
			ParseKanaError.Text = JsonObject->GetStringField(TEXT("text"));
			if (JsonObject->HasField(TEXT("error_args")))
			{
				const TSharedPtr<FJsonObject> Arg = JsonObject->GetObjectField(TEXT("error_args"));
				for (auto Element : Arg->Values)
				{
					FString ArgText;
					Element.Value->TryGetString(ArgText);
					ParseKanaError.ErrorArgs.Add(Element.Key, ArgText);
				}
			}
		}
	}
	
	return ParseKanaError;
}