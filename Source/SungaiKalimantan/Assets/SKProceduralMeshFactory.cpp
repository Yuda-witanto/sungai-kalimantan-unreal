#include "Assets/SKProceduralMeshFactory.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
USKProceduralMeshFactory::USKProceduralMeshFactory(){ PrimaryComponentTick.bCanEverTick=false; }
int32 USKProceduralMeshFactory::EstimatedTriangles(ESKProceduralAsset K){
 switch(K){case ESKProceduralAsset::Meranti:return 180;case ESKProceduralAsset::Nipah:return 96;
 case ESKProceduralAsset::RumahLanting:return 240;case ESKProceduralAsset::Klotok:return 160;
 case ESKProceduralAsset::Bubu:return 128;default:return 80;}}
void USKProceduralMeshFactory::AddBox(TArray<FVector>& V,TArray<int32>& T,TArray<FVector>& N,TArray<FVector2D>& UV,TArray<FColor>& C,
 const FVector& Center,const FVector& E,const FColor& Col,float Yaw){
 const int32 B=V.Num(); const float R=FMath::DegreesToRadians(Yaw);
 const FVector X(FMath::Cos(R),FMath::Sin(R),0),Y(-FMath::Sin(R),FMath::Cos(R),0),Z(0,0,1);
 const FVector P[8]={Center-X*E.X-Y*E.Y-Z*E.Z,Center+X*E.X-Y*E.Y-Z*E.Z,Center+X*E.X+Y*E.Y-Z*E.Z,Center-X*E.X+Y*E.Y-Z*E.Z,
 Center-X*E.X-Y*E.Y+Z*E.Z,Center+X*E.X-Y*E.Y+Z*E.Z,Center+X*E.X+Y*E.Y+Z*E.Z,Center-X*E.X+Y*E.Y+Z*E.Z};
 const int32 F[36]={0,1,2,0,2,3,4,6,5,4,7,6,0,4,5,0,5,1,1,5,6,1,6,2,2,6,7,2,7,3,3,7,4,3,4,0};
 for(int i=0;i<8;i++){V.Add(P[i]);N.Add(Z);UV.Add(FVector2D(i%2,i/4));C.Add(Col);}
 for(int i=0;i<36;i++)T.Add(B+F[i]);
}
void USKProceduralMeshFactory::AddCone(TArray<FVector>& V,TArray<int32>& T,TArray<FVector>& N,TArray<FVector2D>& UV,TArray<FColor>& C,
 const FVector& Base,float Radius,float Height,int32 Sides,const FColor& Col){
 const int32 B=V.Num(); V.Add(Base+FVector(0,0,Height));N.Add(FVector::UpVector);UV.Add(FVector2D(.5f,1));C.Add(Col);
 for(int32 i=0;i<Sides;i++){const float A=2*PI*i/Sides;FVector P=Base+FVector(FMath::Cos(A)*Radius,FMath::Sin(A)*Radius,0);
  V.Add(P);N.Add(FVector(FMath::Cos(A),FMath::Sin(A),.35f).GetSafeNormal());UV.Add(FVector2D((float)i/Sides,0));C.Add(Col);}
 for(int32 i=0;i<Sides;i++){T.Add(B);T.Add(B+1+(i+1)%Sides);T.Add(B+1+i);}
}
UProceduralMeshComponent* USKProceduralMeshFactory::BuildAsset(ESKProceduralAsset Kind,const FTransform& Xf,int32 Seed){
 AActor* Owner=GetOwner(); if(!Owner)return nullptr;
 auto* Mesh=NewObject<UProceduralMeshComponent>(Owner); Mesh->RegisterComponent(); Mesh->SetWorldTransform(Xf);
 TArray<FVector>V,N;TArray<int32>T;TArray<FVector2D>UV;TArray<FColor>C; FRandomStream R(Seed);
 const FColor Trunk(92,62,38),Leaf(34,92,42),Leaf2(55,125,52),Wood(128,88,52),Roof(92,70,44),Hull(76,52,34);
 switch(Kind){
 case ESKProceduralAsset::Meranti:
  AddBox(V,T,N,UV,C,FVector(0,0,650),FVector(45,45,650),Trunk);
  for(int i=0;i<5;i++)AddCone(V,T,N,UV,C,FVector(R.FRandRange(-180,180),R.FRandRange(-180,180),1050+i*190),520-i*55,620,9,i%2?Leaf:Leaf2);
  break;
 case ESKProceduralAsset::Nipah:
  for(int i=0;i<9;i++){float A=i*40.f;AddBox(V,T,N,UV,C,FVector(FMath::Cos(FMath::DegreesToRadians(A))*150,FMath::Sin(FMath::DegreesToRadians(A))*150,260),FVector(18,260,280),i%2?Leaf:Leaf2,A);}
  break;
 case ESKProceduralAsset::RumahLanting:
  AddBox(V,T,N,UV,C,FVector(0,0,40),FVector(520,360,45),Wood);
  AddBox(V,T,N,UV,C,FVector(0,0,330),FVector(430,290,250),FColor(154,116,72));
  AddCone(V,T,N,UV,C,FVector(0,0,560),620,330,4,Roof);
  for(float x:{-420.f,420.f})for(float y:{-280.f,280.f})AddBox(V,T,N,UV,C,FVector(x,y,-160),FVector(28,28,210),Trunk);
  break;
 case ESKProceduralAsset::Klotok:
  AddBox(V,T,N,UV,C,FVector(0,0,55),FVector(650,125,60),Hull);
  AddCone(V,T,N,UV,C,FVector(760,0,20),125,170,4,Hull);
  AddBox(V,T,N,UV,C,FVector(-80,0,210),FVector(300,115,18),Roof);
  AddBox(V,T,N,UV,C,FVector(-560,0,150),FVector(90,80,95),FColor(55,55,58));
  break;
 case ESKProceduralAsset::Bubu:
  for(int i=0;i<8;i++)AddCone(V,T,N,UV,C,FVector(-180+i*52,0,-40),95-i*7,150,8,FColor(150,118,70));
  break;
 default: AddCone(V,T,N,UV,C,FVector(0,0,-30),260,260,7,FColor(96,96,90)); break;
 }
 Mesh->CreateMeshSection(0,V,T,N,UV,C,TArray<FProcMeshTangent>(),true);
 if(VertexColorMaterial)Mesh->SetMaterial(0,VertexColorMaterial);
 Mesh->SetCastShadow(Kind!=ESKProceduralAsset::Nipah);
 return Mesh;
}
