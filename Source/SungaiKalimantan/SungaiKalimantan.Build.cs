using UnrealBuildTool;

public class SungaiKalimantan : ModuleRules
{
    public SungaiKalimantan(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core", "CoreUObject", "Engine", "InputCore",
            "EnhancedInput", "UMG", "Slate", "SlateCore",
            "Niagara", "Water", "Landscape", "PCG", "ProceduralMeshComponent",
            "Json"
        });
    }
}
