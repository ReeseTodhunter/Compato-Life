// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "InputAction.h"
#include "Components/SlateWrapperTypes.h"

#include "MinigameSubsystem.h"
#include "Inventory.h"

#include "PlayerPawn.generated.h"

//Forward Declaration
class UShopWidget;
class ABlock;
class AFurniture;
class APato;
class AGeneratorButton;
class UPauseMenu;
class UInventoryPanel;
class UBaseRentWidget;
class UUserWidget;

UENUM(BlueprintType)
enum class EPlayerState : uint8
{
	LOCKED,
	UNLOCKED
};

UCLASS()
class COMPATOLIFE_API APlayerPawn : public APawn
{
	GENERATED_BODY()

	public:
		// Sets default values for this pawn's properties
		APlayerPawn();

		//====================================================================
		//==========================Public functions==========================
		//====================================================================

		UFUNCTION()
		void OnLeftClick();

		UFUNCTION()
		void OnLeftClickCompleted();

		UFUNCTION()
		void OnLeftClickCanceled();

		UFUNCTION()
		ABlock* GetBlockFromActor(AActor* HitActor) const;

		UFUNCTION()
		void OnRightClickStarted();

		UFUNCTION()
		void OnRightClickCompleted();

		UFUNCTION()
		void OnScrollWheelTriggered(const FInputActionValue& Value);

		UFUNCTION()
		void OnMovementTriggered(const FInputActionValue& Value);

		UFUNCTION()
		void DragCamera();

		UFUNCTION()
		void SetIsBlockSelected(bool Selected);

		UFUNCTION()
		void OpenShop(AActor* ShopActor);

		UFUNCTION(BlueprintCallable, Category = "Pawn|BlockSelection")
		void ToggleSelectedBlock(FVector WorldPos, bool SwitchSeleted, FVector DefaultOffset = FVector::ZeroVector, ABlock* Block = nullptr);

		UFUNCTION()
		AActor* LineTraceActor();

		UFUNCTION()
		void OnHover();

		UFUNCTION()
		void PlayCameraShake(float Scale);

		UFUNCTION(BlueprintCallable, Category = "Pawn|Menu")
		void OpenPauseMenu();

		UFUNCTION()
		void HideGameplayUI();

		UFUNCTION()
		void RestoreGameplayUI();

		UFUNCTION(BlueprintCallable)
		bool GetIsBlockSelected() const { return IsBlockSelected; };

		UFUNCTION()
		void SetPlayerState(EPlayerState State);

		UFUNCTION()
		void UpdateBaseRentWidget(ABlock* Block);

		UFUNCTION()
		void EndBlockSelected();

		UFUNCTION(BlueprintCallable)
		ABlock* GetSelectedBlock() const { return SelectedBlock; };

		UFUNCTION()
		bool GetIsPatoSelected() const { return IsPatoSelected; };

		UFUNCTION()
		void SetIsPatoSelected(bool Selected);

		UFUNCTION()
		void SetBaseRentWidgetVisibility(bool Visible);


	protected:
		// Called when the game starts or when spawned
		virtual void BeginPlay() override;

		//====================================================================
		//=======================Component Declaration========================
		//====================================================================

		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		TObjectPtr<USceneComponent> Root;

		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components|Camera")
		TObjectPtr<USpringArmComponent> CameraBoom;

		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components|Camera")
		TObjectPtr<UCameraComponent> Camera;

		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components|Invnetory")
		TObjectPtr<UInventory> Inventory;

		//====================================================================
		//======================Variable Declaration==========================
		//====================================================================

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|Movement")
		float ScrollSpeed = 100.0f;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|Movement")
		float MovementSpeed = 5.0f;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|Movement")
		FIntPoint MinMaxMovementSpeed = FIntPoint(15, 25);

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|Movement")
		float PanSpeed = 15.0f;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|Movement")
		FIntPoint MinMaxPanSpeed = FIntPoint(15, 35);

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|Position")
		FVector OldWorldPos;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|Position")
		FVector DefaultCameraLocation;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|Input")
		TObjectPtr<UInputAction> IA_ScrollWheel;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|Input")
		TObjectPtr<UInputAction> IA_Movement;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|Input")
		TObjectPtr<UInputAction> IA_LeftClick;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|Input")
		TObjectPtr<UInputAction> IA_RightClick;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|Input")
		TObjectPtr<UInputAction> IA_Pause;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|State")
		EPlayerState PlayerPawnState = EPlayerState::UNLOCKED;

		UPROPERTY()
		bool IsBuildMode = false;

		UPROPERTY()
		bool IsDragging = false;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pawn|State")
		bool IsBlockSelected = false;
		
		UPROPERTY()
		TObjectPtr<UMinigameSubsystem> MG;
		
		UPROPERTY()
		APlayerController* PC;

		UPROPERTY(EditAnywhere, Category = "Pawn|References")
		TSubclassOf<AActor> ShopActorClass;

		UPROPERTY(EditDefaultsOnly, Category = "Pawn|References")
		TSubclassOf<UShopWidget> ShopWidgetClass;

		UPROPERTY(EditDefaultsOnly, Category = "Pawn|References")
		TSubclassOf<UPauseMenu> PauseMenuClass;

		UPROPERTY(EditDefaultsOnly, Category = "Pawn|References")
		TSubclassOf<UBaseRentWidget> BaseRentWidgetClass;

		UPROPERTY(EditDefaultsOnly, Category = "Pawn|References")
		TSubclassOf<ABlock> BlockClass;

		UPROPERTY(EditDefaultsOnly, Category = "Pawn|References")
		TSubclassOf<APato> PatoClass;

		UPROPERTY(EditDefaultsOnly, Category = "Pawn|References")
		TSubclassOf<AGeneratorButton> GeneratorButtonClass;

		UPROPERTY(EditDefaultsOnly, Category = "Pawn|References")
		TSubclassOf<AFurniture> FurnitureClass;

		UPROPERTY()
		UShopWidget* ShopWidget;

		UPROPERTY()
		UPauseMenu* PauseMenu;

		UPROPERTY()
		UBaseRentWidget* BaseRentWidget;

		UPROPERTY()
		TMap<TObjectPtr<UUserWidget>, ESlateVisibility> GameplayUIStates;

		UPROPERTY(EditDefaultsOnly, Category = "Pawn|Material")
		UMaterialInstance* GreenOverlayMaterial;

		UPROPERTY(EditDefaultsOnly, Category = "Pawn|Material")
		UMaterialInstance* RedOverlayMaterial;

		UPROPERTY()
		UMaterialInstanceDynamic* CurrentHoverMaterial;

		UPROPERTY()
		AActor* PrevActor = nullptr;

		UPROPERTY(EditAnywhere, Category = "Pawn|Camera")
		TSubclassOf<UCameraShakeBase> CameraShakeClass;

		UPROPERTY()
		FVector OldPos;

		UPROPERTY()
		UInventoryPanel* InventoryPanelRef;

		UPROPERTY()
		ABlock* SelectedBlock = nullptr;

		UPROPERTY()
		AActor* PressedActor = nullptr;

		UPROPERTY()
		ABlock* SelectedBlockOnPress = nullptr;

		UPROPERTY()
		bool IsPatoSelected = false;

		//Audio settings assets
		UPROPERTY(EditDefaultsOnly, Category = "Pawn|References")
		TObjectPtr<USoundMix> VolumeMix;

		UPROPERTY(EditDefaultsOnly, Category = "Pawn|References")
		TObjectPtr<USoundClass> MasterSoundClass;

		UPROPERTY(EditDefaultsOnly, Category = "Pawn|References")
		TObjectPtr<USoundClass> MusicSoundClass;

		UPROPERTY(EditDefaultsOnly, Category = "Pawn|References")
		TObjectPtr<USoundClass> SFXSoundClass;

	public:	
		// Called every frame
		virtual void Tick(float DeltaTime) override;

		// Called to bind functionality to input
		virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
