#include "SKWorldExpansionComponent.h"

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
 AddXRegion(TEXT("RawaGambut"),12000.f,Limit,14.f);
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

