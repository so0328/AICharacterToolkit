#include "AICharacterToolkitEditor.h"
#include "LevelEditor.h"
#include "Framework/MultiBox/MultiBoxBuilder.h"
#include "Interfaces/IPluginManager.h"
#include "Styling/AppStyle.h"
#include "Misc/MessageDialog.h"
#include "EditorUtilitySubsystem.h"
#include "EditorUtilityWidgetBlueprint.h"
#include "Styling/SlateStyle.h"
#include "Styling/SlateStyleRegistry.h"

#define LOCTEXT_NAMESPACE "FAICharacterToolkitEditorModule"

void FAICharacterToolkitEditorModule::StartupModule()
{
    RegisterStyle();
    PluginCommands = MakeShareable(new FUICommandList);
    RegisterMenus();
}

void FAICharacterToolkitEditorModule::ShutdownModule()
{
    UnregisterStyle();
}

/* * ---------------------------------------------------------
 * Slate Style (Icon) Registration
 * ---------------------------------------------------------
 */
void FAICharacterToolkitEditorModule::RegisterStyle()
{
    const FName StyleSetName = FName("AICharacterToolkitStyle");
    StyleSet = MakeShareable(new FSlateStyleSet(StyleSetName));

    const FString ResourcesPath = FPaths::ProjectDir() / TEXT("Resources");
    StyleSet->SetContentRoot(ResourcesPath);

    StyleSet->Set("AICharacterToolkit.Icon", new FSlateImageBrush(
        StyleSet->RootToContentDir(TEXT("Icon_CUBE.png")),
        FVector2D(40.0f, 40.0f)
    ));

    FSlateStyleRegistry::RegisterSlateStyle(*StyleSet);
}

void FAICharacterToolkitEditorModule::UnregisterStyle()
{
    if (StyleSet.IsValid())
    {
        FSlateStyleRegistry::UnRegisterSlateStyle(*StyleSet);
        StyleSet.Reset();
    }
}

/* * ---------------------------------------------------------
 * Menu & Toolbar Registration
 * ---------------------------------------------------------
 */
void FAICharacterToolkitEditorModule::RegisterMenus()
{
    FLevelEditorModule& LevelEditorModule = FModuleManager::LoadModuleChecked<FLevelEditorModule>("LevelEditor");
    TSharedPtr<FExtender> ToolbarExtender = MakeShareable(new FExtender);

    ToolbarExtender->AddToolBarExtension(
        "Content",
        EExtensionHook::After,
        PluginCommands,
        FToolBarExtensionDelegate::CreateLambda([this](FToolBarBuilder& Builder)
            {
                Builder.AddToolBarButton(
                    FExecuteAction::CreateRaw(this, &FAICharacterToolkitEditorModule::PluginButtonClicked),
                    NAME_None,
                    LOCTEXT("AICharacterTool_Label", "C.U.B.E."),
                    LOCTEXT("AICharacterTool_ToolTip", "Character Utility-Based Engine"),
                    FSlateIcon(FName("AICharacterToolkitStyle"), "AICharacterToolkit.Icon")
                );
            })
    );

    LevelEditorModule.GetToolBarExtensibilityManager()->AddExtender(ToolbarExtender);
}

/* * ---------------------------------------------------------
 * UI Widget Launch
 * ---------------------------------------------------------
 */
void FAICharacterToolkitEditorModule::PluginButtonClicked()
{
    const FString WidgetPath = TEXT("/Game/EditorUI/EUW_CUBE_AICharacterCreator.EUW_CUBE_AICharacterCreator");

    if (UObject* LoadedAsset = LoadObject<UObject>(nullptr, *WidgetPath))
    {
        if (UEditorUtilityWidgetBlueprint* EditorWidget = Cast<UEditorUtilityWidgetBlueprint>(LoadedAsset))
        {
            if (UEditorUtilitySubsystem* EditorUtilitySubsystem = GEditor->GetEditorSubsystem<UEditorUtilitySubsystem>())
            {
                EditorUtilitySubsystem->SpawnAndRegisterTab(EditorWidget);
                return;
            }
        }
    }

    UE_LOG(LogTemp, Error, TEXT("Failed to load Editor Utility Widget at %s"), *WidgetPath);
    FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(TEXT("Error: Could not find EUW asset for C.U.B.E.!")));
}

#undef LOCTEXT_NAMESPACE
IMPLEMENT_MODULE(FAICharacterToolkitEditorModule, AICharacterToolkitEditor)