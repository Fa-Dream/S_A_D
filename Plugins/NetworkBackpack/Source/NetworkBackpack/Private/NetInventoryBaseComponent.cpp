// Fill out your copyright notice in the Description page of Project Settings.


#include "NetInventoryBaseComponent.h"

#include "GenericFunctionHelper/Public/FHGenericMacro.h"
#include "Net/UnrealNetwork.h"


bool UNbAbleStorageItemBase::operator==(const UNbAbleStorageItemBase* Other)
{
	return IsSame(Other);
}

void UNbAbleStorageItemBase::operator<<(const UNbAbleStorageItemBase* Other)
{
	ItemId = Other->ItemId;
	ItemName = Other->ItemName;
}

bool UNbAbleStorageItemBase::IsSame(const UNbAbleStorageItemBase* AnOther)
{
	return ItemId == AnOther->ItemId && ItemName == AnOther->ItemName;
}

// Sets default values for this component's properties
UNetInventoryBaseComponent::UNetInventoryBaseComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	// Open network
	SetIsReplicatedByDefault(true);
}

void UNetInventoryBaseComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME_CONDITION(UNetInventoryBaseComponent, Items, COND_OwnerOnly);
}

void UNetInventoryBaseComponent::Server_TryAddItem_Implementation(UNbAbleStorageItemBase* NewItem)
{
	IFRETURNLOG(NewItem,
		ERROR_LOG(NBLOG, "Server: %s try add item but item is null", *GetName())
		);
	Multi_AddItem(NewItem);
}

void UNetInventoryBaseComponent::Multi_AddItem_Implementation(UNbAbleStorageItemBase* NewItem)
{
	IFRETURNLOG(NewItem,
		ERROR_LOG(NBLOG, "Multi: %s try add item but item is null", *GetName())
		);
	Items.Add(NewItem);
}


void UNetInventoryBaseComponent::Server_TryRemoveItem_Implementation(const int32 Index)
{
	IFRETURNLOG(IsValidIndex(Index),
		ERROR_LOG(NBLOG, "Server: %s try remove item but Index(%d) is out of range", *GetName(), Index)
		);
	Multi_RemoveItem(Index);
}

void UNetInventoryBaseComponent::Multi_RemoveItem_Implementation(const int32 Index)
{
	IFRETURNLOG(IsValidIndex(Index),
		ERROR_LOG(NBLOG, "Multi: %s try remove item but Index(%d) is out of range", *GetName(), Index)
		);
	Items.RemoveAt(Index);
}

void UNetInventoryBaseComponent::Server_TryChangeItem_Implementation(const int32 Index, const UNbAbleStorageItemBase* NewItem)
{
	IFRETURNLOG(IsValidItem(Index),
		ERROR_LOG(NBLOG, "Server: %s try change item but Index(%d) is out of range or the item is invalid", *GetName(), Index)
		);
	IFRETURNLOG(IsValid(NewItem),
		ERROR_LOG(NBLOG, "Server: %s try change item but NewItem is null", *GetName())
		);
	Multi_ChangeItem(Index, NewItem);
}

void UNetInventoryBaseComponent::Multi_ChangeItem_Implementation(const int32 Index, const UNbAbleStorageItemBase* NewItem)
{
	IFRETURN(Items.IsValidIndex(Index) && IsValid(Items[Index]) && IsValid(NewItem));
	*Items[Index] << NewItem;
}

// Called when the game starts
void UNetInventoryBaseComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UNetInventoryBaseComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

