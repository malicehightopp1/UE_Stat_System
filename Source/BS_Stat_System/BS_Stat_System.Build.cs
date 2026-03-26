// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class BS_Stat_System : ModuleRules
{
	public BS_Stat_System(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"BS_Stat_System",
			"BS_Stat_System/Variant_Platforming",
			"BS_Stat_System/Variant_Platforming/Animation",
			"BS_Stat_System/Variant_Combat",
			"BS_Stat_System/Variant_Combat/AI",
			"BS_Stat_System/Variant_Combat/Animation",
			"BS_Stat_System/Variant_Combat/Gameplay",
			"BS_Stat_System/Variant_Combat/Interfaces",
			"BS_Stat_System/Variant_Combat/UI",
			"BS_Stat_System/Variant_SideScrolling",
			"BS_Stat_System/Variant_SideScrolling/AI",
			"BS_Stat_System/Variant_SideScrolling/Gameplay",
			"BS_Stat_System/Variant_SideScrolling/Interfaces",
			"BS_Stat_System/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
