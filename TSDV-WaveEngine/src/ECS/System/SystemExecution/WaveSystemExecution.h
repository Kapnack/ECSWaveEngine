#pragma once

#include "ECS/System/WaveSystem.h"
#include "ECS/System/SystemRegistry/WaveSystemRegistry.h"

namespace WaveEngine
{
	class WaveSystemExecution final
	{
	private:

		WaveSystemRegistry* GetWaveSystemRegistry() const;

	public:

		void Update();
	};
}