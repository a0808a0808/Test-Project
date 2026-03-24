#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"
#include "IMetaHumanAudioLiveLinkModule.h"

/**
 * MetaHuman Audio LiveLink Module
 * Provides Blueprint-accessible functions for creating and managing MetaHuman Audio LiveLink sources
 */
class FMetaHumanAudioLiveLinkModule : public IMetaHumanAudioLiveLinkModule
{
public:
	/** IModuleInterface implementation */
	virtual void StartupModule() override
	{
		// Module startup logic
	}

	virtual void ShutdownModule() override
	{
		// Module shutdown logic
	}
};

IMPLEMENT_MODULE(FMetaHumanAudioLiveLinkModule, MetaHumanAudioLiveLink)