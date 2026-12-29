#include "Animation/SKAnimStateComponent.h"
float USKAnimStateComponent::BlendForSpeed(float S){return FMath::Clamp(S/640.f,0.f,1.f);}
ESKCharacterAnimState USKAnimStateComponent::UpdateCharacter(float S,bool Swim,ESKCharacterAnimState Action){
 BlendSpeed01=BlendForSpeed(S); LeanDegrees=FMath::Clamp(S*.012f,0.f,9.f);
 if(Action!=ESKCharacterAnimState::Idle)CharacterState=Action;
 else if(Swim)CharacterState=ESKCharacterAnimState::Swim;
 else if(S>430.f)CharacterState=ESKCharacterAnimState::Run;
 else if(S>35.f)CharacterState=ESKCharacterAnimState::Walk;
 else CharacterState=ESKCharacterAnimState::Idle;
 return CharacterState;}
ESKFaunaAnimState USKAnimStateComponent::UpdateFauna(float S,bool Threat,bool Water,bool Fly,float Hour){
 if(Threat)FaunaState=Fly?ESKFaunaAnimState::Fly:ESKFaunaAnimState::Flee;
 else if(Water)FaunaState=S>80.f?ESKFaunaAnimState::Swim:ESKFaunaAnimState::Surface;
 else if((Hour>5.5f&&Hour<7.5f)||(Hour>17.f&&Hour<18.5f))FaunaState=ESKFaunaAnimState::Call;
 else if(S>25.f)FaunaState=ESKFaunaAnimState::Wander;
 else FaunaState=ESKFaunaAnimState::Forage;
 return FaunaState;}
