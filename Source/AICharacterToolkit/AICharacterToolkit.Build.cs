// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class AICharacterToolkit : ModuleRules
{
	public AICharacterToolkit(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });
	}
}
