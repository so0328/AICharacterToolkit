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

        // 値が更新された場合にUIへ通知
        OnFactMatrixUpdated.Broadcast();
    }
}

bool UCUBEHexNavigatorSubsystem::FindNearestHexWithoutFact(FVector StartLocation, FName AvoidFactTag, int32 MaxSearchStep, FVector& OutTargetLocation)
{
    FCUBEHexIndex StartHex = UCUBEHexUtility::WorldToHex(StartLocation, GlobalHexSize);

    TArray<FCUBEHexIndex> Queue;
    TSet<FCUBEHexIndex> VisitedIndices;

    Queue.Add(StartHex);
    VisitedIndices.Add(StartHex);

    int32 CurrentDepth = 0;
    
    while (Queue.Num() > 0 && CurrentDepth <= MaxSearchStep)
    {
        int32 LevelSize = Queue.Num();

        for (int32 i = 0; i < LevelSize; ++i)
        {
            FCUBEHexIndex CurrentHex = Queue[0];
            Queue.RemoveAt(0);

            bool bHasFact = false;
            if (const TMap<FName, float>* HexFacts = FactMatrix.Find(CurrentHex))
            {
                if (HexFacts->Contains(AvoidFactTag))
                {
                    bHasFact = true;
                }
            }

            if (!bHasFact)
            {
                OutTargetLocation = UCUBEHexUtility::HexToWorld(CurrentHex, GlobalHexSize, StartLocation.Z);
                return true;
            }

            // 周囲6マスを次の距離の検索候補としてキューに追加
            TArray<FCUBEHexIndex> Neighbors = UCUBEHexUtility::GetNeighbors(CurrentHex);
            for (const FCUBEHexIndex& Neighbor : Neighbors)
            {
                if (!VisitedIndices.Contains(Neighbor))
                {
                    VisitedIndices.Add(Neighbor);
                    Queue.Add(Neighbor);
                }
            }
        }

        CurrentDepth++;
    }

    return false;
}

TArray<FCUBEHexCellData> UCUBEHexNavigatorSubsystem::GetAllActiveFactCells() const
{
    TArray<FCUBEHexCellData> Result;
    Result.Reserve(FactMatrix.Num());

    for (const auto& Pair : FactMatrix)
    {
        FCUBEHexCellData CellData;
        CellData.CenterLocation = UCUBEHexUtility::HexToWorld(Pair.Key, GlobalHexSize);
        CellData.PresentFacts = Pair.Value;
        CellData.NavScore = 0.0f;
        Result.Add(CellData);
    }

    return Result;
}

TArray<FCUBEHexIndex> UCUBEHexNavigatorSubsystem::ScanNavigableHexGrid(FVector CenterLocation, int32 RadiusInHex) const
{
    TArray<FCUBEHexIndex> ValidHexes;
    UWorld* World = GetWorld();
    if (!World) return ValidHexes;

    FCUBEHexIndex CenterIndex = UCUBEHexUtility::WorldToHex(CenterLocation, GlobalHexSize);

    for (int32 q = -RadiusInHex; q <= RadiusInHex; q++)
    {
        int32 r1 = FMath::Max(-RadiusInHex, -q - RadiusInHex);
        int32 r2 = FMath::Min(RadiusInHex, -q + RadiusInHex);

        for (int32 r = r1; r <= r2; r++)
        {
            FCUBEHexIndex CurrentIndex(CenterIndex.Q + q, CenterIndex.R + r);
            FVector HexCenter = UCUBEHexUtility::HexToWorld(CurrentIndex, GlobalHexSize, CenterLocation.Z);

            FHitResult GroundHit;
            FVector TraceStart = HexCenter + FVector(0, 0, 500.0f);
            FVector TraceEnd = HexCenter - FVector(0, 0, 1000.0f);

            // 地面が存在すればリストに追加
            if (World->LineTraceSingleByChannel(GroundHit, TraceStart, TraceEnd, ECC_Visibility))
            {
                ValidHexes.Add(CurrentIndex);
            }
        }
    }

    return ValidHexes;
}