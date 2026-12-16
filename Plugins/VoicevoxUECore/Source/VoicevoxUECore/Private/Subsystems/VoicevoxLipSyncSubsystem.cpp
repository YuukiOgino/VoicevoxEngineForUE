// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @brief  VOICEVOXで生成されたAudioQueryからリップシンク情報を取得するSubsystem CPPファイル
 * @author Yuuki Ogino
 */
#include "Subsystems/VoicevoxLipSyncSubsystem.h"

//--------------------------------
// override
//--------------------------------
	
/**
 * @brief Initialize
 */
void UVoicevoxLipSyncSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	VowelMap.Reserve(8);
	VowelMap.Add(TEXT("a"), ELipSyncVowelType::A);
	VowelMap.Add(TEXT("i"), ELipSyncVowelType::I);
	VowelMap.Add(TEXT("u"), ELipSyncVowelType::U);
	VowelMap.Add(TEXT("e"), ELipSyncVowelType::E);
	VowelMap.Add(TEXT("o"), ELipSyncVowelType::O);
	VowelMap.Add(TEXT("cl"), ELipSyncVowelType::CL);
	VowelMap.Add(TEXT("N"), ELipSyncVowelType::Non);
	VowelMap.Add(TEXT("pau"), ELipSyncVowelType::Non);
}

//--------------------------------
// VOICEVOX CORE LipSync関連
//--------------------------------
	
/**
 * @brief VOICEVOXで取得したAudioQuery元に、中品質なLipSyncに必要なデータリストを取得
 */
TArray<FVoicevoxLipSync> UVoicevoxLipSyncSubsystem::GetLipSyncList(FVoicevoxAudioQuery AudioQuery, bool bIsSimple, float PitchModulation)
{
	TArray<FVoicevoxLipSync> List;
	List.Empty();
	
	List.Add({.VowelType = ELipSyncVowelType::Non, .Length = AudioQuery.PrePhonemeLength / AudioQuery.SpeedScale, .IsConsonant = false, .IsLabialOrPlosive = false});
	
	for (auto [Moras, Accent, Pause_mora, Is_interrogative] : AudioQuery.Accent_Phrases)
	{
		for (auto [Text, Consonant, Consonant_length, Vowel, Vowel_length, Pitch] : Moras)
		{
			if (bIsSimple)
			{
				List.Add({.VowelType = VowelMap[Vowel], .Length = Vowel_length / AudioQuery.SpeedScale + Consonant_length / AudioQuery.SpeedScale });
			}
			else
			{
				if (!Consonant.IsEmpty())
				{
					FString C = Consonant.ToLower();
					const bool IsLabialOrPlosive = C.Equals(TEXT("w")) || C.Equals(TEXT("m")) || C.Equals(TEXT("b")) || C.Equals(TEXT("p")) || C.Equals(TEXT("f")) || C.Equals(TEXT("v"));
					List.Add({.VowelType = VowelMap[Vowel], .Length = Consonant_length / AudioQuery.SpeedScale, .IsConsonant = true, .IsLabialOrPlosive = IsLabialOrPlosive});
				}
				List.Add({.VowelType = VowelMap[Vowel], .Length = Vowel_length / AudioQuery.SpeedScale, .IsConsonant = false, .IsLabialOrPlosive = false});
			}
			
		}

		if (Pause_mora.Vowel.Equals(TEXT("pau"), ESearchCase::IgnoreCase))
		{
			List.Add({.VowelType = ELipSyncVowelType::Non, .Length = Pause_mora.Vowel_Length / AudioQuery.SpeedScale, .IsConsonant = false, .IsLabialOrPlosive = false});
		}
	}

	List.Add({.VowelType = ELipSyncVowelType::Non, .Length = AudioQuery.PostPhonemeLength / AudioQuery.SpeedScale, .IsConsonant = false, .IsLabialOrPlosive = false});
	
	return List;
}