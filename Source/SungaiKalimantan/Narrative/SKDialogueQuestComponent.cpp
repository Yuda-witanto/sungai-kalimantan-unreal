#include "Narrative/SKDialogueQuestComponent.h"
#include "SKInventoryComponent.h"
#include "Engine/GameInstance.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "System/SKRuntimeDataSubsystem.h"
#include "System/SKLocalizationAccessibilityComponent.h"
#include "Economy/SKReputationMarketEventComponent.h"
#include "SungaiKalimantan.h"
static FSKDialogueQuest Q(FName Id,const TCHAR* T,FName Npc,FName Sp,int32 C,int32 Rp,int32 XP,
 const TCHAR* Offer,const TCHAR* Prog,const TCHAR* Done,const TCHAR* LowRep=nullptr,const TCHAR* HighRep=nullptr){
 FSKDialogueQuest q;q.Id=Id;q.Title=FText::FromString(T);q.GiverNpc=Npc;q.RequiredSpecies=Sp;
 q.RequiredCount=C;q.RewardRupiah=Rp;q.RewardXP=XP;q.OfferLines.Add(FText::FromString(Offer));
 q.ProgressLines.Add(FText::FromString(Prog));q.CompleteLines.Add(FText::FromString(Done));
 if(LowRep)q.LowReputationLines.Add(FText::FromString(LowRep));
 if(HighRep)q.HighReputationLines.Add(FText::FromString(HighRep));
 return q;}
static FString NormalizeSpeciesId(FName Id)
{
 FString Value=Id.ToString();
 Value.ToLowerInline();
 Value.ReplaceInline(TEXT("_"),TEXT(""));
 Value.ReplaceInline(TEXT("-"),TEXT(""));
 return Value;
}
USKDialogueQuestComponent::USKDialogueQuestComponent(){
 Quests.Add(Q("quest_baung_malam",TEXT("Baung Lubuk Malam"),"nenek_rumi","baung",2,75000,60,
  TEXT("Baung naik selepas hujan di lubuk dalam. Bawakan dua ekor, Nak."),
  TEXT("Lubuknya di hilir akar besar. Sabar, jangan berisik di perahu."),
  TEXT("Nah, ini baung sungguhan. Ambil upahmu."),
  TEXT("Sungai perlu dijaga dulu sebelum aku menitipkan hasil.")));
 Quests.Add(Q("quest_kepiting_bakau",TEXT("Kepiting Bakau Pagi"),"mak_sari","KepitingBakau",3,90000,70,
  TEXT("Warung perlu tiga kepiting bakau sebelum pasar ramai."),
  TEXT("Pasang bubu dekat lumpur bakau saat air mulai surut."),
  TEXT("Segar semua. Besok pelanggan pasti datang.")));
 Quests.Add(Q("quest_udang_galah",TEXT("Udang Galah Pengepul"),"pak_darma","UdangGalah",5,150000,100,
  TEXT("Pengepul kota minta lima udang galah capit biru."),
  TEXT("Bubu di lubuk tenang lebih baik daripada arus deras."),
  TEXT("Capitnya panjang, harga bagus. Kerja rapi."),nullptr,
  TEXT("Kualitas tangkapanmu dipercaya pasar; upah ini untuk hasil yang terjaga.")));
 FSKDialogueQuestObjective Objective;
 Objective.SpeciesId=TEXT("baung");Objective.RequiredCount=2;Quests[0].Objectives.Add(Objective);
 Objective.SpeciesId=TEXT("KepitingBakau");Objective.RequiredCount=3;Quests[1].Objectives.Add(Objective);
 Objective.SpeciesId=TEXT("UdangGalah");Objective.RequiredCount=5;Quests[2].Objectives.Add(Objective);
 Quests[1].PrerequisiteIds.Add(Quests[0].Id);
 Quests[2].PrerequisiteIds.Add(Quests[1].Id);
 Quests[1].State=ESKDialogueQuestState::Locked;
 Quests[2].State=ESKDialogueQuestState::Locked;
}

void USKDialogueQuestComponent::BeginPlay()
{
 Super::BeginPlay();
 if(UGameInstance* GI=GetWorld()?GetWorld()->GetGameInstance():nullptr)
  if(USKRuntimeDataSubsystem* Data=GI->GetSubsystem<USKRuntimeDataSubsystem>())
  {
   FString Json;
   FString NpcJson;
   if(Data->GetDocument(TEXT("quests"),Json)&&
      (!Data->GetDocument(TEXT("npcs"),NpcJson)||!LoadQuestsJson(Json,NpcJson)))
    UE_LOG(LogSungai,Warning,TEXT("Quest data schema invalid; retaining built-in quest defaults"));
  }
}

bool USKDialogueQuestComponent::LoadQuestsJson(const FString& Json,const FString& NpcJson)
{
 TSharedPtr<FJsonObject> Root;
 if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Json),Root)||!Root.IsValid())return false;
 const TArray<TSharedPtr<FJsonValue>>* Records=nullptr;
 if(!Root->TryGetArrayField(TEXT("quests"),Records)||!Records||Records->Num()==0)return false;
 TSet<FName> NpcIds;
 if(!NpcJson.IsEmpty())
 {
  TSharedPtr<FJsonValue> NpcRoot;
  const TArray<TSharedPtr<FJsonValue>>* NpcRecords=nullptr;
  if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(NpcJson),NpcRoot)||!NpcRoot.IsValid()||
     !NpcRoot->TryGetArray(NpcRecords)||!NpcRecords||NpcRecords->Num()==0)return false;
  for(const TSharedPtr<FJsonValue>& NpcValue:*NpcRecords)
  {
   const TSharedPtr<FJsonObject> Npc=NpcValue.IsValid()?NpcValue->AsObject():nullptr;
   FString NpcId;
   if(!Npc.IsValid()||!Npc->TryGetStringField(TEXT("id"),NpcId)||NpcId.IsEmpty()||NpcIds.Contains(FName(*NpcId)))return false;
   NpcIds.Add(FName(*NpcId));
  }
 }
 TArray<FSKDialogueQuest> Parsed;
 TSet<FName> Ids;
 for(const TSharedPtr<FJsonValue>& Value:*Records)
 {
  const TSharedPtr<FJsonObject> Record=Value.IsValid()?Value->AsObject():nullptr;
  if(!Record.IsValid())return false;
  FString Id,Giver,Species,Title;
  double Count=0,Reward=0,XP=0,RewardReputation=1;
  if(!Record->TryGetStringField(TEXT("id"),Id)||Id.TrimStartAndEnd().IsEmpty()||
     !Record->TryGetStringField(TEXT("giver"),Giver)||Giver.TrimStartAndEnd().IsEmpty()||
     !Record->TryGetStringField(TEXT("species"),Species)||Species.TrimStartAndEnd().IsEmpty()||
     !Record->TryGetNumberField(TEXT("count"),Count)||!FMath::IsFinite(Count)||Count<1||Count>MAX_int32||FMath::FloorToDouble(Count)!=Count||
     !Record->TryGetNumberField(TEXT("reward_rupiah"),Reward)||!FMath::IsFinite(Reward)||Reward<0||Reward>MAX_int32||FMath::FloorToDouble(Reward)!=Reward||
     !Record->TryGetNumberField(TEXT("reward_xp"),XP)||!FMath::IsFinite(XP)||XP<0||XP>MAX_int32||FMath::FloorToDouble(XP)!=XP)return false;
  if(Record->HasField(TEXT("reward_reputation"))&&
     (!Record->TryGetNumberField(TEXT("reward_reputation"),RewardReputation)||!FMath::IsFinite(RewardReputation)||
      RewardReputation<-100||RewardReputation>100||FMath::FloorToDouble(RewardReputation)!=RewardReputation))return false;
  FSKDialogueQuest Quest;Quest.Id=FName(*Id);Quest.GiverNpc=FName(*Giver);
  Quest.RequiredSpecies=FName(*Species);Quest.RequiredCount=static_cast<int32>(Count);
  Quest.RewardRupiah=static_cast<int32>(Reward);Quest.RewardXP=static_cast<int32>(XP);
  Quest.RewardReputation=static_cast<int32>(RewardReputation);
  FString Village;
  if(Record->HasField(TEXT("reputation_village")))
  {
   if(!Record->TryGetStringField(TEXT("reputation_village"),Village)||Village.TrimStartAndEnd().IsEmpty())return false;
   Quest.ReputationVillage=FName(*Village);
  }
  Record->TryGetStringField(TEXT("title"),Title);Quest.Title=FText::FromString(Title);
  FString TitleEn;
  if(Record->TryGetStringField(TEXT("title_en"),TitleEn)&&!TitleEn.TrimStartAndEnd().IsEmpty())Quest.TitleEn=FText::FromString(TitleEn);
  if(Quest.Id.IsNone()||Ids.Contains(Quest.Id)||(!NpcJson.IsEmpty()&&!NpcIds.Contains(Quest.GiverNpc)))return false;
  Ids.Add(Quest.Id);
  const TSharedPtr<FJsonObject>* Dialogue=nullptr;
  if(!Record->TryGetObjectField(TEXT("dialogue"),Dialogue)||!Dialogue||!Dialogue->IsValid())return false;
  const TCHAR* LineKeys[]={TEXT("offer"),TEXT("progress"),TEXT("complete")};
  TArray<FText>* LineArrays[]={&Quest.OfferLines,&Quest.ProgressLines,&Quest.CompleteLines};
  for(int32 Index=0;Index<3;++Index)
  {
   FString Line;
   if(!(*Dialogue)->TryGetStringField(LineKeys[Index],Line)||Line.TrimStartAndEnd().IsEmpty())return false;
   LineArrays[Index]->Add(FText::FromString(Line));
  }
  for(const TCHAR* OptionalKey:{TEXT("low_reputation"),TEXT("high_reputation")})
  {
   FString Line;
   if((*Dialogue)->TryGetStringField(OptionalKey,Line))
   {
    if(Line.TrimStartAndEnd().IsEmpty())return false;
    (FCString::Stricmp(OptionalKey,TEXT("low_reputation"))==0?Quest.LowReputationLines:Quest.HighReputationLines).Add(FText::FromString(Line));
   }
  }
  const TSharedPtr<FJsonObject>* EnglishDialogue=nullptr;
  if(Record->TryGetObjectField(TEXT("dialogue_en"),EnglishDialogue)&&EnglishDialogue&&EnglishDialogue->IsValid())
  {
   const TCHAR* Keys[]={TEXT("offer"),TEXT("progress"),TEXT("complete")};
   TArray<FText>* Lines[]={&Quest.OfferLinesEn,&Quest.ProgressLinesEn,&Quest.CompleteLinesEn};
   for(int32 Index=0;Index<UE_ARRAY_COUNT(Keys);++Index)
   {
    FString Line;
    if(!(*EnglishDialogue)->TryGetStringField(Keys[Index],Line)||Line.TrimStartAndEnd().IsEmpty())return false;
    Lines[Index]->Add(FText::FromString(Line));
   }
   FString Low,High;
   if((*EnglishDialogue)->TryGetStringField(TEXT("low_reputation"),Low))
   {
    if(Low.TrimStartAndEnd().IsEmpty())return false;
    Quest.LowReputationLinesEn.Add(FText::FromString(Low));
   }
   if((*EnglishDialogue)->TryGetStringField(TEXT("high_reputation"),High))
   {
    if(High.TrimStartAndEnd().IsEmpty())return false;
    Quest.HighReputationLinesEn.Add(FText::FromString(High));
   }
  }
  const TArray<TSharedPtr<FJsonValue>>* Prerequisites=nullptr;
  const bool bHasPrerequisites=Record->HasField(TEXT("prerequisites"));
  if(bHasPrerequisites&&!Record->TryGetArrayField(TEXT("prerequisites"),Prerequisites))return false;
  if(Prerequisites)
  {
   for(const TSharedPtr<FJsonValue>& Prerequisite:*Prerequisites)
   {
    if(!Prerequisite.IsValid()||Prerequisite->Type!=EJson::String)return false;
    const FName PrerequisiteId(*Prerequisite->AsString());
    if(PrerequisiteId.IsNone()||PrerequisiteId==Quest.Id||Quest.PrerequisiteIds.Contains(PrerequisiteId))return false;
    Quest.PrerequisiteIds.Add(PrerequisiteId);
   }
  }
  const TArray<TSharedPtr<FJsonValue>>* Objectives=nullptr;
  const bool bHasObjectives=Record->HasField(TEXT("objectives"));
  if(bHasObjectives&&!Record->TryGetArrayField(TEXT("objectives"),Objectives))return false;
  if(Objectives)
  {
   if(Objectives->Num()==0)return false;
   for(const TSharedPtr<FJsonValue>& ObjectiveValue:*Objectives)
   {
    const TSharedPtr<FJsonObject> ObjectiveRecord=ObjectiveValue.IsValid()?ObjectiveValue->AsObject():nullptr;
    FString ObjectiveSpecies;double ObjectiveCount=0;
    if(!ObjectiveRecord.IsValid()||!ObjectiveRecord->TryGetStringField(TEXT("species"),ObjectiveSpecies)||
       ObjectiveSpecies.TrimStartAndEnd().IsEmpty()||!ObjectiveRecord->TryGetNumberField(TEXT("count"),ObjectiveCount)||
       !FMath::IsFinite(ObjectiveCount)||ObjectiveCount<1||ObjectiveCount>MAX_int32||FMath::FloorToDouble(ObjectiveCount)!=ObjectiveCount)return false;
    FSKDialogueQuestObjective Objective;Objective.SpeciesId=FName(*ObjectiveSpecies);
    Objective.RequiredCount=static_cast<int32>(ObjectiveCount);Quest.Objectives.Add(Objective);
    double MinRain=0,MinFlow=0,MaxFlow=300;
    if(ObjectiveRecord->HasField(TEXT("min_rain_01"))&&
       (!ObjectiveRecord->TryGetNumberField(TEXT("min_rain_01"),MinRain)||!FMath::IsFinite(MinRain)||MinRain<0||MinRain>1))return false;
    if(ObjectiveRecord->HasField(TEXT("min_flow_cm_s"))&&
       (!ObjectiveRecord->TryGetNumberField(TEXT("min_flow_cm_s"),MinFlow)||!FMath::IsFinite(MinFlow)||MinFlow<0||MinFlow>300))return false;
    if(ObjectiveRecord->HasField(TEXT("max_flow_cm_s"))&&
       (!ObjectiveRecord->TryGetNumberField(TEXT("max_flow_cm_s"),MaxFlow)||!FMath::IsFinite(MaxFlow)||MaxFlow<0||MaxFlow>300))return false;
    if(MinFlow>MaxFlow)return false;
    Quest.Objectives.Last().MinRain01=static_cast<float>(MinRain);
    Quest.Objectives.Last().MinFlowSpeedCmPerSec=static_cast<float>(MinFlow);
    Quest.Objectives.Last().MaxFlowSpeedCmPerSec=static_cast<float>(MaxFlow);
   }
  }
  else
  {
   FSKDialogueQuestObjective Objective;Objective.SpeciesId=Quest.RequiredSpecies;Objective.RequiredCount=Quest.RequiredCount;
   Quest.Objectives.Add(Objective);
  }
  Quest.State=Quest.PrerequisiteIds.IsEmpty()?ESKDialogueQuestState::Available:ESKDialogueQuestState::Locked;
  Parsed.Add(MoveTemp(Quest));
 }
 for(const FSKDialogueQuest& Quest:Parsed)
  for(const FName Prerequisite:Quest.PrerequisiteIds)
   if(!Ids.Contains(Prerequisite))return false;
 TSet<FName> Resolved;
 while(Resolved.Num()<Parsed.Num())
 {
  bool bAdded=false;
  for(const FSKDialogueQuest& Quest:Parsed)
  {
   if(Resolved.Contains(Quest.Id))continue;
   bool bReady=true;
   for(const FName Prerequisite:Quest.PrerequisiteIds)if(!Resolved.Contains(Prerequisite))bReady=false;
   if(bReady){Resolved.Add(Quest.Id);bAdded=true;}
  }
  if(!bAdded)return false;
 }
 Quests=MoveTemp(Parsed);
 return true;
}
void USKDialogueQuestComponent::SetEnvironmentalConditions(float Rain01,float FlowSpeedCmPerSec)
{
 if(!FMath::IsFinite(Rain01)||!FMath::IsFinite(FlowSpeedCmPerSec))return;
 CurrentRain01=FMath::Clamp(Rain01,0.f,1.f);
 CurrentFlowSpeedCmPerSec=FMath::Clamp(FlowSpeedCmPerSec,0.f,300.f);
}
FSKDialogueQuest* USKDialogueQuestComponent::Find(FName Id){for(auto&q:Quests)if(q.Id==Id)return&q;return nullptr;}
const FSKDialogueQuest* USKDialogueQuestComponent::Find(FName Id)const{for(const auto&q:Quests)if(q.Id==Id)return&q;return nullptr;}
bool USKDialogueQuestComponent::AcceptQuest(FName Id){auto*q=Find(Id);
 if(!q||q->RequiredCount<=0||q->RewardRupiah<0||q->RewardXP<0||
    q->State!=ESKDialogueQuestState::Available)return false;
 for(const FName Prerequisite:q->PrerequisiteIds)
  if(StateOf(Prerequisite)!=ESKDialogueQuestState::Completed)return false;
 const FText Offer=NextLine(Id);
 q->State=ESKDialogueQuestState::Active;
 OnDialogueLine.Broadcast(q->GiverNpc,Offer);OnQuestChanged.Broadcast();return true;}
int32 USKDialogueQuestComponent::RecordCatch(FName Species,int32 Count){int32 Changed=0;
 if(Species.IsNone()||Count<=0)return 0;
 for(auto&q:Quests)if(q.State==ESKDialogueQuestState::Active){
  int64 Remaining=Count;bool bProgressed=false;
  while(Remaining>0&&q.ObjectiveIndex<q.Objectives.Num())
  {
   const FSKDialogueQuestObjective& Objective=q.Objectives[q.ObjectiveIndex];
   if(NormalizeSpeciesId(Objective.SpeciesId)!=NormalizeSpeciesId(Species)||Objective.RequiredCount<=0||q.Progress<0||
      q.Progress>=Objective.RequiredCount||CurrentRain01<Objective.MinRain01||
      CurrentFlowSpeedCmPerSec<Objective.MinFlowSpeedCmPerSec||
      CurrentFlowSpeedCmPerSec>Objective.MaxFlowSpeedCmPerSec)break;
   const int32 Added=static_cast<int32>(FMath::Min<int64>(Remaining,Objective.RequiredCount-q.Progress));
   q.Progress+=Added;Remaining-=Added;bProgressed=true;
   if(q.Progress==Objective.RequiredCount)
   {
    ++q.ObjectiveIndex;
    if(q.ObjectiveIndex>=q.Objectives.Num())
    {
     q.ObjectiveIndex=q.Objectives.Num();
     q.Progress=Objective.RequiredCount;
     q.State=ESKDialogueQuestState::ReadyToClaim;
     break;
    }
    q.Progress=0;
   }
  }
  if(bProgressed){++Changed;OnDialogueLine.Broadcast(q.GiverNpc,NextLine(q.Id));}
 }
 if(Changed>0)OnQuestChanged.Broadcast();
 return Changed;}
bool USKDialogueQuestComponent::ClaimQuest(FName Id,int32& Rp,int32& XP){Rp=0;XP=0;auto*q=Find(Id);
 if(!q||q->RequiredCount<=0||q->RewardRupiah<0||q->RewardXP<0||
    q->RewardReputation<-100||q->RewardReputation>100||q->ReputationVillage.IsNone()||
    q->State!=ESKDialogueQuestState::ReadyToClaim)return false;
 Rp=q->RewardRupiah;XP=q->RewardXP;q->State=ESKDialogueQuestState::Completed;
 for(FSKDialogueQuest& Next:Quests)
  if(Next.State==ESKDialogueQuestState::Locked&&Next.PrerequisiteIds.Contains(Id))
  {
   bool bReady=true;
   for(const FName Prerequisite:Next.PrerequisiteIds)
    if(StateOf(Prerequisite)!=ESKDialogueQuestState::Completed)bReady=false;
   if(bReady)Next.State=ESKDialogueQuestState::Available;
  }
 OnQuestChanged.Broadcast();
 return true;}
FText USKDialogueQuestComponent::NextLine(FName Id)const{const auto*q=Find(Id);if(!q)return FText::GetEmpty();
 const USKLocalizationAccessibilityComponent* Localization=GetOwner()?GetOwner()->FindComponentByClass<USKLocalizationAccessibilityComponent>():nullptr;
 const bool bEnglish=Localization&&Localization->Language==TEXT("en");
 const TArray<FText>& Offers=bEnglish&&!q->OfferLinesEn.IsEmpty()?q->OfferLinesEn:q->OfferLines;
 const TArray<FText>& Progress=bEnglish&&!q->ProgressLinesEn.IsEmpty()?q->ProgressLinesEn:q->ProgressLines;
 const TArray<FText>& Complete=bEnglish&&!q->CompleteLinesEn.IsEmpty()?q->CompleteLinesEn:q->CompleteLines;
 if(q->State==ESKDialogueQuestState::Locked)return FText::GetEmpty();
 if(q->State==ESKDialogueQuestState::Available){
  if(Offers.Num())return Offers[0];
  if(Progress.Num())return Progress[0];
  return Complete.Num()?Complete[0]:FText::GetEmpty();}
 if(q->State==ESKDialogueQuestState::Active){
  if(Progress.Num())return Progress[0];
  if(Offers.Num())return Offers[0];
  return Complete.Num()?Complete[0]:FText::GetEmpty();}
 if(Complete.Num())return Complete[0];
 if(Progress.Num())return Progress[0];
 return Offers.Num()?Offers[0]:FText::GetEmpty();}
FText USKDialogueQuestComponent::NextLineForReputation(FName Id,int32 Reputation)const{
 const FSKDialogueQuest* Qst=Find(Id);if(!Qst)return FText::GetEmpty();
 const USKLocalizationAccessibilityComponent* Localization=GetOwner()?GetOwner()->FindComponentByClass<USKLocalizationAccessibilityComponent>():nullptr;
 const bool bEnglish=Localization&&Localization->Language==TEXT("en");
 const TArray<FText>& Low=bEnglish&&!Qst->LowReputationLinesEn.IsEmpty()?Qst->LowReputationLinesEn:Qst->LowReputationLines;
 const TArray<FText>& High=bEnglish&&!Qst->HighReputationLinesEn.IsEmpty()?Qst->HighReputationLinesEn:Qst->HighReputationLines;
 if(Qst->ReputationThreshold>0&&Reputation<=-Qst->ReputationThreshold&&Low.Num())return Low[0];
 if(Qst->ReputationThreshold>0&&Reputation>=Qst->ReputationThreshold&&High.Num())return High[0];
 return NextLine(Id);
}
bool USKDialogueQuestComponent::ClaimQuestReward(FName Id,USKInventoryComponent* Inventory,int32& OutXP){
 OutXP=0;FSKDialogueQuest* Quest=Find(Id);
 if(!Inventory||Inventory->MoneyRupiah<0||!Quest||Quest->RewardRupiah<0||
    Quest->RewardReputation<-100||Quest->RewardReputation>100||Quest->ReputationVillage.IsNone()||
    Quest->RewardRupiah>MAX_int32-Inventory->MoneyRupiah)return false;
 int32 Rupiah=0,XP=0;if(!ClaimQuest(Id,Rupiah,XP))return false;
 Inventory->MoneyRupiah+=Rupiah;
 if(USKReputationMarketEventComponent* Reputation=Inventory->GetOwner()?
    Inventory->GetOwner()->FindComponentByClass<USKReputationMarketEventComponent>():nullptr)
  Reputation->AddReputation(Quest->ReputationVillage,Quest->RewardReputation);
 OutXP=XP;OnDialogueLine.Broadcast(Quest->GiverNpc,NextLine(Id));OnQuestRewardClaimed.Broadcast(Id);return true;
}
ESKDialogueQuestState USKDialogueQuestComponent::StateOf(FName Id)const{const auto*q=Find(Id);
 return q?q->State:ESKDialogueQuestState::Locked;}
FText USKDialogueQuestComponent::GetTrackerText()const{
 const USKLocalizationAccessibilityComponent* Localization=GetOwner()?GetOwner()->FindComponentByClass<USKLocalizationAccessibilityComponent>():nullptr;
 const bool bEnglish=Localization&&Localization->Language==TEXT("en");
 for(const FSKDialogueQuest& Quest:Quests)
 {
  if(Quest.State!=ESKDialogueQuestState::Active&&Quest.State!=ESKDialogueQuestState::ReadyToClaim)continue;
  const FText Title=bEnglish&&!Quest.TitleEn.IsEmpty()?Quest.TitleEn:Quest.Title;
  if(Quest.State==ESKDialogueQuestState::ReadyToClaim)
   return FText::Format(Localization?Localization->Localize(TEXT("quest_ready")):FText::FromString(TEXT("{0}: siap diklaim")),Title);
  const int32 Index=FMath::Clamp(Quest.ObjectiveIndex,0,FMath::Max(0,Quest.Objectives.Num()-1));
  const FSKDialogueQuestObjective* Objective=Quest.Objectives.IsValidIndex(Index)?&Quest.Objectives[Index]:nullptr;
  const FName Species=Objective?Objective->SpeciesId:Quest.RequiredSpecies;
  const int32 Required=Objective?Objective->RequiredCount:Quest.RequiredCount;
  return FText::Format(Localization?Localization->Localize(TEXT("quest_progress")):FText::FromString(TEXT("{0}: {1} {2}/{3}")),
   Title,FText::FromName(Species),FText::AsNumber(Quest.Progress),FText::AsNumber(Required));
 }
 for(const FSKDialogueQuest& Quest:Quests)
  if(Quest.State==ESKDialogueQuestState::Available)
   return FText::Format(Localization?Localization->Localize(TEXT("quest_available")):FText::FromString(TEXT("Tersedia: {0}")),
    bEnglish&&!Quest.TitleEn.IsEmpty()?Quest.TitleEn:Quest.Title);
 return FText::GetEmpty();
}
TArray<FSKDialogueQuestSaveState> USKDialogueQuestComponent::GetSaveState()const{
 TArray<FSKDialogueQuestSaveState> Result;Result.Reserve(Quests.Num());
 for(const FSKDialogueQuest& Quest:Quests){
  FSKDialogueQuestSaveState State;State.Id=Quest.Id;State.State=Quest.State;State.Progress=Quest.Progress;
  State.ObjectiveIndex=Quest.ObjectiveIndex;
  Result.Add(State);
 }
 return Result;
}
bool USKDialogueQuestComponent::CanRestoreSaveState(const TArray<FSKDialogueQuestSaveState>& SaveState,bool bLegacyFormat)const{
 if(SaveState.Num()!=Quests.Num())return false;
 TSet<FName> Seen;
 for(const FSKDialogueQuestSaveState& State:SaveState){
  const FSKDialogueQuest* Quest=Find(State.Id);
  if(!Quest||Seen.Contains(State.Id)||static_cast<uint8>(State.State)>static_cast<uint8>(ESKDialogueQuestState::Completed)||
     Quest->RequiredCount<=0||Quest->RewardRupiah<0||Quest->RewardXP<0||
     State.Progress<0||(!bLegacyFormat&&(State.ObjectiveIndex<0||State.ObjectiveIndex>Quest->Objectives.Num()))||
     (bLegacyFormat&&State.Progress>Quest->RequiredCount)||
     ((State.State==ESKDialogueQuestState::Locked||State.State==ESKDialogueQuestState::Available)&&State.Progress!=0)||
     (!bLegacyFormat&&State.State==ESKDialogueQuestState::Active&&State.ObjectiveIndex>=Quest->Objectives.Num())||
     ((State.State==ESKDialogueQuestState::ReadyToClaim||State.State==ESKDialogueQuestState::Completed)&&
      !bLegacyFormat&&(Quest->Objectives.IsEmpty()||State.ObjectiveIndex!=Quest->Objectives.Num()||
       State.Progress!=Quest->Objectives.Last().RequiredCount)))
   return false;
  if(!bLegacyFormat&&State.ObjectiveIndex<Quest->Objectives.Num())
  {
   const FSKDialogueQuestObjective& Objective=Quest->Objectives[State.ObjectiveIndex];
   if(Objective.SpeciesId.IsNone()||Objective.RequiredCount<=0||State.Progress>Objective.RequiredCount)return false;
  }
  Seen.Add(State.Id);
 }
 if(!bLegacyFormat)
  for(const FSKDialogueQuestSaveState& State:SaveState)
  {
   const FSKDialogueQuest* Quest=Find(State.Id);
   bool bPrerequisitesComplete=true;
   for(const FName Prerequisite:Quest->PrerequisiteIds)
   {
    bool bComplete=false;
    for(const FSKDialogueQuestSaveState& Candidate:SaveState)
     if(Candidate.Id==Prerequisite&&Candidate.State==ESKDialogueQuestState::Completed)bComplete=true;
    bPrerequisitesComplete=bPrerequisitesComplete&&bComplete;
   }
   if((State.State==ESKDialogueQuestState::Active||State.State==ESKDialogueQuestState::ReadyToClaim||
       State.State==ESKDialogueQuestState::Completed)&&!bPrerequisitesComplete)return false;
   if((State.State==ESKDialogueQuestState::Available||State.State==ESKDialogueQuestState::Locked)&&
      !Quest->PrerequisiteIds.IsEmpty()&&State.State==ESKDialogueQuestState::Available&&!bPrerequisitesComplete)return false;
  }
 return true;
}
bool USKDialogueQuestComponent::RestoreSaveState(const TArray<FSKDialogueQuestSaveState>& SaveState,bool bLegacyFormat){
 if(!CanRestoreSaveState(SaveState,bLegacyFormat))return false;
 for(const FSKDialogueQuestSaveState& State:SaveState){
  FSKDialogueQuest* Quest=Find(State.Id);Quest->State=State.State;Quest->Progress=State.Progress;
  Quest->ObjectiveIndex=State.ObjectiveIndex;
  if(bLegacyFormat)
  {
   Quest->ObjectiveIndex=0;
   if(State.State==ESKDialogueQuestState::ReadyToClaim||State.State==ESKDialogueQuestState::Completed)
   {
    Quest->ObjectiveIndex=Quest->Objectives.Num();
    if(Quest->Objectives.Num()>0)Quest->Progress=Quest->Objectives.Last().RequiredCount;
   }
   else if(State.State==ESKDialogueQuestState::Active)
   {
    int32 Remaining=State.Progress;
    while(Quest->ObjectiveIndex<Quest->Objectives.Num()&&
       NormalizeSpeciesId(Quest->Objectives[Quest->ObjectiveIndex].SpeciesId)==NormalizeSpeciesId(Quest->RequiredSpecies)&&
       Remaining>=Quest->Objectives[Quest->ObjectiveIndex].RequiredCount)
    {
     Remaining-=Quest->Objectives[Quest->ObjectiveIndex].RequiredCount;
     ++Quest->ObjectiveIndex;
    }
    if(Quest->ObjectiveIndex<Quest->Objectives.Num())Quest->Progress=Remaining;
    else{Quest->State=ESKDialogueQuestState::ReadyToClaim;Quest->Progress=Quest->Objectives.Last().RequiredCount;}
   }
  }
  else
  if((State.State==ESKDialogueQuestState::ReadyToClaim||State.State==ESKDialogueQuestState::Completed)&&Quest->ObjectiveIndex==0)
  {
   Quest->ObjectiveIndex=Quest->Objectives.Num();
   if(Quest->Objectives.Num()>0)Quest->Progress=Quest->Objectives.Last().RequiredCount;
  }
 }
 OnQuestChanged.Broadcast();
 return true;
}
void USKDialogueQuestComponent::ResetSaveState(){
 for(FSKDialogueQuest& Quest:Quests){Quest.State=Quest.PrerequisiteIds.IsEmpty()?ESKDialogueQuestState::Available:ESKDialogueQuestState::Locked;Quest.Progress=0;Quest.ObjectiveIndex=0;}
 OnQuestChanged.Broadcast();
}
