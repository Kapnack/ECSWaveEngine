#pragma once

#include "Export.h"
#include "ECS/WObject/WObject.h"

namespace WaveEngine
{
	class WaveSystemFactory;
	class WaveSystemRegistry;

	WAVEEXPORT class WaveSystem : public WObject
	{
	protected:

		WaveSystem();
		virtual ~WaveSystem();

		virtual void PreExecution();
		virtual void Execution();
		virtual void PostExecution();

	public:

		void Run();
	};
}