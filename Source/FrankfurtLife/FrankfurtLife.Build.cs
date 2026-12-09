using UnrealBuildTool;

public class FrankfurtLife : ModuleRules
{
    public FrankfurtLife(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput",
            "AIModule", "GameplayTasks", "NavigationSystem", "UMG", "Slate", "SlateCore"
        });
    }
}
