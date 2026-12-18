#pragma once

#include "ServiceProvider/Service.h"

#include <set>
#include <vector>
#include <utility>
#include <typeindex>
#include <algorithm>
#include <type_traits>
#include <unordered_set>
#include <unordered_map>

#include "ECS/Component/Component.h"
#include "ECS/Component/TypeComponent.h"
#include "ECS/ComponentContainer/ComponentContainer.h"

using namespace std;

namespace WaveEngine
{
	class WaveBehaviour;

	class ComponentRegistry : public Service
	{
	private:

		//TODO: Create a factory.
		unordered_map<type_index, unsigned int> componentsCurrentID;


		unordered_map<type_index, IStorage*> storages;
		unordered_map<unsigned int, unordered_set<type_index>> componentsPerEntity;
		set<pair<unsigned int, type_index>> componentsToRemovePerEntity;
		unordered_map<unsigned int, vector<type_index>> waveBehavioursByEntityID;
		unordered_map<type_index, set<unsigned int>> entitiesPerComponents;
		vector<type_index> waveBehavioursType;


	public:

		ComponentRegistry();
		~ComponentRegistry();

		void Update();

		void CopyComponent(unsigned int dst, unsigned int src, type_index typeIndex);

		template<TypeComponent... T>
		tuple<T&...> AddComponents(unsigned int entity);

		template<TypeComponent T>
		T& AddComponent(unsigned int entity);

		Component& AddComponent(unsigned int entity, type_index typeIndex);

		template<TypeComponent T>
		bool HasStorage();

		template<TypeComponent T>
		bool Has(unsigned int entity);

		template<TypeComponent T>
		T& Get(unsigned int entity);

		vector<WaveBehaviour*> GetBehaviours();

		vector<WaveBehaviour*> GetWaveBehaviours(unsigned int entity);

		void RemoveAllComponents(unsigned int entity);

		template<TypeComponent T>
		bool TryGet(unsigned int entity, T*& component);

		template<TypeComponent T>
		T* TryGet(unsigned int entity);

		vector<Component*> GetAll(type_index typeIndex);

		template<TypeComponent T>
		void RemoveComponentImmediate(unsigned int entity);

		void RemoveComponentImmediate(unsigned int entity, type_index typeIndex);

		template<TypeComponent T>
		void RemoveComponent(unsigned int entity);

		void RemoveComponent(unsigned int entity, type_index typeIndex);

		template<TypeComponent T>
		ComponentContainer<T>& GetComponentStorage();

		IStorage& GetComponentStorage(type_index typeIndex);

		template<TypeComponent T>
		ComponentContainer<T>& CreateGetComponentStorage();

		template<TypeComponent T>
		void CreateComponentStorage();

		template<TypeComponent T>
		ComponentContainer<T>* TryGetComponentStorage();

		template<TypeComponent T>
		bool TryGetComponentStorage(ComponentContainer<T>*& componentStorage);

		template<TypeComponent T>
		T& GetComponent(unsigned int entity);

		Component& GetComponent(unsigned int entity, type_index typeIndex);

		unordered_set<type_index>& GetComponentsType(unsigned int entity);
	};
}

#include "ComponentRegistry.tpp"