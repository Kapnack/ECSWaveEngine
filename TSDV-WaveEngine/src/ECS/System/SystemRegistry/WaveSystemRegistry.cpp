#include "WaveSystemRegistry.h"

#include <map>
#include <vector>

#include "ECS/System/WaveSystem.h"
#include "ServiceProvider/Service.h"

namespace WaveEngine
{
	WaveSystemRegistry::WaveSystemRegistry() : Service()
	{
	}

	WaveSystemRegistry::~WaveSystemRegistry()
	{
	}

	void WaveSystemRegistry::AddMainWaveSystem(WaveSystem*& waveSystem, int executionOrder)
	{
		waveSystems[waveSystem->GetID()] = waveSystem;
		mainWaveSystems[executionOrder].push_back(waveSystem->GetID());
	}

	void WaveSystemRegistry::AddThreadedWaveSystem(WaveSystem*& waveSystem, int executionOrder)
	{
		waveSystems[waveSystem->GetID()] = waveSystem;
		threadedWaveSystems[executionOrder].push_back(waveSystem->GetID());
	}

	const map<int, vector<unsigned int>>& WaveSystemRegistry::GetMainWaveSystems() const
	{
		return mainWaveSystems;
	}

	const map<int, vector<unsigned int>>& WaveSystemRegistry::GetThreadedWaveSystems() const
	{
		return threadedWaveSystems;
	}

	WaveSystem& WaveSystemRegistry::operator[](unsigned int waveSystemID)
	{
		return *waveSystems.at(waveSystemID);
	}

	WaveSystem& WaveSystemRegistry::GetWaveSystem(unsigned int waveSystemID)
	{
		return *waveSystems.at(waveSystemID);
	}
}