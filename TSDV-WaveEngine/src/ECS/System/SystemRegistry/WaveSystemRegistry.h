#pragma once

#include <map>
#include <vector>

#include "ECS/System/WaveSystem.h"
#include "ServiceProvider/Service.h"

using namespace	std;

namespace WaveEngine
{
	class WaveSystemFactory;

	class WaveSystemRegistry final : public Service
	{
	private:

		map<unsigned int, WaveSystem*> waveSystems;
		map<int, vector<unsigned int>> mainWaveSystems;
		map<int, vector<unsigned int>> threadedWaveSystems;

		void AddMainWaveSystem(WaveSystem*& waveSystem, int executionOrder);
		void AddThreadedWaveSystem(WaveSystem*& waveSystem, int executionOrder);

		friend class WaveSystemFactory;

	public:

		WaveSystemRegistry();
		~WaveSystemRegistry();

		const map<int, vector<unsigned int>>& GetMainWaveSystems() const;
		const map<int, vector<unsigned int>>& GetThreadedWaveSystems() const;

		WaveSystem& operator[](unsigned int waveSystemID);

		WaveSystem& GetWaveSystem(unsigned int waveSystemID);
	};
}