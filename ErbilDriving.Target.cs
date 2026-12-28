using UnrealBuildTool;

public class ErbilDrivingTarget : TargetRules
{
    public ErbilDrivingTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("ErbilDriving");
    }
}
