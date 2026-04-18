#include "CUBECharacter.h"
#include "CUBEAIController.h"
#include "CUBEActionManagerComponent.h"
#include "CUBECharacterData.h"
#include "CUBEBodyTypeDataAsset.h"
#include "CUBEEquipmentDataAsset.h"
#include "CUBEThoughtLoggerSubsystem.h"
#include "AIController.h"
#include "GameFramework/CharacterMovementComponent.h"

ACUBECharacter::ACUBECharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    ActionManager = CreateDefaultSubobject<UCUBEActionManagerComponent>(TEXT("ActionManager"));

    AIControllerClass = ACUBEAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

/* * ---------------------------------------------------------
 * エディタ・プレビュー連動処理
 * ---------------------------------------------------------
 */
void ACUBECharacter::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    // BPエディタのビューポートやレベル配置時に見た目を更新
    ApplyCharacterData();
}

// エディタ上でキャラクターがDeleteされた時、プレビュー武器も削除する
void ACUBECharacter::Destroyed()
{
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    for (AActor* AttachedActor : AttachedActors)
    {
        if (AttachedActor && AttachedActor->ActorHasTag(FName("PreviewWeapon")))
        {
            AttachedActor->Destroy();
        }
    }

    Super::Destroyed();
}

#if WITH_EDITOR
void ACUBECharacter::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
    Super::PostEditChangeProperty(PropertyChangedEvent);

    const FName PropertyName = PropertyChangedEvent.Property ? PropertyChangedEvent.Property->GetFName() : NAME_None;

    // 詳細パネルでDAが差し替えられたら即座に再構築して見た目を変更する
    if (PropertyName == GET_MEMBER_NAME_CHECKED(ACUBECharacter, CharacterData))
    {
        ApplyCharacterData();
    }
}
#endif

/* * ---------------------------------------------------------
 * データ適用（コア処理）
 * ---------------------------------------------------------
 */
void ACUBECharacter::ApplyCharacterData()
{
    // 古いプレビュー武器を破棄（タグで判別）
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    for (AActor* AttachedActor : AttachedActors)
    {
        if (AttachedActor && AttachedActor->ActorHasTag(FName("PreviewWeapon")))
        {
            AttachedActor->Destroy();
        }
    }

    // DAが未セットの場合は透明化
    if (!CharacterData)
    {
        GetMesh()->SetSkeletalMesh(nullptr);
        GetMesh()->SetAnimInstanceClass(nullptr);
        return;
    }

    // メッシュの適用
    GetMesh()->SetSkeletalMesh(CharacterData->CharacterMesh);

    // 体格データ（BodyType）に基づく位置補正とアニメーション
    if (CharacterData->BodyType)
    {
        GetMesh()->SetRelativeLocation(CharacterData->BodyType->MeshLocation);
        GetMesh()->SetRelativeRotation(CharacterData->BodyType->MeshRotation);
        GetMesh()->SetAnimInstanceClass(CharacterData->BodyType->AnimBlueprintClass);
    }
    else
    {
        GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, -90.0f));
        GetMesh()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
        GetMesh()->SetAnimInstanceClass(nullptr);
    }

    // 新しい武器をスポーンしてアタッチ（プレビュー用）
    if (CharacterData->DefaultEquipment && CharacterData->BodyType)
    {
        // ゲームプレイ中（BeginPlay以降）はプレビュー武器をスポーンしない
        if (!HasActorBegunPlay())
        {
            if (CharacterData->DefaultEquipment->EquipmentActorClass && GetWorld())
            {
                FActorSpawnParameters SpawnParams;
                SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

                AActor* SpawnedWeapon = GetWorld()->SpawnActor<AActor>(
                    CharacterData->DefaultEquipment->EquipmentActorClass,
                    FVector::ZeroVector,
                    FRotator::ZeroRotator,
                    SpawnParams
                    );

                if (SpawnedWeapon)
                {
                    // プレビュー用であることを示すタグを付ける
                    SpawnedWeapon->Tags.Add(FName("PreviewWeapon"));

                    FString AttachKey = CharacterData->DefaultEquipment->AttachPointName.ToString();
                    FName* TargetSocketName = CharacterData->BodyType->AttachmentMap.Find(AttachKey);

                    if (TargetSocketName)
                    {
                        FAttachmentTransformRules AttachRules(EAttachmentRule::SnapToTarget, true);
                        SpawnedWeapon->AttachToComponent(GetMesh(), AttachRules, *TargetSocketName);
                        SpawnedWeapon->SetActorRelativeTransform(CharacterData->DefaultEquipment->RelativeTransform);
                    }
                    else
                    {
                        FAttachmentTransformRules AttachRules(EAttachmentRule::KeepRelative, false);
                        SpawnedWeapon->AttachToComponent(GetMesh(), AttachRules);
                    }
                }
            }
        }
    }

    // BasicTags をActionManagerに登録
    if (ActionManager && CharacterData)
    {
        ActionManager->ActiveTags.AppendTags(CharacterData->BasicTags);
    }
}

/* * ---------------------------------------------------------
 * ライフサイクル管理
 * ---------------------------------------------------------
 */
void ACUBECharacter::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);
}

void ACUBECharacter::BeginPlay()
{
    Super::BeginPlay();

    ApplyCharacterData();

    // ゲーム開始時に、エディタ用の「プレビュー武器（ダミー）」を破棄する
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    for (AActor* AttachedActor : AttachedActors)
    {
        if (AttachedActor && AttachedActor->ActorHasTag(FName("PreviewWeapon")))
        {
            AttachedActor->Destroy();
        }
    }

    // AIコントローラーが未割り当ての場合はデフォルトのものを生成する
    if (!Controller)
    {
        SpawnDefaultController();
    }

    // 武器を装備していなくても基本アクションをセットする
    if (ActionManager && CharacterData)
    {
        ActionManager->EquipWeapon(CharacterData->DefaultEquipment);
    }
}

/* * ---------------------------------------------------------
 * 思考ログ（Thought）処理
 * ---------------------------------------------------------
 */
void ACUBECharacter::UpdateThoughtLogs(const TArray<FCUBEThoughtLogData>& NewLogs)
{
    CurrentThoughtLogs = NewLogs;
    OnThoughtUpdated.Broadcast();

    // サブシステムへのログ登録
    if (UWorld* World = GetWorld())
    {
        if (UCUBEThoughtLoggerSubsystem* Logger = World->GetSubsystem<UCUBEThoughtLoggerSubsystem>())
        {
            FString CharID = GetName();
            FString DispName = CharacterData ? CharacterData->CharacterDisplayName : TEXT("");

            // 表示名が設定されていない場合はフォールバック
            if (DispName.IsEmpty())
            {
#if WITH_EDITOR
                DispName = GetActorLabel();
#else
                DispName = CharID;
#endif
            }

            Logger->RecordThoughtLog(CharID, DispName, NewLogs);
        }
    }
}