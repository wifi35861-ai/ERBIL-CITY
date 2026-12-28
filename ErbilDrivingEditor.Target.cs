using UnrealBuildTool;

public class ErbilDrivingEditorTarget : TargetRules
{
    public ErbilDrivingEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("ErbilDriving");
    }
}
