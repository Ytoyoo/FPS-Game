// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class eclipse_trunk : ModuleRules
{
	public eclipse_trunk(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] 
		{ 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore", 
			"HeadMountedDisplay",
			"SlateCore",
			"Slate",
			"UMG"
		});

		PublicIncludePaths.AddRange(new string[] 
		{ 
			"eclipse_trunk/Public/Data",
			"eclipse_trunk/Public/Structs/Inems"
		});
	}
}
