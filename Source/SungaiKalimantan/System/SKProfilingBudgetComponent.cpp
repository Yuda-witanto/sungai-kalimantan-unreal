#include "System/SKProfilingBudgetComponent.h"
float USKProfilingBudgetComponent::Headroom01(float Ms)const{
 return FMath::Clamp(1.f-Ms/Budget.FrameMs,-1.f,1.f);}
TArray<FString> USKProfilingBudgetComponent::Evaluate(float Ms,int32 DC,int32 Tri,int32 Tex)const{
 TArray<FString> Out;
 if(Ms>Budget.FrameMs)Out.Add(TEXT("Frame lewat budget: turunkan ScreenPercentage / preset grafik."));
 if(DC>Budget.DrawCalls)Out.Add(TEXT("Draw call lewat budget: gabung ISM vegetasi dan kurangi material unik."));
 if(Tri>Budget.TrianglesVisible)Out.Add(TEXT("Segitiga lewat budget: perketat LOD dan cull vegetasi 120 m."));
 if(Tex>Budget.TextureMemoryMB)Out.Add(TEXT("Tekstur lewat budget: ASTC dan mip streaming lebih agresif."));
 if(Out.Num()==0)Out.Add(TEXT("Dalam budget Android 30 fps."));
 return Out;}
