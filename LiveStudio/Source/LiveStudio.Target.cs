using UnrealBuildTool;
public class LiveStudioTarget : TargetRules
{
    public LiveStudioTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("LiveStudio");
    }
}
