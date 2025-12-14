// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NetworkBackpack.h"
#include "NetInventoryBaseComponent.generated.h"

#define NBLOG LogNetworkBackpack


UCLASS(BlueprintType)
class UNbAbleStorageItemBase : public UObject
{
	GENERATED_BODY()
protected:
	uint32 ItemId;
	FName ItemName;
	
public:
	virtual bool operator==(const UNbAbleStorageItemBase* Other);
	virtual void operator<<(const UNbAbleStorageItemBase* Other);
	
	virtual bool IsSame(const UNbAbleStorageItemBase* AnOther);
	virtual bool NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess)
	{
		Ar << ItemId;
		Ar << ItemName;
		
		bOutSuccess = true;
		return true;	
	};
};

UCLASS( ClassGroup=(NetworkBackpack), NotBlueprintable, NotBlueprintType )
class NETWORKBACKPACK_API UNetInventoryBaseComponent : public UActorComponent
{
	GENERATED_BODY()

friend class UNbAbleStorageItemBase;
protected:
	UPROPERTY(BlueprintReadOnly, Category="NB_InventoryBase", Replicated, ReplicatedUsing=OnRep_Items)
	TArray<UNbAbleStorageItemBase*> Items;
	
public:	
	// Sets default values for this component's properties
	UNetInventoryBaseComponent();

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

#pragma region ItemOperate
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="NB_InventoryBase")
	virtual void Server_TryAddItem(UNbAbleStorageItemBase* NewItem);
	UFUNCTION(NetMulticast, Reliable)
	virtual void Multi_AddItem(UNbAbleStorageItemBase* NewItem);

	UFUNCTION(Server, Reliable, BlueprintCallable, Category="NB_InventoryBase")
	virtual void Server_TryRemoveItem(const int32 Index);
	UFUNCTION(NetMulticast, Reliable)
	virtual void Multi_RemoveItem(const int32 Index);

	UFUNCTION(Server, Reliable, BlueprintCallable, Category="NB_InventoryBase")
	virtual void Server_TryChangeItem(const int32 Index, const UNbAbleStorageItemBase* NewItem);
	UFUNCTION(NetMulticast, Reliable)
	virtual void Multi_ChangeItem(const int32 Index, const UNbAbleStorageItemBase* NewItem);
#pragma endregion

#pragma region ItemAttributeGet
	UFUNCTION(BlueprintCallable, Category="NB_InventoryBase")
	virtual int32 GetItemNum() const { return Items.Num(); };
	UFUNCTION(BlueprintCallable, Category="NB_InventoryBase")
	virtual const UNbAbleStorageItemBase* MonitorItem(const int32 Index) const { return Items.IsValidIndex(Index) ? Items[Index] : nullptr; };
	UFUNCTION(BlueprintCallable, Category="NB_InventoryBase")
	virtual bool IsValidIndex(const int32 Index) const { return Items.IsValidIndex(Index); };
	UFUNCTION(BlueprintCallable, Category="NB_InventoryBase")
	virtual bool IsValidItem(const int32 Index) const { return IsValidIndex(Index) ? IsValid(Items[Index]) : false; }
#pragma endregion
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	// Shouldn't be called by other one or some function.
	UFUNCTION()
	virtual void OnRep_Items() { /* do something if you need */ };

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
