#ifndef WAVE_ENGINE_MATERIAL
#define WAVE_ENGINE_MATERIAL

#include "Material.h"
#include "MaterialRegistry.h"
#include "MaterialBehaviourConcept.h"
#include "ServiceProvider/ServiceProvider.h"

namespace WaveEngine
{
	template<MaterialBehaviourConcept T>
	void Material::SetBehaviour()
	{
		ServiceProvider::Instance().Get<MaterialRegistry>()->SetMaterialBehaviour<T>(GetID());
	}
}

#endif