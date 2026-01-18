// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FAICharacterToolkitEditorModule : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;

    // ボタンクリック時の処理
    void PluginButtonClicked();

private:
    // メニュー拡張の登録処理
    void RegisterMenus();

    TSharedPtr<class FUICommandList> PluginCommands;

    TSharedPtr<class FSlateStyleSet> StyleSet;
    void RegisterStyle();   // スタイル読み込み関数
    void UnregisterStyle(); // 後片付け関数
};