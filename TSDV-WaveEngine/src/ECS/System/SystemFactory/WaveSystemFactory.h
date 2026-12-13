#pragma once

#include "ECS/System/WaveSystem.h"
#include "ServiceProvider/Service.h"
#include "ECS/System/SystemRegistry/WaveSystemRegistry.h"

namespace WaveEngine
{
	class Engine;

	class WaveSystemFactory final : public Service
	{
	private:

		unsigned int currentSystemID;

		WaveSystemRegistry* GetWaveSystemRegistry() const;

		template<typename T>
		WaveSystem* CreateWaveSystem();

		friend class Engine;

	public:

		WaveSystemFactory();
		~WaveSystemFactory();

		template<typename T>
		void CreateMainWaveSystem(int executionOrder = 0);

		template<typename T>
		void CreateThreadedWaveSystem(int executionOrder = 0);
	};
}

#include "WaveSystemFactory.tpp"