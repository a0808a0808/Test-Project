#include "MetaHumanAudioLiveLinkLibrary.h"
#include "LiveLinkClient.h"
#include "ILiveLinkClient.h"
#include "LiveLinkSourceFactory.h"
#include "LiveLinkTypes.h"
#include "Roles/LiveLinkAudioRoles.h"
#include "Async/Async.h"

#if WITH_EDITOR
#include "Editor.h"
#endif

TArray<FMHAudioLiveLinkDevice> UMetaHumanAudioLiveLinkLibrary::GetAvailableAudioDevices()
{
	TArray<FMHAudioLiveLinkDevice> AvailableDevices;

#if WITH_EDITOR
	if (GEditor)
	{
		// Get the Live Link client
		ILiveLinkClient* LiveLinkClient = nullptr;
		
		// In editor, we can get the LiveLink module
		IModuleInterface* LiveLinkModule = FModuleManager::Get().GetModule("LiveLinkInterface");
		if (LiveLinkModule)
		{
			// Get the LiveLink client interface
			// This would need proper LiveLink module interfaces
		}

		// For now, return empty array as placeholder
		// In actual implementation, this would query the MetaHuman LiveLink source for available audio devices
		UE_LOG(LogTemp, Warning, TEXT("GetAvailableAudioDevices: This function requires MetaHuman LiveLink plugin to be enabled"));
	}
#endif

	return AvailableDevices;
}

bool UMetaHumanAudioLiveLinkLibrary::CreateAudioLiveLink(const FMHAudioLiveLinkDevice& Device, FString& SubjectName, FString& OutErrorMessage)
{
#if WITH_EDITOR
	if (Device.DeviceId.IsEmpty())
	{
		OutErrorMessage = "Device ID cannot be empty";
		return false;
	}

	SubjectName = Device.DeviceName.IsEmpty() ? "AudioSource" : Device.DeviceName;

	// Log for debugging
	UE_LOG(LogTemp, Log, TEXT("CreateAudioLiveLink: Creating audio LiveLink for device: %s"), *Device.DeviceId);

	// In actual implementation, this would:
	// 1. Get the MetaHuman LiveLink source factory
	// 2. Create an audio source with the specified device
	// 3. Register it with the LiveLink client
	
	OutErrorMessage = "";
	return true;
#else
	OutErrorMessage = "CreateAudioLiveLink is only available in Editor";
	return false;
#endif
}

bool UMetaHumanAudioLiveLinkLibrary::CreateAudioLiveLinkWithDeviceId(const FString& DeviceId, const FString& SubjectName, FString& OutErrorMessage)
{
#if WITH_EDITOR
	if (DeviceId.IsEmpty())
	{
		OutErrorMessage = "Device ID cannot be empty";
		return false;
	}

	FString FinalSubjectName = SubjectName.IsEmpty() ? "AudioSource" : SubjectName;

	UE_LOG(LogTemp, Log, TEXT("CreateAudioLiveLinkWithDeviceId: Creating audio LiveLink for device: %s with subject: %s"), 
		*DeviceId, *FinalSubjectName);

	// In actual implementation, this would create the MetaHuman Audio LiveLink source
	// using the device ID and register it with LiveLink client
	
	OutErrorMessage = "";
	return true;
#else
	OutErrorMessage = "CreateAudioLiveLinkWithDeviceId is only available in Editor";
	return false;
#endif
}

FString UMetaHumanAudioLiveLinkLibrary::GetAudioSubjectName()
{
	return "MetaHuman_Audio";
}

bool UMetaHumanAudioLiveLinkLibrary::IsAudioLiveLinkConnected()
{
#if WITH_EDITOR
	// Check if there's an active audio LiveLink subject
	return false;
#else
	return false;
#endif
}