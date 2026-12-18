#include "MaterialRegistry.h"

#include <utility>
#include <GL/glew.h>
#include <string_view>
#include <unordered_map>

#include "Material.h"
#include "EventSystem/EventSystem.h"
#include "ServiceProvider/ServiceProvider.h"
#include "Material/Event/MaterialDelition.h"
#include "WaveMaterialBehaviour/WaveMaterialBehaviour.h"

namespace WaveEngine
{
	MaterialRegistry::MaterialRegistry()
	{
	}

	MaterialRegistry::~MaterialRegistry()
	{
		for (unordered_map<unsigned int, Material*>::iterator it = materials.begin(); it != materials.end(); ++it)
			delete it->second;

		for (unordered_map<unsigned int, WaveMaterialBehaviour*>::iterator it = materialsBehaviours.begin(); it != materialsBehaviours.end(); ++it)
			delete it->second;

		materials.clear();
		materialsBehaviours.clear();
	}

	unsigned int MaterialRegistry::GetMaterial(const string_view name)
	{
		if (!materialsIDByName.contains(name.data()))
			return WObject::NULL_OBJECT;

		return materialsIDByName[name.data()];
	}

	void MaterialRegistry::Destroy(Material& material)
	{
		Destroy(material.ID);
	}

	void MaterialRegistry::Destroy(unsigned int ID)
	{
		materialsToDestroy.insert(ID);
	}

	void MaterialRegistry::SaveMaterial(Material*& material)
	{
		materials[material->GetID()] = material;
		materialsIDByName[material->GetName()] = material->GetID();
	}

	void MaterialRegistry::DestroyMaterialBehaviour(unsigned int materialID)
	{
		delete materialsBehaviours[materialID];
		materialsBehaviours.erase(materialID);
	}

	void MaterialRegistry::UpdateMaterials()
	{
		for (unordered_map<unsigned int, WaveMaterialBehaviour*>::iterator it = materialsBehaviours.begin(); it != materialsBehaviours.end(); ++it)
			it->second->Update();
	}

	void MaterialRegistry::Update()
	{
		for (unsigned int waveMaterialBehaviourID : waveMaterialBehaviourToDestroy)
			DestroyImmediateBehaviour(waveMaterialBehaviourID);

		for (unsigned int materialID : materialsToDestroy)
			DestroyImmediate(materialID);

		waveMaterialBehaviourToDestroy.clear();
		materialsToDestroy.clear();
	}

	Material& MaterialRegistry::GetMaterial(const unsigned int id)
	{
		return *materials.at(id);
	}

	WaveMaterialBehaviour* MaterialRegistry::GetMaterialBehaviour(const unsigned int id)
	{
		return materialsBehaviours.at(id);
	}

	bool MaterialRegistry::TryGetMaterialBehaviour(const unsigned int id, WaveMaterialBehaviour*& waveMaterialBehaviour)
	{
		waveMaterialBehaviour = nullptr;

		if (!materialsBehaviours.contains(id))
			return false;

		waveMaterialBehaviour = materialsBehaviours.at(id);

		return true;
	}

	unordered_map<unsigned int, Material*>& MaterialRegistry::GetMaterials()
	{
		return materials;
	}

	void MaterialRegistry::DestroyImmediate(Material& material)
	{
		DestroyImmediate(material.ID);
	}

	void MaterialRegistry::DestroyImmediate(unsigned int ID)
	{
		ServiceProvider::Instance().Get<EventSystem>()->Invoke<MaterialDelition>(ID);

		if (materialsBehaviours.contains(ID))
			DestroyImmediateBehaviour(ID);

		glDeleteProgram(*materials[ID]);
		delete materials[ID];
		materials.erase(ID);
	}

	void MaterialRegistry::Destroy(WaveMaterialBehaviour& waveMaterialBehaviour)
	{
		DestroyBehaviour(waveMaterialBehaviour.GetID());
	}

	void MaterialRegistry::DestroyBehaviour(unsigned int ID)
	{
		waveMaterialBehaviourToDestroy.insert(ID);
	}

	void MaterialRegistry::DestroyImmediate(WaveMaterialBehaviour& waveMaterialBehaviour)
	{
		DestroyImmediateBehaviour(waveMaterialBehaviour.GetID());
	}

	void MaterialRegistry::DestroyImmediateBehaviour(unsigned int ID)
	{
		materialsBehaviours[ID]->Dispose();
		delete materialsBehaviours[ID];
		materialsBehaviours.erase(ID);
	}
}
