#include "AICharacterToolkitEditor.h"
#include "Modules/ModuleManager.h"

void FAICharacterToolkitEditorModule::StartupModule()
{
	UE_LOG(LogTemp, Log, TEXT("AICharacterToolkitEditor: Module Started"));
}

void FAICharacterToolkitEditorModule::ShutdownModule()
{
	UE_LOG(LogTemp, Log, TEXT("AICharacterToolkitEditor: Module Shutdown"));
}

IMPLEMENT_MODULE(FAICharacterToolkitEditorModule, AICharacterToolkitEditor)