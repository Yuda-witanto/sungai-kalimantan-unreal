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
	{TEXT("items"), TEXT("market_catalog.json"), TEXT("items")},
	{TEXT("localization"), TEXT("localization_id_en.json"), nullptr},
	{TEXT("minimap"), TEXT("minimap_markers.json"), nullptr},
	{TEXT("achievements"), TEXT("encyclopedia_achievements.json"), TEXT("achievements")},
	{TEXT("visuals"), TEXT("visual_profiles.json"), nullptr},
	{TEXT("audio"), TEXT("audio_events.json"), nullptr},
	{TEXT("tutorial"), TEXT("tutorial.json"), nullptr},
	{TEXT("crafting"), TEXT("crafting_recipes.json"), nullptr},
	{TEXT("upgrades"), TEXT("tool_shop_upgrades.json"), TEXT("upgrades")},
	{TEXT("fishing_spots"), TEXT("fishing_spots.json"), TEXT("spots")},
	{TEXT("conservation"), TEXT("river_conservation.json"), TEXT("regions")},
	{TEXT("needs"), TEXT("player_needs.json"), nullptr},
	{TEXT("species"), TEXT("species.json"), nullptr},
	{TEXT("story_world"), TEXT("story_world.json"), nullptr}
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
		else if (FCString::Stricmp(Spec.Id,TEXT("localization"))==0)
		{
			const TSharedPtr<FJsonObject> Object=Root->AsObject();
			const TSharedPtr<FJsonObject>* Id=nullptr;
			const TSharedPtr<FJsonObject>* En=nullptr;
			bValidSchema=Object.IsValid()&&Object->TryGetObjectField(TEXT("id"),Id)&&
				Object->TryGetObjectField(TEXT("en"),En)&&Id&&En&&Id->IsValid()&&En->IsValid();
		}
		else if (FCString::Stricmp(Spec.Id,TEXT("tutorial"))==0)
		{
			const TSharedPtr<FJsonObject> Object=Root->AsObject();
			const TArray<TSharedPtr<FJsonValue>>* Steps=nullptr;
			bValidSchema=Object.IsValid()&&Object->TryGetArrayField(TEXT("steps"),Steps)&&Steps&&Steps->Num()>0;
		}
		else if (FCString::Stricmp(Spec.Id,TEXT("visuals"))==0)
		{
			const TSharedPtr<FJsonObject> Object = Root->AsObject();
			const TSharedPtr<FJsonObject>* Profiles = nullptr;
			double SchemaVersion = 0.0;
			bValidSchema = Object.IsValid() && Object->TryGetNumberField(TEXT("schema_version"), SchemaVersion) &&
				SchemaVersion == 1.0 &&
				Object->TryGetObjectField(TEXT("profiles"), Profiles) && Profiles && Profiles->IsValid() &&
				Profiles->Get()->Values.Num() > 0;
		}
		else if(FCString::Stricmp(Spec.Id,TEXT("needs"))==0)
		{
			const TSharedPtr<FJsonObject> Object=Root->AsObject();
			bool bEnabled=false;
			bValidSchema=Object.IsValid()&&Object->TryGetBoolField(TEXT("enabled"),bEnabled);
		}
		else if(FCString::Stricmp(Spec.Id,TEXT("story_world"))==0)
		{
			const TSharedPtr<FJsonObject> Object=Root->AsObject();
			FString StartNode;
			double SchemaVersion=0.0;
			const TArray<TSharedPtr<FJsonValue>>* Nodes=nullptr;
			const TArray<TSharedPtr<FJsonValue>>* Events=nullptr;
			const TArray<TSharedPtr<FJsonValue>>* Endings=nullptr;
			bValidSchema=Object.IsValid()&&Object->TryGetNumberField(TEXT("schema_version"),SchemaVersion)&&
				SchemaVersion==1.0&&Object->TryGetStringField(TEXT("start_node"),StartNode)&&!StartNode.IsEmpty()&&
				Object->TryGetArrayField(TEXT("nodes"),Nodes)&&Nodes&&Nodes->Num()>0&&
				Object->TryGetArrayField(TEXT("events"),Events)&&Events&&
				Object->TryGetArrayField(TEXT("endings"),Endings)&&Endings&&Endings->Num()>0;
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
