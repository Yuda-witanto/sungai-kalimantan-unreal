#include "SKAudioEventComponent.h"
void USKAudioEventComponent::Emit(ESKAudioEvent E){float V=1.f;for(auto& R:Events)if(R.Event==E)V=R.Volume;OnAudioEvent.Broadcast(E,V);}
void USKAudioEventComponent::EmitForTool(ESKTool T,bool S){Emit(T==ESKTool::Pancing?(S?ESKAudioEvent::IkanSambar:ESKAudioEvent::PancingLempar):(T==ESKTool::Jala?ESKAudioEvent::JalaTebar:ESKAudioEvent::BubuPasang));}
