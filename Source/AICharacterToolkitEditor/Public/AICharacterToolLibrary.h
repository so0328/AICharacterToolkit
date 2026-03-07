#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GameplayTagContainer.h"
#include "PROWeaponDataAsset.h"
#include "AICharacterToolLibrary.generated.h"

// 前方宣言
class APROCharacter;
class UAIBodyTypeDataAsset;
class UActionCard;

UCLASS()
class AICHARACTERTOOLKITEDITOR_API UAICharacterToolLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    /**
     * UIからの情報を受け取って「PROCharacter」ベースのAIキャラクターBPを生成する
     */
    UFUNCTION(BlueprintCallable, Category = "AI Tool")
        static void CreateAICharacter(
            FString CharacterName,
            FString MeshPath,
            FString BodyTypePath,
            FString BTPath,
            UPROWeaponDataAsset* WeaponData,
            const TArray<UActionCard*>& ActionCards
        );

    /**
    * ActionCardアセットを取得する
    */
    UFUNCTION(BlueprintCallable, Category = "AI Tool")
        static TArray<UActionCard*> GetAllActionCards();

private:
    // --- ヘルパー関数 ---

    /** PROCharacterを親とするBPアセットを作成 */
    static UBlueprint* CreateBlueprintAsset(FString SavePath, FString AssetName, UClass* ParentClass);

    /** メッシュを設定 */
    static void ApplyMeshToCharacter(UBlueprint* TargetBP, FString MeshPath);

    /** 体格データアセットを適用 */
    static void ApplyBodyTypeToCharacter(UBlueprint* TargetBP, FString BodyTypePath);

    /** AIロジック（PROAIController, AIBehavior）を設定 */
    static void ApplyAILogicToCharacter(UBlueprint* TargetBP, FString BTPath);

    /** 装備を設定*/
    static void ApplyWeaponToCharacter(UBlueprint* TargetBP, UPROWeaponDataAsset* WeaponData);

    /** アクションカードを設定 */
    static void ApplyActionCardsToCharacter(UBlueprint* TargetBP, const TArray<UActionCard*>& ActionCards);
};

// 武器データの定義
USTRUCT(BlueprintType)
struct FAIWeaponData : public FTableRowBase
{
    GENERATED_BODY()

public:
    // 武器のメッシュ（実際の3Dモデル）
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Data")
        UPROWeaponDataAsset* WeaponData;
};