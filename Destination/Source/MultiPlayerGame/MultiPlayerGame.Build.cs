// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class MultiPlayerGame : ModuleRules
{
	public MultiPlayerGame(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] 
		{ 
			"Core", "CoreUObject", "Engine", "AIModule", "NavigationSystem", "InputCore", "EnhancedInput", "GameplayAbilities", "GameplayTasks", "GameplayTags",
			"NetCore", "Niagara", "Slate", "SlateCore", "OnlineSubsystem" ,"OnlineSubsystemSteam", "OnlineSubsystemUtils"
        });
	}
}
