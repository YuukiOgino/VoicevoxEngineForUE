// Copyright Yuuki Ogino. All Rights Reserved.

using UnrealBuildTool;

public class VoicevoxWebClient : ModuleRules
{
	public VoicevoxWebClient(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		CppStandard = CppStandardVersion.Latest;
		
		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"Engine", 
				"VoicevoxUECore"
			}
		);
			
		
		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"Projects",
				"CoreUObject",
				"VoicevoxUECore"
			}
		);
		
		PrivateDefinitions.Add($"VOICEVOX_ENGINE_NAME=\"VOICEVOX ENGINE\"");
	}
}
