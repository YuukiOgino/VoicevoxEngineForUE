// Copyright Yuuki Ogino. All Rights Reserved.

/**
 * @headerfile VoicevoxRegisteredUserDictWordFactory.h
 * @brief  Voicevox ユーザー辞書データアセットを生成するためのヘッダーファイル
 * @author Yuuki Ogino
 */
#pragma once

#include "CoreMinimal.h"
#include "VoicevoxRegisteredUserDict.h"
#include "Factories/Factory.h"
#include "VoicevoxRegisteredUserDictWordFactory.generated.h"

//------------------------------------------------------------------------
// class
//------------------------------------------------------------------------

/**
 * @class UVoicevoxRegisteredUserDictWordFactory
 * @brief 
 */
UCLASS()
class VOICEVOXUECOREEDITOR_API UVoicevoxRegisteredUserDictWordFactory : public UFactory
{
	GENERATED_BODY()
public:

	//----------------------------------------------------------------
	// Variable
	//----------------------------------------------------------------
	
	//! 保存用の一時データ。
	UPROPERTY()
	TObjectPtr<UVoicevoxRegisteredUserDict> EditRegisterUserDictWord = nullptr;

	//----------------------------------------------------------------
	// Function
	//----------------------------------------------------------------
	
	/**
	 * @brief コンストラクタ
	 */
	UVoicevoxRegisteredUserDictWordFactory();
	
protected:
	/**
	 * @brief FactoryCreateText override
	 */	
	virtual UObject* FactoryCreateText(UClass* InClass, UObject* InParent,
									   FName InName, EObjectFlags Flags,
									   UObject* Context, const TCHAR* Type, const TCHAR*& Buffer,
									   const TCHAR* BufferEnd, FFeedbackContext* Warn) override;	
};
