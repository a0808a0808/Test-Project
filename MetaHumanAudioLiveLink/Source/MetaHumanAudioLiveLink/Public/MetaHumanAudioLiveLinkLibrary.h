#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "LiveLinkTypes.h"
#include "LiveLinkSubject.h"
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

	FMHAudioLiveLinkDevice()
		: DeviceType(EMHAudioLiveLinkDeviceType::Microphone)
	{}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MetaHuman|LiveLink")
	FString DeviceId;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MetaHuman|LiveLink")
	FString DeviceName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MetaHuman|LiveLink")
	FString Url;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MetaHuman|LiveLink")
	EMHAudioLiveLinkDeviceType DeviceType;
};

USTRUCT(BlueprintType)
struct FMHAudioLiveLinkTrack
{
	GENERATED_BODY()

	FMHAudioLiveLinkTrack()
		: SampleRate(0)
	{}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MetaHuman|LiveLink")
	FString TrackName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MetaHuman|LiveLink")
	int32 SampleRate;
};

USTRUCT(BlueprintType)
struct FMHAudioLiveLinkFormat
{
	GENERATED_BODY()

	FMHAudioLiveLinkFormat()
		: SampleRate(0)
	{}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MetaHuman|LiveLink")
	FString FormatName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MetaHuman|LiveLink")
	int32 SampleRate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MetaHuman|LiveLink")
	int32 NumChannels;
};

UCLASS()
class METAHUMANAUDIOLIVELINK_API UMetaHumanAudioLiveLinkLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "MetaHuman|LiveLink|Audio", meta = (DisplayName = "Get Available Audio Devices", Keywords = "audio device metahuman"))
	static TArray<FMHAudioLiveLinkDevice> GetAvailableAudioDevices(bool bIncludeMediaBundles = false, float Timeout = 5.0f);

	UFUNCTION(BlueprintCallable, Category = "MetaHuman|LiveLink|Audio", meta = (DisplayName = "Get Audio Tracks", Keywords = "audio track metahuman"))
	static TArray<FMHAudioLiveLinkTrack> GetAudioTracks(const FMHAudioLiveLinkDevice& Device, float Timeout = 5.0f);

	UFUNCTION(BlueprintCallable, Category = "MetaHuman|LiveLink|Audio", meta = (DisplayName = "Get Audio Formats", Keywords = "audio format metahuman"))
	static TArray<FMHAudioLiveLinkFormat> GetAudioFormats(const FMHAudioLiveLinkTrack& Track, float Timeout = 5.0f);

	UFUNCTION(BlueprintCallable, Category = "MetaHuman|LiveLink|Audio", meta = (DisplayName = "Create Audio LiveLink Source", Keywords = "create audio source metahuman"))
	static bool CreateAudioLiveLinkSource(const FMHAudioLiveLinkDevice& Device, const FMHAudioLiveLinkTrack& Track, const FMHAudioLiveLinkFormat& Format, FLiveLinkSubjectName& OutSource, FString& OutErrorMessage);

	UFUNCTION(BlueprintCallable, Category = "MetaHuman|LiveLink|Audio", meta = (DisplayName = "Create Audio LiveLink Subject", Keywords = "create audio subject metahuman"))
	static bool CreateAudioLiveLinkSubject(FLiveLinkSubjectName Source, const FMHAudioLiveLinkFormat& Format, FLiveLinkSubjectName& OutSubject, FString& OutErrorMessage);

	UFUNCTION(BlueprintCallable, Category = "MetaHuman|LiveLink|Audio", meta = (DisplayName = "Create Audio LiveLink With Device Id", Keywords = "create audio metahuman"))
	static bool CreateAudioLiveLinkWithDeviceId(const FString& DeviceId, const FString& SubjectName, FString& OutErrorMessage);

	UFUNCTION(BlueprintCallable, Category = "MetaHuman|LiveLink|Audio", meta = (DisplayName = "Get Audio LiveLink Subject Name", Keywords = "subject name"))
	static FLiveLinkSubjectName GetAudioSubjectName();

	UFUNCTION(BlueprintCallable, Category = "MetaHuman|LiveLink|Audio", meta = (DisplayName = "Is Audio LiveLink Connected", Keywords = "connected"))
	static bool IsAudioLiveLinkConnected();

	UFUNCTION(BlueprintCallable, Category = "MetaHuman|LiveLink|Audio", meta = (DisplayName = "Get All LiveLink Subjects", Keywords = "subjects"))
	static TArray<FLiveLinkSubjectName> GetAllLiveLinkSubjects();

	UFUNCTION(BlueprintCallable, Category = "MetaHuman|LiveLink|Audio", meta = (DisplayName = "Find MetaHuman Audio Subject", Keywords = "find audio subject"))
	static FLiveLinkSubjectName FindMetaHumanAudioSubject();
};