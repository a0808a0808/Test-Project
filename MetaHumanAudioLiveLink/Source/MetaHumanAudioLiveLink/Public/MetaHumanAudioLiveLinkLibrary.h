#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MetaHumanAudioLiveLinkLibrary.generated.h"

UENUM(BlueprintType)
enum class EMHAudioLiveLinkDeviceType : uint8
{
	Microphone UMETA(DisplayName = "Microphone"),
	AudioFile  UMETA(DisplayName = "Audio File")
};

USTRUCT(BlueprintType)
struct FMHAudioLiveLinkDevice
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MetaHuman|LiveLink")
	FString DeviceId;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MetaHuman|LiveLink")
	FString DeviceName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MetaHuman|LiveLink")
	EMHAudioLiveLinkDeviceType DeviceType;
};

UCLASS()
class METAHUMANAUDIOLIVELINK_API UMetaHumanAudioLiveLinkLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "MetaHuman|LiveLink|Audio", meta = (DisplayName = "Get Available Audio Devices"))
	static TArray<FMHAudioLiveLinkDevice> GetAvailableAudioDevices();

	UFUNCTION(BlueprintCallable, Category = "MetaHuman|LiveLink|Audio", meta = (DisplayName = "Create Audio LiveLink"))
	static bool CreateAudioLiveLink(const FMHAudioLiveLinkDevice& Device, FString& SubjectName, FString& OutErrorMessage);

	UFUNCTION(BlueprintCallable, Category = "MetaHuman|LiveLink|Audio", meta = (DisplayName = "Create Audio LiveLink With Device Id"))
	static bool CreateAudioLiveLinkWithDeviceId(const FString& DeviceId, const FString& SubjectName, FString& OutErrorMessage);

	UFUNCTION(BlueprintCallable, Category = "MetaHuman|LiveLink|Audio", meta = (DisplayName = "Get Audio LiveLink Subject Name"))
	static FString GetAudioSubjectName();

	UFUNCTION(BlueprintCallable, Category = "MetaHuman|LiveLink|Audio", meta = (DisplayName = "Is Audio LiveLink Connected"))
	static bool IsAudioLiveLinkConnected();
};