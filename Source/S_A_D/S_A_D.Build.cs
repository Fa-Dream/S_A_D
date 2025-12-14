// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class S_A_D : ModuleRules
{
	public S_A_D(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput",
			"GameplayAbilities", "GameplayTasks", "GameplayTags"
		});
	}
}
