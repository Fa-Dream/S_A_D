// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NetInventoryBaseComponent.h"
#include "UNibGenericInventoryBaseComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class NETWORKBACKPACK_API UUNibGenericInventoryBaseComponent : public UNetInventoryBaseComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UUNibGenericInventoryBaseComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(Server, Reliable, BlueprintCallable, Category="NB_GenericInventoryBase")
	virtual void ExchangeItems(UUNibGenericInventoryBaseComponent* OtherInventory, const int32 FromSlot, const int32 ToSlot);
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="NB_GenericInventoryBase")
	virtual void MoveItem(const int32 FromSlot, const int32 ToSlot);
};
