// Copyright Pablo Exposito Palomo.

using UnrealBuildTool;
using System.Collections.Generic;

public class LastLawTarget : TargetRules
{
    public LastLawTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V4;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_3;
        ExtraModuleNames.Add("LastLaw");
    }
}