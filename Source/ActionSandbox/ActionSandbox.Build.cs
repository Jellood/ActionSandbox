// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ActionSandbox : ModuleRules
{
	public ActionSandbox(ReadOnlyTargetRules Target) : base(Target)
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
			"ActionSandbox",
			"ActionSandbox/Variant_Platforming",
			"ActionSandbox/Variant_Platforming/Animation",
			"ActionSandbox/Variant_Combat",
			"ActionSandbox/Variant_Combat/AI",
			"ActionSandbox/Variant_Combat/Animation",
			"ActionSandbox/Variant_Combat/Gameplay",
			"ActionSandbox/Variant_Combat/Interfaces",
			"ActionSandbox/Variant_Combat/UI",
			"ActionSandbox/Variant_SideScrolling",
			"ActionSandbox/Variant_SideScrolling/AI",
			"ActionSandbox/Variant_SideScrolling/Gameplay",
			"ActionSandbox/Variant_SideScrolling/Interfaces",
			"ActionSandbox/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
