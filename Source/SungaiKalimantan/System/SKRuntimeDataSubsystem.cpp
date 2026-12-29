#include "System/SKRuntimeDataSubsystem.h"

#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "SungaiKalimantan.h"

namespace
{
struct FRuntimeDocumentSpec
{
	const TCHAR* Id;
	const TCHAR* FileName;
	const TCHAR* ArrayKey;
};

const FRuntimeDocumentSpec DocumentSpecs[] = {
	{TEXT("regions"), TEXT("world_branches.json"), TEXT("branches")},
	{TEXT("quests"), TEXT("dialogue_quests.json"), TEXT("quests")},
	{TEXT("npcs"), TEXT("npc_village.json"), nullptr},
	{TEXT("items"), TEXT("market_catalog.json"), TEXT("items")}
};
}

void USKRuntimeDataSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	Documents.Reset();

	for (const FRuntimeDocumentSpec& Spec : DocumentSpecs)
	{
		const FString Path = FPaths::Combine(FPaths::ProjectContentDir(), TEXT("Data"), Spec.FileName);
		FString Json;
		TSharedPtr<FJsonValue> Root;
		if (!FFileHelper::LoadFileToString(Json, *Path) ||
			!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json), Root) || !Root.IsValid())
		{
			UE_LOG(LogSungai, Warning, TEXT("Runtime data unavailable or invalid: %s; retaining defaults"), Spec.FileName);
			continue;
		}

		bool bValidSchema = false;
		if (Spec.ArrayKey)
		{
			const TSharedPtr<FJsonObject> Object = Root->AsObject();
			const TArray<TSharedPtr<FJsonValue>>* Records = nullptr;
			bValidSchema = Object.IsValid() && Object->TryGetArrayField(Spec.ArrayKey, Records) &&
				Records && Records->Num() > 0;
		}
		else
		{
			const TArray<TSharedPtr<FJsonValue>>* Records = nullptr;
			bValidSchema = Root->TryGetArray(Records) && Records && Records->Num() > 0;
		}
		if (!bValidSchema)
		{
			UE_LOG(LogSungai, Warning, TEXT("Runtime data schema invalid: %s; retaining defaults"), Spec.FileName);
			continue;
		}
		Documents.Add(FName(Spec.Id), MoveTemp(Json));
	}
}

bool USKRuntimeDataSubsystem::GetDocument(FName Id, FString& OutJson) const
{
	if (const FString* Json = Documents.Find(Id))
	{
		OutJson = *Json;
		return true;
	}
	OutJson.Reset();
	return false;
}
