#include "SKNPCCharacter.h"
#include "SKDayWeatherManager.h"
#include "Hydro/SKRiverFlowFieldSubsystem.h"
#include "System/SKRuntimeDataSubsystem.h"
#include "Engine/CharacterMovementComponent.h"
#include "Engine/GameInstance.h"
#include "EngineUtils.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

ASKNPCCharacter::ASKNPCCharacter(){PrimaryActorTick.bCanEverTick=true;PrimaryActorTick.TickInterval=0.5f;}

void ASKNPCCharacter::BeginPlay()
{
 Super::BeginPlay();
 if(UGameInstance* GI=GetGameInstance())
  if(USKRuntimeDataSubsystem* Data=GI->GetSubsystem<USKRuntimeDataSubsystem>())
  {
   FString Json;
   if(Data->GetDocument(TEXT("npcs"),Json)&&!DataId.IsNone())LoadPatrolProfileJson(Json,DataId);
  }
}

bool ASKNPCCharacter::LoadPatrolProfileJson(const FString& Json,FName NpcId)
{
 TSharedPtr<FJsonValue> Root;
 if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json),Root)||!Root.IsValid())return false;
 const TArray<TSharedPtr<FJsonValue>>* Records=nullptr;
 if(!Root->TryGetArray(Records)||!Records)return false;
 for(const TSharedPtr<FJsonValue>& Value:*Records)
 {
  const TSharedPtr<FJsonObject> Record=Value.IsValid()?Value->AsObject():nullptr;
  if(!Record.IsValid())return false;
  FString Id;
  if(!Record->TryGetStringField(TEXT("id"),Id))return false;
  if(FName(*Id)!=NpcId)continue;
  const TArray<TSharedPtr<FJsonValue>>* Waypoints=nullptr;
  const TArray<TSharedPtr<FJsonValue>>* Schedule=nullptr;
  if(!Record->TryGetArrayField(TEXT("patrol_waypoints_cm"),Waypoints)||!Waypoints||Waypoints->Num()==0||
     !Record->TryGetArrayField(TEXT("schedule"),Schedule)||!Schedule)return false;
  TArray<FVector> NewWaypoints;
  for(const TSharedPtr<FJsonValue>& Waypoint:*Waypoints)
  {
   const TArray<TSharedPtr<FJsonValue>>* Coordinates=nullptr;
   if(!Waypoint.IsValid()||!Waypoint->TryGetArray(Coordinates)||!Coordinates||Coordinates->Num()!=3)return false;
   double X=0,Y=0,Z=0;
   if(!(*Coordinates)[0]->TryGetNumber(X)||!(*Coordinates)[1]->TryGetNumber(Y)||!(*Coordinates)[2]->TryGetNumber(Z)||
      !FMath::IsFinite(X)||!FMath::IsFinite(Y)||!FMath::IsFinite(Z))return false;
   NewWaypoints.Add(FVector(X,Y,Z));
  }
  TArray<FSKNPCPatrolWindow> NewSchedule;
  for(const TSharedPtr<FJsonValue>& ScheduleValue:*Schedule)
  {
   const TSharedPtr<FJsonObject> Entry=ScheduleValue.IsValid()?ScheduleValue->AsObject():nullptr;
   double Start=0,End=0;
   if(!Entry.IsValid()||!Entry->TryGetNumberField(TEXT("start_hour"),Start)||
      !Entry->TryGetNumberField(TEXT("end_hour"),End)||!FMath::IsFinite(Start)||!FMath::IsFinite(End)||
      Start<0||End>24||End<=Start)return false;
   FSKNPCPatrolWindow Window;Window.StartHour=static_cast<float>(Start);Window.EndHour=static_cast<float>(End);
   NewSchedule.Add(Window);
  }
  PatrolWaypointsCm=MoveTemp(NewWaypoints);PatrolSchedule=MoveTemp(NewSchedule);
  return true;
 }
 return false;
}

float ASKNPCCharacter::ComputePatrolSpeedScale(float Rain01,float FlowSpeedCmPerSec)
{
 if(!FMath::IsFinite(Rain01)||!FMath::IsFinite(FlowSpeedCmPerSec))return 1.f;
 return FMath::Clamp(1.f-0.25f*FMath::Clamp(Rain01,0.f,1.f)-
  0.15f*(FMath::Clamp(FlowSpeedCmPerSec,0.f,300.f)/300.f),0.5f,1.f);
}

void ASKNPCCharacter::BeginInteraction(){PatrolState=ESKNPCPatrolState::Interacting;}
void ASKNPCCharacter::EndInteraction(){if(PatrolState==ESKNPCPatrolState::Interacting)PatrolState=ESKNPCPatrolState::Idle;}

void ASKNPCCharacter::Tick(float DeltaSeconds)
{
 Super::Tick(DeltaSeconds);
 if(PatrolState==ESKNPCPatrolState::Interacting||PatrolWaypointsCm.IsEmpty()||PatrolSchedule.IsEmpty())return;
 APlayerController* PC=GetWorld()?GetWorld()->GetFirstPlayerController():nullptr;
 APawn* Player=PC?PC->GetPawn():nullptr;
 if(!Player||FVector::DistSquared(Player->GetActorLocation(),GetActorLocation())>
    FMath::Square(PatrolActivationDistanceCm)){PatrolState=ESKNPCPatrolState::Idle;return;}
 float Hour=7.f;
 float Rain01=0.f;
 for(TActorIterator<ASKDayWeatherManager> It(GetWorld());It;++It)
 {
  Hour=FMath::Fmod(FMath::Max(0.f,It->DayMinutes),1440.f)/60.f;
  Rain01=(It->Weather==ESKWeather::Hujan||It->Weather==ESKWeather::HujanLebat)?1.f:0.f;
  break;
 }
 bool bScheduled=false;
 for(const FSKNPCPatrolWindow& Window:PatrolSchedule)
  if(Hour>=Window.StartHour&&Hour<Window.EndHour){bScheduled=true;break;}
 if(!bScheduled){PatrolState=ESKNPCPatrolState::Idle;return;}
 if(FVector::DistSquared(Player->GetActorLocation(),GetActorLocation())<=FMath::Square(InteractionRadiusCm))
 {PatrolState=ESKNPCPatrolState::Idle;return;}
 int32& Index=PatrolIndex;
 const FVector Target=PatrolWaypointsCm[Index%PatrolWaypointsCm.Num()];
 FVector Direction=Target-GetActorLocation();
 Direction.Z=0.f;
 if(Direction.SizeSquared()<=FMath::Square(100.f)){Index=(Index+1)%PatrolWaypointsCm.Num();PatrolState=ESKNPCPatrolState::Idle;return;}
 float FlowSpeed=0.f;
 if(const UWorld* World=GetWorld())
  if(const USKRiverFlowFieldSubsystem* Flow=World->GetSubsystem<USKRiverFlowFieldSubsystem>())
   FlowSpeed=Flow->SampleRiver(GetActorLocation()).FlowVelocityCmPerSec.Size();
 if(UCharacterMovementComponent* Movement=GetCharacterMovement())
  Movement->MaxWalkSpeed=PatrolSpeedCmPerSec*ComputePatrolSpeedScale(Rain01,FlowSpeed);
 AddMovementInput(Direction.GetSafeNormal());
 PatrolState=ESKNPCPatrolState::Walking;
}

FText ASKNPCCharacter::GreetingForHour(float H) const{if(Profile.Greetings.Num()==0)return FText::FromString(TEXT("Selamat datang di kampung sungai."));int32 I=(H<11.f?0:(H<17.f?1:2))%Profile.Greetings.Num();return Profile.Greetings[I];}
bool ASKNPCCharacter::IsMarketOpen(float H) const{return Profile.Role==ESKNPCRole::Pengepul&&H>=5.f&&H<=11.f;}
