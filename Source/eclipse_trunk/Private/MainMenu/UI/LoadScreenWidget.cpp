// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenu/UI/LoadScreenWidget.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

void ULoadScreenWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (ContinueButton)
    {
        ContinueButton->OnClicked.AddDynamic(this, &ULoadScreenWidget::OnContinueClicked);
        ContinueButton->SetVisibility(ESlateVisibility::Hidden);
    }

    GetWorld()->GetFirstPlayerController()->bShowMouseCursor = false;

    // Получаем системное время
    CurrentTime = FPlatformTime::Seconds();
    NeedTime = CurrentTime + 5.f;

    //FTimerHandle Timer;
    //GetWorld()->GetTimerManager().SetTimer(Timer, this, &ULoadScreenWidget::ShowContinueButton, 5.f, false);
}

void ULoadScreenWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    CurrentTime = FPlatformTime::Seconds();

    if (NeedTime <= CurrentTime)
    {
        ShowContinueButton();
    }
}

void ULoadScreenWidget::OnContinueClicked()
{
    UGameplayStatics::OpenLevel(this, FName("Eclipce_MAP12"));
    GetWorld()->GetFirstPlayerController()->bShowMouseCursor = false;
    RemoveFromParent();
}

void ULoadScreenWidget::ShowContinueButton()
{
    GetWorld()->GetFirstPlayerController()->bShowMouseCursor = true;
    ContinueButton->SetVisibility(ESlateVisibility::Visible);
}
