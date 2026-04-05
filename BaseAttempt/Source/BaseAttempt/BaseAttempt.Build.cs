// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class BaseAttempt : ModuleRules
{
	public BaseAttempt(ReadOnlyTargetRules Target) : base(Target)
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
			"BaseAttempt",
			"BaseAttempt/Variant_Platforming",
			"BaseAttempt/Variant_Platforming/Animation",
			"BaseAttempt/Variant_Combat",
			"BaseAttempt/Variant_Combat/AI",
			"BaseAttempt/Variant_Combat/Animation",
			"BaseAttempt/Variant_Combat/Gameplay",
			"BaseAttempt/Variant_Combat/Interfaces",
			"BaseAttempt/Variant_Combat/UI",
			"BaseAttempt/Variant_SideScrolling",
			"BaseAttempt/Variant_SideScrolling/AI",
			"BaseAttempt/Variant_SideScrolling/Gameplay",
			"BaseAttempt/Variant_SideScrolling/Interfaces",
			"BaseAttempt/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
