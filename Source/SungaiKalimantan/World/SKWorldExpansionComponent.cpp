#include "SKWorldExpansionComponent.h"
#include "System/SKRuntimeDataSubsystem.h"
#include "Engine/GameInstance.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "SungaiKalimantan.h"

USKWorldExpansionComponent::USKWorldExpansionComponent()
{
 PrimaryComponentTick.bCanEverTick=false;
 Branches={TEXT("SungaiUtama"),TEXT("AnakSungaiHulu"),TEXT("MuaraBakau"),TEXT("RawaGambut"),TEXT("DanauTapah")};
 SecondVillage=TEXT("KampungBakauBaru");
 auto AddYRegion=[this](FName Id,float MinY,float MaxY,float Travel){
  FSKWorldBranchRegion R;R.Id=Id;R.bBoundY=true;R.MinCm.Y=MinY;R.MaxCm.Y=MaxY;
  R.TravelMinutesFromMain=Travel;BranchRegions.Add(R);};
 auto AddXRegion=[this](FName Id,float MinX,float MaxX,float Travel){
  FSKWorldBranchRegion R;R.Id=Id;R.bBoundX=true;R.MinCm.X=MinX;R.MaxCm.X=MaxX;
  R.TravelMinutesFromMain=Travel;BranchRegions.Add(R);};
 const float Limit=TNumericLimits<float>::Max();
 AddYRegion(TEXT("AnakSungaiHulu"),18000.f,Limit,18.f);
 AddYRegion(TEXT("MuaraBakau"),-Limit,-18000.f,24.f);
 AddYRegion(TEXT("DanauTapah"),6000.f,16000.f,28.f);
 AddXRegion(TEXT("RawaGambut"),12000.f,Limit,14.f);
}

void USKWorldExpansionComponent::BeginPlay()
{
 Super::BeginPlay();
 if(UGameInstance* GI=GetWorld()?GetWorld()->GetGameInstance():nullptr)
  if(USKRuntimeDataSubsystem* Data=GI->GetSubsystem<USKRuntimeDataSubsystem>())
  {
   FString Json;
   if(Data->GetDocument(TEXT("regions"),Json)&&!LoadRegionsJson(Json))
    UE_LOG(LogSungai,Warning,TEXT("World region data schema invalid; retaining built-in regions"));
  }
}

bool USKWorldExpansionComponent::LoadRegionsJson(const FString& Json)
{
 TSharedPtr<FJsonObject> Root;
 if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json),Root)||!Root.IsValid())return false;
 const TArray<TSharedPtr<FJsonValue>>* BranchValues=nullptr;
 const TArray<TSharedPtr<FJsonValue>>* RegionValues=nullptr;
 if(!Root->TryGetArrayField(TEXT("branches"),BranchValues)||!BranchValues||BranchValues->Num()==0||
    !Root->TryGetArrayField(TEXT("branch_regions"),RegionValues)||!RegionValues)return false;
 TArray<FName> NewBranches;
 for(const TSharedPtr<FJsonValue>& Value:*BranchValues)
 {
  if(!Value.IsValid()||Value->Type!=EJson::String)return false;
  const FName Id(*Value->AsString());
  if(Id.IsNone()||Id.ToString().TrimStartAndEnd().IsEmpty()||NewBranches.Contains(Id))return false;
  NewBranches.Add(Id);
 }
 TArray<FSKWorldBranchRegion> NewRegions;
 for(const TSharedPtr<FJsonValue>& Value:*RegionValues)
 {
  const TSharedPtr<FJsonObject> Record=Value.IsValid()?Value->AsObject():nullptr;
  FString Id,Axis;double Travel=0;
  if(!Record.IsValid()||!Record->TryGetStringField(TEXT("id"),Id)||!Record->TryGetStringField(TEXT("axis"),Axis)||
     !Record->TryGetNumberField(TEXT("travel_minutes_from_main"),Travel)||!FMath::IsFinite(Travel)||Travel<=0||Travel>MAX_int32||
     (Axis!=TEXT("x")&&Axis!=TEXT("y")))return false;
  FSKWorldBranchRegion Region;Region.Id=FName(*Id);Region.TravelMinutesFromMain=static_cast<float>(Travel);
  Region.bBoundX=Axis==TEXT("x");Region.bBoundY=Axis==TEXT("y");
  const float Limit=TNumericLimits<float>::Max();
  if(Region.bBoundX){Region.MinCm.X=-Limit;Region.MaxCm.X=Limit;}
  else{Region.MinCm.Y=-Limit;Region.MaxCm.Y=Limit;}
  const TSharedPtr<FJsonValue> MinValue=Record->TryGetField(TEXT("min_cm"));
  const TSharedPtr<FJsonValue> MaxValue=Record->TryGetField(TEXT("max_cm"));
  if(!MinValue.IsValid()||!MaxValue.IsValid())return false;
  if(MinValue->Type==EJson::Number)
  {
   const double Number=MinValue->AsNumber();if(!FMath::IsFinite(Number)||FMath::Abs(Number)>TNumericLimits<float>::Max())return false;
   if(Region.bBoundX)Region.MinCm.X=static_cast<float>(Number);else Region.MinCm.Y=static_cast<float>(Number);
  }
  else if(MinValue->Type!=EJson::Null)return false;
  if(MaxValue->Type==EJson::Number)
  {
   const double Number=MaxValue->AsNumber();if(!FMath::IsFinite(Number)||FMath::Abs(Number)>TNumericLimits<float>::Max())return false;
   if(Region.bBoundX)Region.MaxCm.X=static_cast<float>(Number);else Region.MaxCm.Y=static_cast<float>(Number);
  }
  else if(MaxValue->Type!=EJson::Null)return false;
  const float Low=Region.bBoundX?Region.MinCm.X:Region.MinCm.Y;
  const float High=Region.bBoundX?Region.MaxCm.X:Region.MaxCm.Y;
  if((MinValue->Type==EJson::Null&&MaxValue->Type==EJson::Null)||
     (MinValue->Type==EJson::Number&&MaxValue->Type==EJson::Number&&High<=Low)||
     !NewBranches.Contains(Region.Id))return false;
  NewRegions.Add(Region);
 }
 Branches=MoveTemp(NewBranches);BranchRegions=MoveTemp(NewRegions);
 return true;
}

bool USKWorldExpansionComponent::Contains(const FSKWorldBranchRegion& R,const FVector& P) const
{
 return (!R.bBoundX||(P.X>=R.MinCm.X&&P.X<=R.MaxCm.X))&&
        (!R.bBoundY||(P.Y>=R.MinCm.Y&&P.Y<=R.MaxCm.Y));
}

FName USKWorldExpansionComponent::BranchAt(FVector P) const
{
 for(const FSKWorldBranchRegion& R:BranchRegions)if(!R.Id.IsNone()&&Contains(R,P))return R.Id;
 return TEXT("SungaiUtama");
}

float USKWorldExpansionComponent::TravelMinutes(FName From,FName To) const
{
 if(From==To)return 2.f;
 float Minutes=0.f;
 for(const FSKWorldBranchRegion& R:BranchRegions)
  if(R.Id==From||R.Id==To)Minutes=FMath::Max(Minutes,R.TravelMinutesFromMain);
 return Minutes>0.f?Minutes:18.f;
}

