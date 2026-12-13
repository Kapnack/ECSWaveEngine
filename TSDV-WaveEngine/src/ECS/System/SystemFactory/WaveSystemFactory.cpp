#include "WaveSystemFactory.h"

#include "ECS/WObject/WObject.h"
#include "ServiceProvider/Service.h"
#include "ServiceProvider/ServiceProvider.h"
#include "ECS/System/SystemRegistry/WaveSystemRegistry.h"

namespace WaveEngine
{
	WaveSystemRegistry* WaveSystemFactory::GetWaveSystemRegistry() const
	{
		return ServiceProvider::Instance().Get<WaveSystemRegistry>();
	}

	WaveSystemFactory::WaveSystemFactory() : Service()
	{
		currentSystemID = WObject::NULL_OBJECT;
	}

	WaveSystemFactory::~WaveSystemFactory()
	{
	}
}