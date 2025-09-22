// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class MyProject5 : ModuleRules
{
	public MyProject5(ReadOnlyTargetRules Target) : base(Target)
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
			"MyProject5",
			"MyProject5/Variant_Platforming",
			"MyProject5/Variant_Platforming/Animation",
			"MyProject5/Variant_Combat",
			"MyProject5/Variant_Combat/AI",
			"MyProject5/Variant_Combat/Animation",
			"MyProject5/Variant_Combat/Gameplay",
			"MyProject5/Variant_Combat/Interfaces",
			"MyProject5/Variant_Combat/UI",
			"MyProject5/Variant_SideScrolling",
			"MyProject5/Variant_SideScrolling/AI",
			"MyProject5/Variant_SideScrolling/Gameplay",
			"MyProject5/Variant_SideScrolling/Interfaces",
			"MyProject5/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
