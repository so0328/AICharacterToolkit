// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class AICharacterToolkitEditor : ModuleRules
{
    public AICharacterToolkitEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        // 基本的な依存関係
        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "AICharacterToolkit" // Runtimeモジュールのデータ型を参照できるようにする
		});

        // エディタ拡張に必須のモジュール
        PrivateDependencyModuleNames.AddRange(new string[] {
            "UnrealEd",        // Editorのコア機能
			"Slate",           // UIフレームワーク
			"SlateCore",
            "EditorStyle",     // UE5標準のデザイン（アイコン等）
			"ToolMenus",       // メニュー・ツールバー拡張 (UE5.3の要)
			"Blutility",       // Editor Utility Widget用
			"UMG",             // UI作成用
			"UMGEditor",
            "WorkspaceMenuStructure", // メニューの分類用
            "AIModule",
            "Kismet"
		});
    }
}
