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
    // アイコンを読み込む
    RegisterStyle();

    // コマンドリストの入れ物を作っておく
    PluginCommands = MakeShareable(new FUICommandList);

    // メニュー（ツールバー）への登録を実行
    RegisterMenus();
}

void FAICharacterToolkitEditorModule::ShutdownModule()
{
    // 後片付け
    UnregisterStyle();
}

void FAICharacterToolkitEditorModule::RegisterStyle()
{
    // 1. スタイルセットの名前を決める
    const FName StyleSetName = FName("AICharacterToolkitStyle");

    // 2. 作成
    StyleSet = MakeShareable(new FSlateStyleSet(StyleSetName));

    // 3. 画像がある場所（Resourcesフォルダ）を指定
    // FPaths::ProjectDir() はプロジェクトのルートフォルダを指します
    FString ResourcesPath = FPaths::ProjectDir() / TEXT("Resources");
    StyleSet->SetContentRoot(ResourcesPath);

    // 4. アイコンを登録！
    // "MyIcon" というIDで、Icon_AI.png (40x40px) を登録します
    StyleSet->Set("AICharacterToolkit.Icon", new FSlateImageBrush(
        StyleSet->RootToContentDir(TEXT("Icon_AI.png")),
        FVector2D(40.0f, 40.0f)
    ));

    // 5. エンジンに登録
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

void FAICharacterToolkitEditorModule::RegisterMenus()
{
    // LevelEditorモジュールを取得
    FLevelEditorModule& LevelEditorModule = FModuleManager::LoadModuleChecked<FLevelEditorModule>("LevelEditor");

    // ツールバーを拡張するための定義を作成
    TSharedPtr<FExtender> ToolbarExtender = MakeShareable(new FExtender);

    // "Settings" セクションの隣あたりに追加設定
    ToolbarExtender->AddToolBarExtension(
        "Content", // 追加する場所
        EExtensionHook::After,
        PluginCommands,
        FToolBarExtensionDelegate::CreateLambda([this](FToolBarBuilder& Builder)
            {

                Builder.AddToolBarButton(
                    FExecuteAction::CreateRaw(this, &FAICharacterToolkitEditorModule::PluginButtonClicked), // クリック時の関数
                    NAME_None,
                    LOCTEXT("AICharacterTool_Label", "AI Tool"), // ボタン名
                    LOCTEXT("AICharacterTool_ToolTip", "Character Utility-Besed Engine"), // ツールチップ
                    FSlateIcon(FName("AICharacterToolkitStyle"), "AICharacterToolkit.Icon") // アイコン
                );
            })
    );

    // エディタに拡張を適用
    LevelEditorModule.GetToolBarExtensibilityManager()->AddExtender(ToolbarExtender);
}

void FAICharacterToolkitEditorModule::PluginButtonClicked()
{
    // 1. 起動したいウィジェットのパスを指定
    // 形式: "/Game/フォルダ名/ファイル名.ファイル名"
    const FString WidgetPath = TEXT("/Game/EditorUI/EUW_AICharacterCreator.EUW_AICharacterCreator");

    // 2. アセットをロードする
    UObject* LoadedAsset = LoadObject<UObject>(nullptr, *WidgetPath);

    // 3. EUWとして有効かチェックして起動
    if (UEditorUtilityWidgetBlueprint* EditorWidget = Cast<UEditorUtilityWidgetBlueprint>(LoadedAsset))
    {
        UEditorUtilitySubsystem* EditorUtilitySubsystem = GEditor->GetEditorSubsystem<UEditorUtilitySubsystem>();
        if (EditorUtilitySubsystem)
        {
            // タブとしてウィンドウを開く（既に開いていれば前面に出す）
            EditorUtilitySubsystem->SpawnAndRegisterTab(EditorWidget);
        }
    }
    else
    {
        // 見つからなかった場合のエラー表示
        UE_LOG(LogTemp, Error, TEXT("Failed to load Editor Utility Widget at %s"), *WidgetPath);
        FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(TEXT("Error: Could not find EUW asset. Check the path in C++!")));
    }
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FAICharacterToolkitEditorModule, AICharacterToolkitEditor)