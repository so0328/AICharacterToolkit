#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FAICharacterToolkitEditorModule : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;

    void PluginButtonClicked();

private:
    void RegisterMenus();
    void RegisterStyle();
    void UnregisterStyle();

    TSharedPtr<class FUICommandList> PluginCommands;
    TSharedPtr<class FSlateStyleSet> StyleSet;
};