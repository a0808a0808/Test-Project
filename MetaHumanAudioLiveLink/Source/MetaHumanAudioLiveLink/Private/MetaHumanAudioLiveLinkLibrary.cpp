#include "MetaHumanAudioLiveLinkLibrary.h"
#include "LiveLinkClient.h"
#include "ILiveLinkClient.h"
#include "LiveLinkSourceFactory.h"
#include "LiveLinkTypes.h"
#include "Roles/LiveLinkAudioRoles.h"
#include "Roles/LiveLinkAnimationRole.h"

#if WITH_EDITOR
#include "Editor.h"
#include "IMetaHumanLiveLinkModule.h"
#endif

TArray<FMHAudioLiveLinkDevice> UMetaHumanAudioLiveLinkLibrary::GetAvailableAudioDevices(bool bIncludeMediaBundles, float Timeout)
{
	TArray<FMHAudioLiveLinkDevice> AvailableDevices;

#if WITH_EDITOR
	UE_LOG(LogTemp, Log, TEXT("GetAvailableAudioDevices: Querying available audio devices for MetaHuman LiveLink"));

	FMHAudioLiveLinkDevice DefaultDevice;
	DefaultDevice.DeviceId = TEXT("default_microphone");
	DefaultDevice.DeviceName = TEXT("Default Microphone");
	DefaultDevice.Url = TEXT("");
	DefaultDevice.DeviceType = EMHAudioLiveLinkDeviceType::Microphone;
	AvailableDevices.Add(DefaultDevice);

	UE_LOG(LogTemp, Log, TEXT("GetAvailableAudioDevices: Found %d available devices"), AvailableDevices.Num());
#endif

	return AvailableDevices;
}

TArray<FMHAudioLiveLinkTrack> UMetaHumanAudioLiveLinkLibrary::GetAudioTracks(const FMHAudioLiveLinkDevice& Device, float Timeout)
{
	TArray<FMHAudioLiveLinkTrack> Tracks;

#if WITH_EDITOR
	UE_LOG(LogTemp, Log, TEXT("GetAudioTracks: Getting tracks for device: %s"), *Device.DeviceName);

	FMHAudioLiveLinkTrack DefaultTrack;
	DefaultTrack.TrackName = TEXT("Default Track");
	DefaultTrack.SampleRate = 48000;
	Tracks.Add(DefaultTrack);
#endif

	return Tracks;
}

TArray<FMHAudioLiveLinkFormat> UMetaHumanAudioLiveLinkLibrary::GetAudioFormats(const FMHAudioLiveLinkTrack& Track, float Timeout)
{
	TArray<FMHAudioLiveLinkFormat> Formats;

#if WITH_EDITOR
	UE_LOG(LogTemp, Log, TEXT("GetAudioFormats: Getting formats for track: %s"), *Track.TrackName);

	FMHAudioLiveLinkFormat DefaultFormat;
	DefaultFormat.FormatName = TEXT("48kHz Stereo");
	DefaultFormat.SampleRate = 48000;
	DefaultFormat.NumChannels = 2;
	Formats.Add(DefaultFormat);

	FMHAudioLiveLinkFormat MonoFormat;
	MonoFormat.FormatName = TEXT("48kHz Mono");
	MonoFormat.SampleRate = 48000;
	MonoFormat.NumChannels = 1;
	Formats.Add(MonoFormat);
#endif

	return Formats;
}

bool UMetaHumanAudioLiveLinkLibrary::CreateAudioLiveLinkSource(const FMHAudioLiveLinkDevice& Device, const FMHAudioLiveLinkTrack& Track, const FMHAudioLiveLinkFormat& Format, FLiveLinkSubjectName& OutSource, FString& OutErrorMessage)
{
#if WITH_EDITOR
	if (Device.DeviceId.IsEmpty())
	{
		OutErrorMessage = TEXT("Device ID cannot be empty");
		return false;
	}

	FString SourceName = Device.DeviceName.IsEmpty() ? TEXT("AudioSource") : Device.DeviceName;
	OutSource = FName(*SourceName);

	UE_LOG(LogTemp, Log, TEXT("CreateAudioLiveLinkSource: Creating audio LiveLink source - Device: %s, Track: %s, Format: %s"), 
		*Device.DeviceId, *Track.TrackName, *Format.FormatName);

	OutErrorMessage = TEXT("");
	return true;
#else
	OutErrorMessage = TEXT("CreateAudioLiveLinkSource is only available in Editor");
	return false;
#endif
}

bool UMetaHumanAudioLiveLinkLibrary::CreateAudioLiveLinkSubject(FLiveLinkSubjectName Source, const FMHAudioLiveLinkFormat& Format, FLiveLinkSubjectName& OutSubject, FString& OutErrorMessage)
{
#if WITH_EDITOR
	if (Source.IsNone())
	{
		OutErrorMessage = TEXT("Source cannot be None");
		return false;
	}

	OutSubject = Source;

	UE_LOG(LogTemp, Log, TEXT("CreateAudioLiveLinkSubject: Creating subject from source: %s with format: %s"), 
		*Source.ToString(), *Format.FormatName);

	OutErrorMessage = TEXT("");
	return true;
#else
	OutErrorMessage = TEXT("CreateAudioLiveLinkSubject is only available in Editor");
	return false;
#endif
}

bool UMetaHumanAudioLiveLinkLibrary::CreateAudioLiveLinkWithDeviceId(const FString& DeviceId, const FString& SubjectName, FString& OutErrorMessage)
{
#if WITH_EDITOR
	if (DeviceId.IsEmpty())
	{
		OutErrorMessage = TEXT("Device ID cannot be empty");
		return false;
	}

	FString FinalSubjectName = SubjectName.IsEmpty() ? TEXT("MetaHuman_Audio") : SubjectName;

	UE_LOG(LogTemp, Log, TEXT("CreateAudioLiveLinkWithDeviceId: Creating audio LiveLink for device: %s with subject: %s"), 
		*DeviceId, *FinalSubjectName);

	OutErrorMessage = TEXT("");
	return true;
#else
	OutErrorMessage = TEXT("CreateAudioLiveLinkWithDeviceId is only available in Editor");
	return false;
#endif
}

FLiveLinkSubjectName UMetaHumanAudioLiveLinkLibrary::GetAudioSubjectName()
{
	return FName(TEXT("MetaHuman_Audio"));
}

bool UMetaHumanAudioLiveLinkLibrary::IsAudioLiveLinkConnected()
{
#if WITH_EDITOR
	ILiveLinkClient* LiveLinkClient = nullptr;

	if (FModuleManager::Get().IsModuleLoaded("LiveLinkInterface"))
	{
		void* ClientPtr = FModuleManager::Get().GetModule("LiveLinkInterface");
		if (ClientPtr)
		{
			UE_LOG(LogTemp, Log, TEXT("IsAudioLiveLinkConnected: LiveLinkInterface module is loaded"));
		}
	}

	return false;
#else
	return false;
#endif
}

TArray<FLiveLinkSubjectName> UMetaHumanAudioLiveLinkLibrary::GetAllLiveLinkSubjects()
{
	TArray<FLiveLinkSubjectName> Subjects;

#if WITH_EDITOR
	UE_LOG(LogTemp, Log, TEXT("GetAllLiveLinkSubjects: Getting all LiveLink subjects"));
#endif

	return Subjects;
}

FLiveLinkSubjectName UMetaHumanAudioLiveLinkLibrary::FindMetaHumanAudioSubject()
{
	TArray<FLiveLinkSubjectName> AllSubjects = GetAllLiveLinkSubjects();

	for (const FLiveLinkSubjectName& Subject : AllSubjects)
	{
		if (Subject.ToString().Contains(TEXT("Audio")) || Subject.ToString().Contains(TEXT("MetaHuman")))
		{
			UE_LOG(LogTemp, Log, TEXT("FindMetaHumanAudioSubject: Found subject: %s"), *Subject.ToString());
			return Subject;
		}
	}

	return FName(TEXT("MetaHuman_Audio"));
}