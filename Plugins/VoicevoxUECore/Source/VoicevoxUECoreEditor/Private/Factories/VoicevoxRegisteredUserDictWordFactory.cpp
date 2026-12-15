// Fill out your copyright notice in the Description page of Project Settings.


#include "Factories/VoicevoxRegisteredUserDictWordFactory.h"
#include "Utilities/VoicevoxJsonObjectConverter.h"

//----------------------------------------------------------------
// Function
//----------------------------------------------------------------
	
/**
 * @brief コンストラクタ
 */
UVoicevoxRegisteredUserDictWordFactory::UVoicevoxRegisteredUserDictWordFactory()
{
	bCreateNew = false;
	SupportedClass = UVoicevoxRegisteredUserDict::StaticClass();
	bEditorImport = true;
	bText = true;
	Formats.Add(TEXT("json; egisteredUserDictWord"));
}

/**
 * @brief FactoryCreateText override
 */	
UObject* UVoicevoxRegisteredUserDictWordFactory::FactoryCreateText(UClass* InClass, UObject* InParent,
								   FName InName, EObjectFlags Flags,
								   UObject* Context, const TCHAR* Type, const TCHAR*& Buffer,
								   const TCHAR* BufferEnd, FFeedbackContext* Warn) 
{
	const TMap<FGuid, FVoicevoxRegisteredUserDictWord> RegisteredUserDictWordMap = FVoicevoxJsonObjectConverter::JsonObjectConverterToRegisteredUserDictWord(Buffer);
 
	UVoicevoxRegisteredUserDict* NewRegisteredUserDictWordAsset = NewObject<UVoicevoxRegisteredUserDict>(InParent, InClass, InName, Flags);
	NewRegisteredUserDictWordAsset->RegisteredUserDictWordList = RegisteredUserDictWordMap;
	return NewRegisteredUserDictWordAsset;
}