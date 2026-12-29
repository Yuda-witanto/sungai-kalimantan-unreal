#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SKInventoryMarketWidget.generated.h"
class UTextBlock; class UButton; class USKInventoryComponent; class USKMarketComponent;
/** UI UMG C++ inventaris + pasar: daftar tangkapan, nilai quote pasar, tombol Jual Semua. */
UCLASS() class SUNGAIKALIMANTAN_API USKInventoryMarketWidget:public UUserWidget{GENERATED_BODY() public:
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan|UI") void Bind(USKInventoryComponent* InInventory,USKMarketComponent* InMarket);
 UFUNCTION(BlueprintCallable,Category="SungaiKalimantan|UI") void Refresh();
protected:
 virtual void NativeConstruct() override;
private:
 UPROPERTY() TObjectPtr<USKInventoryComponent> Inventory;
 UPROPERTY() TObjectPtr<USKMarketComponent> Market;
 UPROPERTY() TObjectPtr<UTextBlock> ListText;
 UPROPERTY() TObjectPtr<UTextBlock> TotalText;
 UPROPERTY() TObjectPtr<UButton> SellButton;
 UFUNCTION() void OnSellClicked();
};
