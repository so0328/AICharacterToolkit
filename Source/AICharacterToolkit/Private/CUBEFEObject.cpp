#include "CUBEFEObject.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "CUBEFactEmitterComponent.h"
#include "CUBEFEObjectData.h"

ACUBEFEObject::ACUBEFEObject()
{
    PrimaryActorTick.bCanEverTick = false;

    // コンポーネントの構築
    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    RootComponent = MeshComponent;

    SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
    SphereComponent->SetupAttachment(RootComponent);
    // デフォルトではコリジョンを無効にしておく（DAがセットされて初めて有効になる）
    SphereComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    FactEmitterComponent = CreateDefaultSubobject<UFactEmitterComponent>(TEXT("FactEmitterComponent"));
}

void ACUBEFEObject::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    // バケツリレーの実行：DAがセットされていたら情報を流し込む
    if (FEOData)
    {
        // 1. 見た目の更新
        if (FEOData->Mesh)
        {
            MeshComponent->SetStaticMesh(FEOData->Mesh);
        }

        // 2. コリジョンを有効化（AIとのOverlapのみ検知するよう設定）
        SphereComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
        SphereComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
        SphereComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

        MeshComponent->SetCollisionResponseToChannel(ECC_Visibility, ECR_Ignore);

        // 3. FEコンポーネントの初期化（自身のアクティブ化）
        TArray<UCUBEActionDefinition*> RawActions;
        for (auto Action : FEOData->AffordanceActions)
        {
            RawActions.Add(Action);
        }

        FactEmitterComponent->InitializeEmitter(
            FEOData->DetectionRadius,
            FEOData->FilterQuery,
            RawActions,
            FEOData->EmittedFacts,
            SphereComponent
        );
    }
    else
    {
        // DAが外されたら見た目と判定をリセット
        MeshComponent->SetStaticMesh(nullptr);
        SphereComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
}