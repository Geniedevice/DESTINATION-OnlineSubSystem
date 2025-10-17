// Fill out your copyright notice in the Description page of Project Settings.


#include "HitActor/HitActorBase.h"

#include "Character/MultiPlayerGameCharacter.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Actor.h"
#include "AbilitySystem/RPGAbilityTypes.h"
#include "AbilitySystemGlobals.h"
#include "Libraries/RPGAbilitySystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include <NiagaraFunctionLibrary.h>

AHitActorBase::AHitActorBase()
{
    PrimaryActorTick.bCanEverTick = false;

    ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
    RootComponent = ProjectileMesh;

    CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
    CollisionBox->SetupAttachment(ProjectileMesh); // 또는 RootComponent로 직접 붙여도 됩니다.

    CollisionBox->SetBoxExtent(FVector(50.0f));  // 박스 크기 설정
    CollisionBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AHitActorBase::OnSphereBeginOverlap);
}

void AHitActorBase::OnActivated()
{
    SetActorHiddenInGame(false);
    SetActorEnableCollision(true);
    SetActorTickEnabled(true);

    // 이전 타이머 초기화
    GetWorld()->GetTimerManager().ClearTimer(InactiveTimerHandle);
}

void AHitActorBase::OnDeactivated()
{
    SetActorHiddenInGame(true);
    SetActorEnableCollision(false);
    SetActorTickEnabled(false);
    //GetWorld()->GetTimerManager().ClearTimer(InactiveTimerHandle);
}

void AHitActorBase::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
        AMultiPlayerGameCharacter* Player = Cast<AMultiPlayerGameCharacter>(OtherActor); // 너의 플레이어 클래스
        if (Player)
        {
            // 플레이어일 때만 실행


            if (UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OtherActor))
            {
                DamageEffectInfo.TargetASC = TargetASC;
                URPGAbilitySystemLibrary::ApplyDamageEffect(DamageEffectInfo);

                if (IsValid(ImpactEffect)) 
                {
                    // 이펙트 생성 가능
                    UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), ImpactEffect, GetActorLocation());
                }

            }
            // 재활용을 위해 비활성화
            SetActorEnableCollision(false);
            SetActorHiddenInGame(true);
            DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
        }
}

void AHitActorBase::SetOwnerActor(AActor* NewOwner)
{
    OwnerActor = NewOwner;
}
