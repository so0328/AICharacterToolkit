// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class AICharacterToolkitEditor : ModuleRules
{
    public AICharacterToolkitEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        // 基本的な依存関係
        PublicDependencyModuleNames.AddRange(new string[] {
            "AICharacterToolkit",
            "BlueprintGraph",
            "Core",
            "CoreUObject",
            "Engine",
            "GraphEditor",
            "InputCore",
            "KismetCompiler",
            "UnrealEd",
            "AssetTools"
            
		});

        // エディタ拡張に必須のモジュール
        PrivateDependencyModuleNames.AddRange(new string[] {
            "UnrealEd",        // Editorのコア機能
			"Slate",           // UIフレームワーク
			"SlateCore",
            "EditorStyle",     // UE5標準のデザイン
			"ToolMenus",       // メニュー・ツールバー拡張
			"Blutility",       // Editor Utility Widget用
			"UMG",             // UI作成用
			"UMGEditor",
            "WorkspaceMenuStructure", // メニューの分類用
            "AIModule",
            "Kismet",
            "AICharacterToolkit",
            "InputCore",
            "LevelEditor",
            "Projects",
            "GameplayTags"
		});
    }
}
