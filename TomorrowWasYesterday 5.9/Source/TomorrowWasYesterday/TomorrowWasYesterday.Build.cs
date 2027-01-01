using UnrealBuildTool;
public class TomorrowWasYesterday : ModuleRules
{
    public TomorrowWasYesterday(ReadOnlyTargetRules Target) : base(Target)
    {
        bUseUnity = false;
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new [] { "Core", "CoreUObject", "Engine", "InputCore", "UMG", "Slate", "SlateCore", "LevelSequence", "MovieScene", "Json", "JsonUtilities", "RenderCore", "RHI", "ApplicationCore", "DeveloperSettings", "ProceduralMeshComponent" });
    }
}
