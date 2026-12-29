#include "Narrative/SKDialogueQuestComponent.h"
#include "SKInventoryComponent.h"
static FSKDialogueQuest Q(FName Id,const TCHAR* T,FName Npc,FName Sp,int32 C,int32 Rp,int32 XP,
 const TCHAR* Offer,const TCHAR* Prog,const TCHAR* Done,const TCHAR* LowRep=nullptr,const TCHAR* HighRep=nullptr){
 FSKDialogueQuest q;q.Id=Id;q.Title=FText::FromString(T);q.GiverNpc=Npc;q.RequiredSpecies=Sp;
 q.RequiredCount=C;q.RewardRupiah=Rp;q.RewardXP=XP;q.OfferLines.Add(FText::FromString(Offer));
 q.ProgressLines.Add(FText::FromString(Prog));q.CompleteLines.Add(FText::FromString(Done));
 if(LowRep)q.LowReputationLines.Add(FText::FromString(LowRep));
 if(HighRep)q.HighReputationLines.Add(FText::FromString(HighRep));
 return q;}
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
}
FSKDialogueQuest* USKDialogueQuestComponent::Find(FName Id){for(auto&q:Quests)if(q.Id==Id)return&q;return nullptr;}
const FSKDialogueQuest* USKDialogueQuestComponent::Find(FName Id)const{for(const auto&q:Quests)if(q.Id==Id)return&q;return nullptr;}
bool USKDialogueQuestComponent::AcceptQuest(FName Id){auto*q=Find(Id);
 if(!q||q->RequiredCount<=0||q->RewardRupiah<0||q->RewardXP<0||
    q->State!=ESKDialogueQuestState::Available)return false;q->State=ESKDialogueQuestState::Active;return true;}
int32 USKDialogueQuestComponent::RecordCatch(FName Species,int32 Count){int32 Changed=0;
 if(Species.IsNone()||Count<=0)return 0;
 for(auto&q:Quests)if(q.State==ESKDialogueQuestState::Active&&q.RequiredSpecies==Species){
  if(q.RequiredCount<=0||q.Progress<0||q.Progress>=q.RequiredCount)continue;
  q.Progress=static_cast<int32>(FMath::Min<int64>(q.RequiredCount,static_cast<int64>(q.Progress)+Count));Changed++;
  if(q.Progress>=q.RequiredCount)q.State=ESKDialogueQuestState::ReadyToClaim;}
 return Changed;}
bool USKDialogueQuestComponent::ClaimQuest(FName Id,int32& Rp,int32& XP){Rp=0;XP=0;auto*q=Find(Id);
 if(!q||q->RequiredCount<=0||q->RewardRupiah<0||q->RewardXP<0||
    q->State!=ESKDialogueQuestState::ReadyToClaim)return false;
 Rp=q->RewardRupiah;XP=q->RewardXP;q->State=ESKDialogueQuestState::Completed;return true;}
FText USKDialogueQuestComponent::NextLine(FName Id)const{const auto*q=Find(Id);if(!q)return FText::GetEmpty();
 if(q->State==ESKDialogueQuestState::Locked)return FText::GetEmpty();
 if(q->State==ESKDialogueQuestState::Available){
  if(q->OfferLines.Num())return q->OfferLines[0];
  if(q->ProgressLines.Num())return q->ProgressLines[0];
  return q->CompleteLines.Num()?q->CompleteLines[0]:FText::GetEmpty();}
 if(q->State==ESKDialogueQuestState::Active){
  if(q->ProgressLines.Num())return q->ProgressLines[0];
  if(q->OfferLines.Num())return q->OfferLines[0];
  return q->CompleteLines.Num()?q->CompleteLines[0]:FText::GetEmpty();}
 if(q->CompleteLines.Num())return q->CompleteLines[0];
 if(q->ProgressLines.Num())return q->ProgressLines[0];
 return q->OfferLines.Num()?q->OfferLines[0]:FText::GetEmpty();}
FText USKDialogueQuestComponent::NextLineForReputation(FName Id,int32 Reputation)const{
 const FSKDialogueQuest* Qst=Find(Id);if(!Qst)return FText::GetEmpty();
 if(Qst->ReputationThreshold>0&&Reputation<=-Qst->ReputationThreshold&&Qst->LowReputationLines.Num())
  return Qst->LowReputationLines[0];
 if(Qst->ReputationThreshold>0&&Reputation>=Qst->ReputationThreshold&&Qst->HighReputationLines.Num())
  return Qst->HighReputationLines[0];
 return NextLine(Id);
}
bool USKDialogueQuestComponent::ClaimQuestReward(FName Id,USKInventoryComponent* Inventory,int32& OutXP){
 OutXP=0;FSKDialogueQuest* Quest=Find(Id);
 if(!Inventory||Inventory->MoneyRupiah<0||!Quest||Quest->RewardRupiah<0||
    Quest->RewardRupiah>MAX_int32-Inventory->MoneyRupiah)return false;
 int32 Rupiah=0,XP=0;if(!ClaimQuest(Id,Rupiah,XP))return false;
 Inventory->MoneyRupiah+=Rupiah;OutXP=XP;return true;
}
ESKDialogueQuestState USKDialogueQuestComponent::StateOf(FName Id)const{const auto*q=Find(Id);
 return q?q->State:ESKDialogueQuestState::Locked;}
TArray<FSKDialogueQuestSaveState> USKDialogueQuestComponent::GetSaveState()const{
 TArray<FSKDialogueQuestSaveState> Result;Result.Reserve(Quests.Num());
 for(const FSKDialogueQuest& Quest:Quests){
  FSKDialogueQuestSaveState State;State.Id=Quest.Id;State.State=Quest.State;State.Progress=Quest.Progress;
  Result.Add(State);
 }
 return Result;
}
bool USKDialogueQuestComponent::CanRestoreSaveState(const TArray<FSKDialogueQuestSaveState>& SaveState)const{
 if(SaveState.Num()!=Quests.Num())return false;
 TSet<FName> Seen;
 for(const FSKDialogueQuestSaveState& State:SaveState){
  const FSKDialogueQuest* Quest=Find(State.Id);
  if(!Quest||Seen.Contains(State.Id)||static_cast<uint8>(State.State)>static_cast<uint8>(ESKDialogueQuestState::Completed)||
     Quest->RequiredCount<=0||Quest->RewardRupiah<0||Quest->RewardXP<0||
     State.Progress<0||State.Progress>Quest->RequiredCount||
     ((State.State==ESKDialogueQuestState::Locked||State.State==ESKDialogueQuestState::Available)&&State.Progress!=0)||
     (State.State==ESKDialogueQuestState::Active&&State.Progress>=Quest->RequiredCount)||
     ((State.State==ESKDialogueQuestState::ReadyToClaim||State.State==ESKDialogueQuestState::Completed)&&State.Progress!=Quest->RequiredCount))
   return false;
  Seen.Add(State.Id);
 }
 return true;
}
bool USKDialogueQuestComponent::RestoreSaveState(const TArray<FSKDialogueQuestSaveState>& SaveState){
 if(!CanRestoreSaveState(SaveState))return false;
 for(const FSKDialogueQuestSaveState& State:SaveState){
  FSKDialogueQuest* Quest=Find(State.Id);Quest->State=State.State;Quest->Progress=State.Progress;
 }
 return true;
}
void USKDialogueQuestComponent::ResetSaveState(){
 for(FSKDialogueQuest& Quest:Quests){Quest.State=ESKDialogueQuestState::Available;Quest.Progress=0;}
}
