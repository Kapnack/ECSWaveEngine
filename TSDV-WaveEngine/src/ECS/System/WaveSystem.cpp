#include "WaveSystem.h"

namespace WaveEngine
{
	WaveSystem::WaveSystem()
	{
	}

	WaveSystem::~WaveSystem()
	{
	}

	void WaveSystem::Run()
	{
		PreExecution();
		Execution();
		PostExecution();
	}

	void WaveSystem::PreExecution()
	{
	}

	void WaveSystem::Execution()
	{
	}

	void WaveSystem::PostExecution()
	{
	}
}