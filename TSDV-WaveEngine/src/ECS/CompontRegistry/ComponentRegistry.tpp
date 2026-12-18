#ifndef WAVE_ENGINE_COMPONENT_REGISTRY_TPP
#define WAVE_ENGINE_COMPONENT_REGISTRY_TPP

#include "ComponentRegistry.h"

#include <utility>
#include <typeindex>
#include <algorithm>
#include <type_traits>

#include "ECS/Component/TypeComponent.h"
#include "ECS/ComponentContainer/ComponentContainer.h"

using namespace std;

namespace WaveEngine
{
	template<TypeComponent ...T>
	tuple<T&...> ComponentRegistry::AddComponents(unsigned int entity)
	{
		return tuple<T&...>{AddComponent<T>(entity)...};
	}

	template<TypeComponent T>
	T& ComponentRegistry::AddComponent(unsigned int entity)
	{
		type_index typeIndex = typeid(T);

		if constexpr (is_base_of_v<WaveBehaviour, T>)
		{
			waveBehavioursByEntityID[entity].push_back(typeIndex);
			entitiesPerComponents[typeid(WaveBehaviour)].insert(entity);

			if (find(waveBehavioursType.begin(), waveBehavioursType.end(), typeIndex) == waveBehavioursType.end())
				waveBehavioursType.push_back(typeIndex);
		}

		componentsPerEntity[entity].insert(typeIndex);
		entitiesPerComponents[typeIndex].insert(entity);

		if (!storages.contains(typeIndex))
			storages[typeIndex] = new ComponentContainer<T>();

		static_cast<ComponentContainer<T>*>(storages.at(typeIndex))->Add(entity, ++componentsCurrentID[typeIndex]);

		return static_cast<ComponentContainer<T>*>(storages.at(typeIndex))->Get(entity);
	}

	template<TypeComponent T>
	bool ComponentRegistry::HasStorage()
	{
		return storages.find(typeid(T)) != storages.end();
	}

	template<TypeComponent T>
	bool ComponentRegistry::Has(unsigned int entity)
	{
		return GetComponentStorage<T>().Has(entity);
	}

	template<TypeComponent T>
	T& ComponentRegistry::Get(unsigned int entity)
	{
		return GetComponentStorage<T>().Get(entity);
	}

	template<TypeComponent T>
	bool ComponentRegistry::TryGet(unsigned int entity, T*& component)
	{
		return GetComponentStorage<T>().TryGet(entity, component);
	}

	template<TypeComponent T>
	T* ComponentRegistry::TryGet(unsigned int entity)
	{
		return GetComponentStorage<T>().TryGet(entity);
	}

	template<TypeComponent T>
	void ComponentRegistry::RemoveComponentImmediate(unsigned int entity)
	{
		RemoveComponentImmediate(entity, typeid(T));
	}

	template<TypeComponent T>
	void ComponentRegistry::RemoveComponent(unsigned int entity)
	{
		RemoveComponent(entity, typeid(T));
	}

	template<TypeComponent T>
	ComponentContainer<T>& ComponentRegistry::GetComponentStorage()
	{
		return static_cast<ComponentContainer<T>&>(GetComponentStorage(typeid(T)));
	}

	template<TypeComponent T>
	ComponentContainer<T>& ComponentRegistry::CreateGetComponentStorage()
	{
		CreateComponentStorage<T>();

		return *static_cast<ComponentContainer<T>*>(storages.at(typeid(T)));
	}

	template<TypeComponent T>
	void ComponentRegistry::CreateComponentStorage()
	{
		type_index typeIndex = typeid(T);

		if (storages.contains(typeIndex))
			return;

		storages[typeIndex] = new ComponentContainer<T>();
	}

	template<TypeComponent T>
	ComponentContainer<T>* ComponentRegistry::TryGetComponentStorage()
	{
		type_index typeIndex = typeid(T);

		if (!storages.contains(typeIndex))
			return nullptr;

		return static_cast<ComponentContainer<T>*>(storages.at(typeIndex));
	}

	template<TypeComponent T>
	bool ComponentRegistry::TryGetComponentStorage(ComponentContainer<T>*& componentStorage)
	{
		componentStorage = TryGetComponentStorage<T>();

		return componentStorage;
	}

	template<TypeComponent T>
	T& ComponentRegistry::GetComponent(unsigned int entity)
	{
		return GetComponentStorage<T>().Get(entity);
	}
}
#endif