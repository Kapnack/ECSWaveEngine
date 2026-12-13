#include "WaveSystemExecution.h"

#include <map>
#include <set>
#include <vector>
#include <thread>

#include "ServiceProvider/ServiceProvider.h"
#include "Multithreading/Parallel/Parallel.h"
#include "ECS/System/SystemRegistry/WaveSystemRegistry.h"

using namespace std;

namespace WaveEngine
{
	WaveSystemRegistry* WaveSystemExecution::GetWaveSystemRegistry() const
	{
		return ServiceProvider::Instance().Get<WaveSystemRegistry>();
	}

	void WaveSystemExecution::Update()
	{
		WaveSystemRegistry* waveSystemRegistry = GetWaveSystemRegistry();
		const map<int, vector<unsigned int>>* mainWaveSystems = &GetWaveSystemRegistry()->GetMainWaveSystems();
		const map<int, vector<unsigned int>>* threadedWaveSystems = &GetWaveSystemRegistry()->GetThreadedWaveSystems();

		if ((!mainWaveSystems || mainWaveSystems->size() == 0) &&
			(!threadedWaveSystems || threadedWaveSystems->size() == 0))
			return;

		set<int> executionOrders;

		if (mainWaveSystems)
			for (map<int, vector<unsigned int>>::const_iterator it = mainWaveSystems->begin(); it != mainWaveSystems->end(); ++it)
				executionOrders.insert(it->first);

		if (threadedWaveSystems)
			for (map<int, vector<unsigned int>>::const_iterator it = threadedWaveSystems->begin(); it != threadedWaveSystems->end(); ++it)
				executionOrders.insert(it->first);

		thread* parallelTask = nullptr;

		for (int executionOrder : executionOrders)
		{
			if (threadedWaveSystems && threadedWaveSystems->contains(executionOrder))
			{
				const vector<unsigned int>& threadedSystemIDs = threadedWaveSystems->at(executionOrder);

				parallelTask = Parallel::ForEachTask(threadedSystemIDs, [waveSystemRegistry](unsigned int waveSystemID)
					{
						waveSystemRegistry->GetWaveSystem(waveSystemID).Run();
					});
			}

			if (mainWaveSystems && mainWaveSystems->contains(executionOrder))
			{
				const vector<unsigned int>& mainSystemIDs = mainWaveSystems->at(executionOrder);

				for (int i = 0; i < mainSystemIDs.size(); ++i)
					waveSystemRegistry->GetWaveSystem(mainSystemIDs[i]).Run();
			}

			if (!parallelTask)
				continue;

			parallelTask->join();
			delete parallelTask;
			parallelTask = nullptr;
		}
	}
}