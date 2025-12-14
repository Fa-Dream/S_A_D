// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

// define the log category for this module
DECLARE_LOG_CATEGORY_EXTERN(LogNetworkBackpack, Log, All);


class FNetworkBackpackModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
