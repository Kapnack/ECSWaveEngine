#ifndef WAVE_ENGINE_MATERIAL_MANAGER
#define WAVE_ENGINE_MATERIAL_MANAGER

#include "MaterialRegistry.h"
#include "MaterialBehaviourConcept.h"

namespace WaveEngine
{
	template<MaterialBehaviourConcept T>
	void MaterialRegistry::SetMaterialBehaviour(unsigned int materialID)
	{
		if (materialsBehaviours.contains(materialID))
			delete materialsBehaviours[materialID];

		materialsBehaviours[materialID] = new T();
		materialsBehaviours[materialID]->Init();
		materialsBehaviours[materialID]->LateInit();
	}
}

#endif
