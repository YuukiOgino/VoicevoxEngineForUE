// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxWebClientSubsystem.h
 * @brief VOICEVOXのWeb Client Subsystemヘッダーファイル
 * @author Yuuki Ogino
 */
#pragma once

#include "Subsystems/VoicevoxEngineOssSubsystem.h"
#include "Subsystems/VoicevoxHttpApiSubsystem.h"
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
	
	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------
	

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
		{EVoicevoxHttpApi::Audio_Query, TEXT("/audio_query")},
		{EVoicevoxHttpApi::Audio_Query_From_Preset, TEXT("/audio_query_from_preset")},
		{EVoicevoxHttpApi::Sing_Frame_Audio_Query, TEXT("/sing_frame_audio_query")},
		{EVoicevoxHttpApi::Accent_Phrases, TEXT("/accent_phrases")},
		{EVoicevoxHttpApi::Mora_Data, TEXT("/mora_data")},
		{EVoicevoxHttpApi::Mora_Length, TEXT("/mora_length")},
		{EVoicevoxHttpApi::Mora_Pitch, TEXT("/mora_pitch")},
		{EVoicevoxHttpApi::Sing_Frame_F0, TEXT("/sing_frame_f0")},
		{EVoicevoxHttpApi::Sing_Frame_Volume, TEXT("/sing_frame_volume")},
		{EVoicevoxHttpApi::Synthesis, TEXT("/synthesis")},
		{EVoicevoxHttpApi::Cancellable_Synthesis, TEXT("/cancellable_synthesis")},
		{EVoicevoxHttpApi::Multi_Synthesis, TEXT("/multi_synthesis")},
		{EVoicevoxHttpApi::Streaming_Synthesis, TEXT("/streaming_synthesis")},
		{EVoicevoxHttpApi::Frame_Synthesis, TEXT("/frame_synthesis")},
		{EVoicevoxHttpApi::Morphable_Targets, TEXT("/morphable_targets")},
		{EVoicevoxHttpApi::Synthesis_Morphing, TEXT("/synthesis_morphing")},
		{EVoicevoxHttpApi::Connect_Waves, TEXT("/connect_waves")},
		{EVoicevoxHttpApi::Validate_Kana, TEXT("/validate_kana")},
		{EVoicevoxHttpApi::Initialize_Speaker, TEXT("/initialize_speaker")},
		{EVoicevoxHttpApi::Is_Initialized_Speaker, TEXT("/is_initialized_speaker")},
		{EVoicevoxHttpApi::Supported_Devices, TEXT("/supported_devices")},
		{EVoicevoxHttpApi::Presets, TEXT("/presets")},
		{EVoicevoxHttpApi::Add_Preset, TEXT("/add_preset")},
		{EVoicevoxHttpApi::Update_Preset, TEXT("/update_preset")},
		{EVoicevoxHttpApi::Delete_Preset, TEXT("/delete_preset")},
		{EVoicevoxHttpApi::Speakers, TEXT("/speakers")},
		{EVoicevoxHttpApi::Speaker_Info, TEXT("/speaker_info")},
		{EVoicevoxHttpApi::Singers, TEXT("/singers")},
		{EVoicevoxHttpApi::Singer_Info, TEXT("/singer_info")},
		{EVoicevoxHttpApi::Version, TEXT("/version")},
		{EVoicevoxHttpApi::Core_Versions, TEXT("/core_versions")},
		{EVoicevoxHttpApi::Engine_Manifest, TEXT("/engine_manifest")},
		{EVoicevoxHttpApi::Get_Portal_Page, TEXT("/")},
		{EVoicevoxHttpApi::User_Dict, TEXT("/user_dict")},
		{EVoicevoxHttpApi::User_Dict_Word, TEXT("/user_dict_word")},
		{EVoicevoxHttpApi::User_Dict_Word_Put, TEXT("/user_dict_word/")},
		{EVoicevoxHttpApi::User_Dict_Word_Delete, TEXT("/user_dict_word/")},
		{EVoicevoxHttpApi::Import_User_Dict, TEXT("/import_user_dict")},
		{EVoicevoxHttpApi::Setting_Get, TEXT("/setting")},
		{EVoicevoxHttpApi::Setting_Post, TEXT("/setting")},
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
	// VOICEVOX Engine Property関連
	//--------------------------------
	
	/**
	 * @brief VOICEVOX Engineの名前取得
	 * @return VOICEVOX Engineの名前取得
	 */
	VOICEVOXWEBCLIENT_API virtual FString GetVoicevoxEngineName() override;
};
