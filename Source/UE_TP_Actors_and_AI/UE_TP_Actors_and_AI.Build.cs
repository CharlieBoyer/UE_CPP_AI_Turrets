// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class UE_TP_Actors_and_AI : ModuleRules
{
	public UE_TP_Actors_and_AI(ReadOnlyTargetRules Target) : base(Target)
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
			"UE_TP_Actors_and_AI",
			"UE_TP_Actors_and_AI/Template/Variant_Horror",
			"UE_TP_Actors_and_AI/Template/Variant_Horror/UI",
			"UE_TP_Actors_and_AI/Template/Variant_Shooter",
			"UE_TP_Actors_and_AI/Template/Variant_Shooter/AI",
			"UE_TP_Actors_and_AI/Template/Variant_Shooter/UI",
			"UE_TP_Actors_and_AI/Template/Variant_Shooter/Weapons"
		});


		OptimizeCode = CodeOptimization.Never;

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
