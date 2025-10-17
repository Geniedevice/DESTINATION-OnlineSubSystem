#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AbilitySystem/RPGAbilityTypes.h"
#include "HitActorBase.generated.h"

class UNiagaraSystem;

UCLASS()
class MULTIPLAYERGAME_API AHitActorBase : public AActor  // AActor 상속 추가
{
    GENERATED_BODY()  // Unreal 매크로 추가

public:
    AHitActorBase();

public:
    UPROPERTY(BlueprintReadWrite)
    FDamageEffectInfo DamageEffectInfo;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
    UStaticMeshComponent* ProjectileMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    class UBoxComponent* CollisionBox;  // 박스 콜라이더

    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (AllowPrivateAccess = true))
    TObjectPtr<UNiagaraSystem> ImpactEffect;

    FTimerHandle InactiveTimerHandle;

    void OnActivated();

    void OnDeactivated();

    UFUNCTION()
    virtual void OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    void SetOwnerActor(AActor* NewOwner);  // 소유자 설정 함수

private:
    AActor* OwnerActor;
};