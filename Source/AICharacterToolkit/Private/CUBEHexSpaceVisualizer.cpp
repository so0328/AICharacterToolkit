#include "CUBEHexSpaceVisualizer.h"
#include "CUBEHexNavigatorSubsystem.h"
#include "CUBEHexUtility.h"
#include "DrawDebugHelpers.h"

ACUBEHexSpaceVisualizer::ACUBEHexSpaceVisualizer()
{
    PrimaryActorTick.bCanEverTick = true;
}

void ACUBEHexSpaceVisualizer::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bActive) return;

    UWorld* World = GetWorld();
    if (!World) return;

    UCUBEHexNavigatorSubsystem* NavSubsystem = World->GetSubsystem<UCUBEHexNavigatorSubsystem>();
    if (!NavSubsystem) return;

    float HexSize = NavSubsystem->GlobalHexSize;
    if (HexSize <= 0.0f) return;

    FVector CenterLocation = GetActorLocation();
    FCUBEHexIndex CenterIndex = UCUBEHexUtility::WorldToHex(CenterLocation, HexSize);

    int32 RadiusInHex = FMath::CeilToInt(VisualizeRadius / HexSize);

    for (int32 q = -RadiusInHex; q <= RadiusInHex; q++)
    {
        int32 r1 = FMath::Max(-RadiusInHex, -q - RadiusInHex);
        int32 r2 = FMath::Min(RadiusInHex, -q + RadiusInHex);

        for (int32 r = r1; r <= r2; r++)
        {
            FCUBEHexIndex CurrentIndex(CenterIndex.Q + q, CenterIndex.R + r);
            FVector HexCenter = UCUBEHexUtility::HexToWorld(CurrentIndex, HexSize, CenterLocation.Z);

            FHitResult GroundHit;
            FVector TraceStart = HexCenter + FVector(0, 0, 500.0f);
            FVector TraceEnd = HexCenter - FVector(0, 0, 1000.0f);
            if (World->LineTraceSingleByChannel(GroundHit, TraceStart, TraceEnd, ECC_Visibility))
            {
                HexCenter.Z = GroundHit.ImpactPoint.Z + 2.0f;
            }

            if (FVector::Dist2D(CenterLocation, HexCenter) > VisualizeRadius) continue;

            bool bHasFact = false;
            float MaxIntensity = 0.0f;
            FVector MixedColorVec(0.0f, 0.0f, 0.0f);
            float TotalIntensity = 0.0f;

            if (NavSubsystem->FactMatrix.Contains(CurrentIndex))
            {
                const TMap<FName, float>& PresentFacts = NavSubsystem->FactMatrix[CurrentIndex];
                bHasFact = PresentFacts.Num() > 0;

                for (const auto& FactPair : PresentFacts)
                {
                    FName FactName = FactPair.Key;
                    float FactIntensity = FactPair.Value;
                    FString FactString = FactName.ToString();
                    bool bColorFound = true;

                    for (const auto& ColorPair : FactColorMap)
                    {
                        FString BaseTagString = ColorPair.Key.ToString();

                        // タグが完全一致，または階層の子である場合
                        if (FactString == BaseTagString || FactString.StartsWith(BaseTagString + TEXT(".")))
                        {
                            MixedColorVec += FVector(ColorPair.Value.R, ColorPair.Value.G, ColorPair.Value.B) * FactIntensity;
                            TotalIntensity += FactIntensity;
                            MaxIntensity = FMath::Max(MaxIntensity, FactIntensity);
                            bColorFound = true;
                            break;
                        }
                    }

                    if (!bColorFound)
                    {
                        MixedColorVec += FVector(DefaultFactColor.R, DefaultFactColor.G, DefaultFactColor.B) * FactIntensity;
                        TotalIntensity += FactIntensity;
                        MaxIntensity = FMath::Max(MaxIntensity, FactIntensity);
                    }
                }
            }

            if (!bHasFact && !bShowEmptyCells) continue;

            FColor DrawColor = EmptyCellColor;
            float LineThickness = 2.0f;

            if (bHasFact && TotalIntensity > 0.0f)
            {
                MixedColorVec /= TotalIntensity;

                float Alpha = FMath::Clamp(MaxIntensity / 100.0f, 0.0f, 1.0f);

                DrawColor.R = FMath::Lerp((float)EmptyCellColor.R, MixedColorVec.X, Alpha);
                DrawColor.G = FMath::Lerp((float)EmptyCellColor.G, MixedColorVec.Y, Alpha);
                DrawColor.B = FMath::Lerp((float)EmptyCellColor.B, MixedColorVec.Z, Alpha);
                DrawColor.A = 255;

                LineThickness = FMath::Max(2.0f, (MaxIntensity / 10.0f));
            }

            FVector Corners[6];
            for (int32 i = 0; i < 6; ++i)
            {
                float AngleDeg = 60.0f * i;
                float AngleRad = FMath::DegreesToRadians(AngleDeg);
                Corners[i] = FVector(
                    HexCenter.X + HexSize * FMath::Cos(AngleRad),
                    HexCenter.Y + HexSize * FMath::Sin(AngleRad),
                    HexCenter.Z
                );
            }

            for (int32 i = 0; i < 6; ++i)
            {
                DrawDebugLine(World, Corners[i], Corners[(i + 1) % 6], DrawColor, false, -1.0f, 0, LineThickness);
            }

            // マスの中心に強度の数値を表示
            if (bHasFact)
            {
                FString ScoreText = FString::Printf(TEXT("%d"), FMath::RoundToInt(MaxIntensity));
                DrawDebugString(World, HexCenter + FVector(0, 0, 20.0f), ScoreText, nullptr, DrawColor, 0.0f, true, 2.0f);
            }
        }
    }
}