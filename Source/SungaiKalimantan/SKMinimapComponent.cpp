#include "SKMinimapComponent.h"
#include "Engine/GameInstance.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "System/SKRuntimeDataSubsystem.h"

USKMinimapComponent::USKMinimapComponent()
{
 PrimaryComponentTick.bCanEverTick=false;
 const TCHAR* Ids[]={TEXT("dermaga"),TEXT("pasar"),TEXT("kampung_lanting"),TEXT("bakau"),TEXT("rawa"),TEXT("hulu")};
 const TCHAR* Labels[]={TEXT("Dermaga"),TEXT("Pasar Pagi"),TEXT("Kampung Lanting"),TEXT("Hutan Bakau"),TEXT("Rawa"),TEXT("Hulu Sungai")};
 const FVector2D Positions[]={FVector2D(0,0),FVector2D(12000,8000),FVector2D(-18000,15000),
  FVector2D(45000,-30000),FVector2D(-40000,-25000),FVector2D(0,90000)};
 for(int32 I=0;I<UE_ARRAY_COUNT(Ids);++I){FSKMinimapMarker Marker;Marker.Id=Ids[I];Marker.Label=FText::FromString(Labels[I]);Marker.WorldXY=Positions[I];Markers.Add(Marker);}
}

void USKMinimapComponent::BeginPlay()
{
 Super::BeginPlay();
 if(UGameInstance* GI=GetWorld()?GetWorld()->GetGameInstance():nullptr)
  if(USKRuntimeDataSubsystem* Data=GI->GetSubsystem<USKRuntimeDataSubsystem>())
  {
   FString Json;
   if(Data->GetDocument(TEXT("minimap"),Json))LoadMarkersJson(Json);
  }
}

bool USKMinimapComponent::LoadMarkersJson(const FString& Json)
{
 TSharedPtr<FJsonValue> Root;
 const TArray<TSharedPtr<FJsonValue>>* Records=nullptr;
 if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json),Root)||!Root.IsValid()||
    !Root->TryGetArray(Records)||!Records||Records->Num()==0)return false;
 TArray<FSKMinimapMarker> Parsed;
 TSet<FName> Ids;
 for(const TSharedPtr<FJsonValue>& Value:*Records)
 {
  const TSharedPtr<FJsonObject> Object=Value.IsValid()?Value->AsObject():nullptr;
  FString Id,Label;double X=0,Y=0;
  if(!Object.IsValid()||!Object->TryGetStringField(TEXT("id"),Id)||Id.TrimStartAndEnd().IsEmpty()||
     !Object->TryGetStringField(TEXT("label"),Label)||Label.TrimStartAndEnd().IsEmpty()||
     !Object->TryGetNumberField(TEXT("x"),X)||!Object->TryGetNumberField(TEXT("y"),Y)||
     !FMath::IsFinite(X)||!FMath::IsFinite(Y))return false;
  FSKMinimapMarker Marker;Marker.Id=FName(*Id);Marker.Label=FText::FromString(Label);
  if(Marker.Id.IsNone()||Ids.Contains(Marker.Id))return false;
  Marker.WorldXY=FVector2D(X,Y);Ids.Add(Marker.Id);Parsed.Add(Marker);
 }
 Markers=MoveTemp(Parsed);return true;
}

void USKMinimapComponent::AddMarker(FSKMinimapMarker M){if(!M.Id.IsNone())Markers.Add(M);}
FVector2D USKMinimapComponent::WorldToMinimapUV(FVector W) const
{
 const float Extent=FMath::Max(FMath::IsFinite(WorldExtentCm)?WorldExtentCm:1.f,1.f);
 return FVector2D(FMath::Clamp(0.5f+W.X/(2.f*Extent),0.f,1.f),FMath::Clamp(0.5f-W.Y/(2.f*Extent),0.f,1.f));
}
FSKMinimapMarker USKMinimapComponent::NearestMarker(FVector World) const
{
 FSKMinimapMarker Result;
 float Best=TNumericLimits<float>::Max();
 for(const FSKMinimapMarker& Marker:Markers)
 {
  const float Distance=FVector2D::DistSquared(FVector2D(World.X,World.Y),Marker.WorldXY);
  if(FMath::IsFinite(Distance)&&Distance<Best){Best=Distance;Result=Marker;}
 }
 return Result;
}
FText USKMinimapComponent::RegionMarkerLabel(FVector World) const
{
 const FSKMinimapMarker Marker=NearestMarker(World);
 const FVector2D UV=WorldToMinimapUV(World);
 return Marker.Id.IsNone()?FText::GetEmpty():FText::Format(
  FText::FromString(TEXT("{0} · {1}% / {2}%")),Marker.Label,
  FMath::RoundToInt(UV.X*100.f),FMath::RoundToInt(UV.Y*100.f));
}
