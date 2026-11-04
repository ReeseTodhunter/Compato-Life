#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "NotificationInterface.generated.h"

UINTERFACE(BlueprintType)
class COMPATOLIFE_API UNotificationInterface : public UInterface
{
    GENERATED_BODY()
};

class COMPATOLIFE_API INotificationInterface
{
    GENERATED_BODY()

public:

    UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Notifications")
    void AddNotification(const FText& Message);
};