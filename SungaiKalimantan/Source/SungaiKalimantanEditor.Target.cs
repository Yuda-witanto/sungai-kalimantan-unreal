using UnrealBuildTool;
using System.Collections.Generic;

public class SungaiKalimantanEditorTarget : TargetRules
{
    public SungaiKalimantanEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("SungaiKalimantan");
    }
}
