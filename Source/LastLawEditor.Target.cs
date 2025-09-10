// Copyright Pablo Exposito Palomo.

using UnrealBuildTool;
using System.Collections.Generic;

public class LastLawEditorTarget : TargetRules
{
    public LastLawEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V4;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_3;
        ExtraModuleNames.Add("LastLaw");
    }
}