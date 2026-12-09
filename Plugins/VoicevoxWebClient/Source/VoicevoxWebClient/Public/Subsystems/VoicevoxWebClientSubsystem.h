// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxWebClientSubsystem.h
 * @brief VOICEVOXのWeb Client Subsystemヘッダーファイル
 * @author Yuuki Ogino
 */
#pragma once

#include "Subsystems/VoicevoxEngineOssSubsystem.h"
#include "Subsystems/VoicevoxWebApiSubsystem.h"
#include "VoicevoxWebClientSubsystem.generated.h"

//------------------------------------------------------------------------
// class
//------------------------------------------------------------------------

/**
 * @class UVoicevoxWebClientSubsystem
 * @brief VOICEVOX COREのWeb Client Subsystem
 */
UCLASS(MinimalAPI)
class UVoicevoxWebClientSubsystem final : public UVoicevoxEngineOssSubsystem 
{
	GENERATED_BODY()
protected:
	
	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------
	
public:

	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------
private:
	//--------------------------------
	// コンストラクタ
	//--------------------------------
	
	/**
	 * @brief コンストラクタ
	 */
	UVoicevoxWebClientSubsystem():UVoicevoxEngineOssSubsystem(
	{
		{VoicevoxWebApi::Audio_Query, TEXT("/audio_query")},
		{VoicevoxWebApi::Audio_Query_From_Preset, TEXT("/audio_query_from_preset")},
		{VoicevoxWebApi::Sing_Frame_Audio_Query, TEXT("/sing_frame_audio_query")},
		{VoicevoxWebApi::Accent_Phrases, TEXT("/accent_phrases")},
		{VoicevoxWebApi::Mora_Data, TEXT("/mora_data")},
		{VoicevoxWebApi::Mora_Length, TEXT("/mora_length")},
		{VoicevoxWebApi::Mora_Pitch, TEXT("/mora_pitch")},
		{VoicevoxWebApi::Sing_Frame_F0, TEXT("/sing_frame_f0")},
		{VoicevoxWebApi::Sing_Frame_Volume, TEXT("/sing_frame_volume")},
		{VoicevoxWebApi::Synthesis, TEXT("/synthesis")},
		{VoicevoxWebApi::Cancellable_Synthesis, TEXT("/cancellable_synthesis")},
		{VoicevoxWebApi::Multi_Synthesis, TEXT("/multi_synthesis")},
		{VoicevoxWebApi::Streaming_Synthesis, TEXT("/streaming_synthesis")},
		{VoicevoxWebApi::Frame_Synthesis, TEXT("/frame_synthesis")},
		{VoicevoxWebApi::Morphable_Targets, TEXT("/morphable_targets")},
		{VoicevoxWebApi::Synthesis_Morphing, TEXT("/synthesis_morphing")},
		{VoicevoxWebApi::Connect_Waves, TEXT("/connect_waves")},
		{VoicevoxWebApi::Validate_Kana, TEXT("/validate_kana")},
		{VoicevoxWebApi::Initialize_Speaker, TEXT("/initialize_speaker")},
		{VoicevoxWebApi::Is_Initialized_Speaker, TEXT("/is_initialized_speaker")},
		{VoicevoxWebApi::Supported_Devices, TEXT("/supported_devices")},
		{VoicevoxWebApi::Presets, TEXT("/presets")},
		{VoicevoxWebApi::Add_Preset, TEXT("/add_preset")},
		{VoicevoxWebApi::Update_Preset, TEXT("/update_preset")},
		{VoicevoxWebApi::Delete_Preset, TEXT("/delete_preset")},
		{VoicevoxWebApi::Speakers, TEXT("/speakers")},
		{VoicevoxWebApi::Speaker_Info, TEXT("/speaker_info")},
		{VoicevoxWebApi::Singers, TEXT("/singers")},
		{VoicevoxWebApi::Singer_Info, TEXT("/singer_info")},
		{VoicevoxWebApi::Version, TEXT("/version")},
		{VoicevoxWebApi::Core_Versions, TEXT("/core_versions")},
		{VoicevoxWebApi::Engine_Manifest, TEXT("/engine_manifest")},
		{VoicevoxWebApi::Get_Portal_Page, TEXT("/")},
		{VoicevoxWebApi::User_Dict, TEXT("/user_dict")},
		{VoicevoxWebApi::User_Dict_Word, TEXT("/user_dict_word")},
		{VoicevoxWebApi::User_Dict_Word_Put, TEXT("/user_dict_word/%s")},
		{VoicevoxWebApi::User_Dict_Word_Delete, TEXT("/user_dict_word/%s")},
		{VoicevoxWebApi::Import_User_Dict, TEXT("/import_user_dict")},
		{VoicevoxWebApi::Setting_Get, TEXT("/setting")},
		{VoicevoxWebApi::Setting_Post, TEXT("/setting")},
	}){}

public:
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
	// VOICEVOX CORE Property関連
	//--------------------------------
	
	/**
	 * @fn
	 *  VOICEVOX CORE名取得
	 * @brief VOICEVOX COREの名前取得
	 * @return VOICEVOX COREの名前取得
	 */
	static FString GetVoicevoxCoreName();
};
