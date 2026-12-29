#include "Narrative/SKDialogueQuestComponent.h"
static FSKDialogueQuest Q(FName Id,const TCHAR* T,FName Npc,FName Sp,int32 C,int32 Rp,int32 XP,
 const TCHAR* Offer,const TCHAR* Prog,const TCHAR* Done){
 FSKDialogueQuest q;q.Id=Id;q.Title=FText::FromString(T);q.GiverNpc=Npc;q.RequiredSpecies=Sp;
 q.RequiredCount=C;q.RewardRupiah=Rp;q.RewardXP=XP;q.OfferLines.Add(FText::FromString(Offer));
 q.ProgressLines.Add(FText::FromString(Prog));q.CompleteLines.Add(FText::FromString(Done));return q;}
USKDialogueQuestComponent::USKDialogueQuestComponent(){
 Quests.Add(Q("quest_baung_malam",TEXT("Baung Lubuk Malam"),"nelayan_tua","baung",2,75000,60,
  TEXT("Baung naik selepas hujan di lubuk dalam. Bawakan dua ekor, Nak."),
  TEXT("Lubuknya di hilir akar besar. Sabar, jangan berisik di perahu."),
  TEXT("Nah, ini baung sungguhan. Ambil upahmu.")));
 Quests.Add(Q("quest_kepiting_bakau",TEXT("Kepiting Bakau Pagi"),"ibu_warung","kepiting_bakau",3,90000,70,
  TEXT("Warung perlu tiga kepiting bakau sebelum pasar ramai."),
  TEXT("Pasang bubu dekat lumpur bakau saat air mulai surut."),
  TEXT("Segar semua. Besok pelanggan pasti datang.")));
 Quests.Add(Q("quest_udang_galah",TEXT("Udang Galah Pengepul"),"pengepul","udang_galah",5,150000,100,
  TEXT("Pengepul kota minta lima udang galah capit biru."),
  TEXT("Bubu di lubuk tenang lebih baik daripada arus deras."),
  TEXT("Capitnya panjang, harga bagus. Kerja rapi.")));
}
FSKDialogueQuest* USKDialogueQuestComponent::Find(FName Id){for(auto&q:Quests)if(q.Id==Id)return&q;return nullptr;}
const FSKDialogueQuest* USKDialogueQuestComponent::Find(FName Id)const{for(const auto&q:Quests)if(q.Id==Id)return&q;return nullptr;}
bool USKDialogueQuestComponent::AcceptQuest(FName Id){auto*q=Find(Id);
 if(!q||q->State!=ESKDialogueQuestState::Available)return false;q->State=ESKDialogueQuestState::Active;return true;}
int32 USKDialogueQuestComponent::RecordCatch(FName Species,int32 Count){int32 Changed=0;
 for(auto&q:Quests)if(q.State==ESKDialogueQuestState::Active&&q.RequiredSpecies==Species){
  q.Progress=FMath::Min(q.RequiredCount,q.Progress+FMath::Max(0,Count));Changed++;
  if(q.Progress>=q.RequiredCount)q.State=ESKDialogueQuestState::ReadyToClaim;}
 return Changed;}
bool USKDialogueQuestComponent::ClaimQuest(FName Id,int32& Rp,int32& XP){Rp=0;XP=0;auto*q=Find(Id);
 if(!q||q->State!=ESKDialogueQuestState::ReadyToClaim)return false;
 Rp=q->RewardRupiah;XP=q->RewardXP;q->State=ESKDialogueQuestState::Completed;return true;}
FText USKDialogueQuestComponent::NextLine(FName Id)const{const auto*q=Find(Id);if(!q)return FText::GetEmpty();
 if(q->State==ESKDialogueQuestState::Available&&q->OfferLines.Num())return q->OfferLines[0];
 if(q->State==ESKDialogueQuestState::Active&&q->ProgressLines.Num())return q->ProgressLines[0];
 if(q->CompleteLines.Num())return q->CompleteLines[0];return FText::GetEmpty();}
ESKDialogueQuestState USKDialogueQuestComponent::StateOf(FName Id)const{const auto*q=Find(Id);
 return q?q->State:ESKDialogueQuestState::Locked;}
