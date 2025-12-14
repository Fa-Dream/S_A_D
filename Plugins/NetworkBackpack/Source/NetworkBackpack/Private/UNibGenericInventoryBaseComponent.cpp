// Fill out your copyright notice in the Description page of Project Settings.


#include "UNibGenericInventoryBaseComponent.h"

#include "FHGenericMacro.h"


// Sets default values for this component's properties
UUNibGenericInventoryBaseComponent::UUNibGenericInventoryBaseComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);

	// ...
}


// Called when the game starts
void UUNibGenericInventoryBaseComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UUNibGenericInventoryBaseComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                              FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UUNibGenericInventoryBaseComponent::MoveItem_Implementation(const int32 FromSlot, const int32 ToSlot)
{
	IFRETURNLOG(IsValidItem(FromSlot),
		ERROR_LOG(NBLOG, "Server: %s try exchange but is FromSlot(%d) out of range", *GetName(), FromSlot)
		);
	IFRETURNLOG(IsValidItem(ToSlot),
		ERROR_LOG(NBLOG, "Server: %s try exchange but is ToSlot(%d) out of range", *GetName(), ToSlot)
		);

	if (FromSlot == ToSlot)
	{
		return;
	}

	UNbAbleStorageItemBase* ItemTemp = Items[ToSlot];
	Items[ToSlot] = Items[FromSlot];
	Items[FromSlot] = ItemTemp;
}

void UUNibGenericInventoryBaseComponent::ExchangeItems_Implementation(
	UUNibGenericInventoryBaseComponent* OtherInventory, const int32 FromSlot, const int32 ToSlot)
{
	if (OtherInventory == this)
	{
		MoveItem(FromSlot, ToSlot);
		return;
	}
	
	IFRETURNLOG(OtherInventory && OtherInventory->IsValidItem(FromSlot),
		ERROR_LOG(NBLOG, "Server: %s try exchange to %s but %s is invalid or FromSlot(%d) is out of range",
			*GetName(), *OtherInventory->GetName(), *OtherInventory->GetName(), FromSlot)
		);
	IFRETURNLOG(IsValidItem(ToSlot),
		ERROR_LOG(NBLOG, "Server: %s try exchange but ToSlot(%d) is out of range", *GetName(), ToSlot)
		);
	
	const UNbAbleStorageItemBase* FromItem = OtherInventory->MonitorItem(FromSlot);
	const UNbAbleStorageItemBase* ToItem = MonitorItem(ToSlot);
	OtherInventory->Server_TryChangeItem(FromSlot, ToItem);
	Server_TryChangeItem(ToSlot, FromItem);
}
