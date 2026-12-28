
using UnrealBuildTool;

public class ErbilDriving : ModuleRules
{
    public ErbilDriving(ReadOnlyTargetRules Target)
        : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core",
                "CoreUObject",
                "Engine",
                "InputCore",
                "EnhancedInput",
                "ChaosVehicles",
                "PhysicsCore"
            }
        );
    }
}
