using UnrealBuildTool;

public class VODKAPort : ModuleRules
{
    public VODKAPort(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core", "CoreUObject", "Engine", "InputCore",
            "EnhancedInput", "AIModule", "NavigationSystem",
            "UMG", "Slate", "SlateCore", "ProceduralMeshComponent", "Json"
        });
        PrivateDependencyModuleNames.AddRange(new string[] { });
    }
}