#include "CUBEHexNavigatorSubsystem.h"
#include "CUBECharacter.h"
#include "CUBECharacterData.h"
#include "CUBEHexUtility.h"
#include "GameplayTagContainer.h"

void UCUBEHexNavigatorSubsystem::RequestNavigationUpdate(ACUBECharacter* RequestingCharacter, FVector TargetLocation)
{
    if (!RequestingCharacter || !RequestingCharacter->CharacterData) return;

    // 現在の番地の周囲6マスのインデックスを取得
    TArray<FCUBEHexIndex> Neighbors = UCUBEHexUtility::GetNeighbors(RequestingCharacter->CurrentHexIndex);

    TArray<FCUBEHexCellData> NewOptions;
    NewOptions.Reserve(6);

    static const FGameplayTag MeaningDanger = FGameplayTag::RequestGameplayTag(FName("Meaning.Danger"));

    for (const FCUBEHexIndex& NeighborIndex : Neighbors)
    {
        FCUBEHexCellData CellData;
        CellData.CenterLocation = UCUBEHexUtility::HexToWorld(NeighborIndex, GlobalHexSize, RequestingCharacter->GetActorLocation().Z);

        // 距離計算
        float DistanceToTarget = FVector::Dist(CellData.CenterLocation, TargetLocation);
        CellData.NavScore = FMath::Max(0.0f, 10000.0f - DistanceToTarget);

        if (FactMatrix.Contains(NeighborIndex))
        {
            CellData.PresentFacts = FactMatrix[NeighborIndex];
        }

        NewOptions.Add(CellData);
    }
    NewOptions.Sort([](const FCUBEHexCellData& A, const FCUBEHexCellData& B) {
        return A.NavScore > B.NavScore;
    });

    RequestingCharacter->HexOptions = NewOptions;
}

void UCUBEHexNavigatorSubsystem::AddFactToHex(FCUBEHexIndex TargetHex, FName FactTag, float Intensity)
{
    // マップからそのマスの情報を取得（なければ作成）
    TMap<FName, float>& CellFacts = FactMatrix.FindOrAdd(TargetHex);

    float* ExistingIntensity = CellFacts.Find(FactTag);
    if (!ExistingIntensity || *ExistingIntensity < Intensity)
    {
        CellFacts.Add(FactTag, Intensity);
    }
}