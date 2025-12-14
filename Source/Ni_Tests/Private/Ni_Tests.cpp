// Copyright Epic Games, Inc. All Rights Reserved.

#include "Ni_Tests.h"

#define LOCTEXT_NAMESPACE "FNi_TestsModule"

void FNi_TestsModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
}

void FNi_TestsModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FNi_TestsModule, Ni_Tests)