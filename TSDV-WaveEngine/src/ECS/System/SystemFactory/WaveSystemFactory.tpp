#ifndef WAVE_ENGINE_WAVE_SYSTEM_FACTORY_TPP
#define WAVE_ENGINE_WAVE_SYSTEM_FACTORY_TPP

#include "WaveSystemFactory.h"
#include "ECS/System/WaveSystem.h"

namespace WaveEngine
{
	template<typename T>
	WaveSystem* WaveSystemFactory::CreateWaveSystem()
	{
		WaveSystem* newSystem = new T();

		newSystem->SetID(++currentSystemID);

		return newSystem;
	}

	template<typename T>
	void WaveSystemFactory::CreateMainWaveSystem(int executionOrder)
	{
		GetWaveSystemRegistry()->AddMainWaveSystem(CreateWaveSystem<T>(), executionOrder);
	}

	template<typename T>
	void WaveSystemFactory::CreateThreadedWaveSystem(int executionOrder)
	{
		GetWaveSystemRegistry()->AddThreadedWaveSystem(CreateWaveSystem<T>(), executionOrder);
	}
}

#endif
