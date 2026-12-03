// Source/AICharacterToolkit/AICharacterToolkit.Build.cs
using UnrealBuildTool;

public class AICharacterToolkit : ModuleRules
{
    public AICharacterToolkit(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core", 
            "CoreUObject", 
            "Engine", 
            "InputCore", 
            "AIModule", 
            "GameplayTags", 
            "GameplayTasks",
            "Json",
            "JsonUtilities",
            "NavigationSystem",
            "DeveloperSettings",
            "UMG",
            "Slate",
            "SlateCore"
        });
    }
}
