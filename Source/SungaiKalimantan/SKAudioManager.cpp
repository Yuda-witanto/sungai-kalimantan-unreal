#include "SKAudioManager.h"
#include "Misc/ConfigCacheIni.h"
void ASKAudioManager::BeginPlay(){Super::BeginPlay();LoadMix();}
void ASKAudioManager::ActivateSystem(){ ActivityFactor=FMath::Clamp(ActivityFactor,0.1f,3.f); }

void ASKAudioManager::SetMix(float Master,float Ambience,float SFX,float Dialogue)
{
 MasterVolume=FMath::Clamp(FMath::IsFinite(Master)?Master:1.f,0.f,1.f);
 AmbienceVolume=FMath::Clamp(FMath::IsFinite(Ambience)?Ambience:1.f,0.f,1.f);
 SFXVolume=FMath::Clamp(FMath::IsFinite(SFX)?SFX:1.f,0.f,1.f);
 DialogueVolume=FMath::Clamp(FMath::IsFinite(Dialogue)?Dialogue:1.f,0.f,1.f);
 SaveMix();
}

float ASKAudioManager::GetBusVolume(FName Bus) const
{
 const float Category=Bus==TEXT("Ambience")?AmbienceVolume:Bus==TEXT("Dialogue")?DialogueVolume:
  Bus==TEXT("SFX")?SFXVolume:1.f;
 const float Duck=Bus==TEXT("Ambience")&&bDialogActive?GetDialogueDuckMultiplier():1.f;
 return FMath::Clamp(MasterVolume*Category*(Bus==TEXT("Ambience")?ActivityFactor:1.f)*Duck,0.f,1.f);
}

float ASKAudioManager::GetDialogueDuckMultiplier() const
{
 const float Depth=FMath::IsFinite(DialogueDuckDepth)?FMath::Clamp(DialogueDuckDepth,0.f,1.f):0.f;
 return bDialogActive?1.f-Depth:1.f;
}

bool ASKAudioManager::LoadMix()
{
 if(!GConfig)return false;
 const FString Section=TEXT("/Script/SungaiKalimantan.AudioMix");
 GConfig->GetFloat(*Section,TEXT("MasterVolume"),MasterVolume,GGameIni);
 GConfig->GetFloat(*Section,TEXT("AmbienceVolume"),AmbienceVolume,GGameIni);
 GConfig->GetFloat(*Section,TEXT("SFXVolume"),SFXVolume,GGameIni);
 GConfig->GetFloat(*Section,TEXT("DialogueVolume"),DialogueVolume,GGameIni);
 SetMix(MasterVolume,AmbienceVolume,SFXVolume,DialogueVolume);
 return true;
}

bool ASKAudioManager::SaveMix() const
{
 if(!GConfig)return false;
 const FString Section=TEXT("/Script/SungaiKalimantan.AudioMix");
 GConfig->SetFloat(*Section,TEXT("MasterVolume"),MasterVolume,GGameIni);
 GConfig->SetFloat(*Section,TEXT("AmbienceVolume"),AmbienceVolume,GGameIni);
 GConfig->SetFloat(*Section,TEXT("SFXVolume"),SFXVolume,GGameIni);
 GConfig->SetFloat(*Section,TEXT("DialogueVolume"),DialogueVolume,GGameIni);
 GConfig->Flush(false,GGameIni);
 return true;
}
