// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Udemy1Test : ModuleRules
{
	public Udemy1Test(ReadOnlyTargetRules Target) : base(Target)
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
			"Udemy1Test",
			"Udemy1Test/Variant_Horror",
			"Udemy1Test/Variant_Horror/UI",
			"Udemy1Test/Variant_Shooter",
			"Udemy1Test/Variant_Shooter/AI",
			"Udemy1Test/Variant_Shooter/UI",
			"Udemy1Test/Variant_Shooter/Weapons"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
