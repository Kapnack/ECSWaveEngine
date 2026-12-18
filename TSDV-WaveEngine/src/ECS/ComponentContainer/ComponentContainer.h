#pragma once

#include <vector>
#include <unordered_map>
#include <algorithm>
#include <stdexcept>
#include <cassert>
#include <utility>
#include <type_traits>

#include "ECS/Component/Component.h"
#include "ECS/Component/TypeComponent.h"
#include <ECS/WObject/WObject.h>

using namespace std;

namespace WaveEngine
{
	class WaveBehaviour;

	class IStorage
	{
	public:

		IStorage()
		{
		}

		virtual ~IStorage()
		{
		}

		virtual void Add(unsigned int entity, unsigned int componentID) = 0;

		virtual bool Has(unsigned int entity) const = 0;

		virtual unsigned int Count(unsigned int entity) const = 0;

		virtual void Remove(unsigned int entity) = 0;

		virtual Component& GetBase(unsigned int entity) = 0;
		virtual vector<Component*> GetBaseComponents() = 0;

		virtual void CopyComponent(unsigned int dst, unsigned int src) = 0;

		virtual constexpr bool GetIsTypeWaveBehaviour() { return false; }

		virtual WaveBehaviour* GetAsWaveBehaviour(unsigned int entity) { return nullptr; }
	};

	template <TypeComponent T>
	class ComponentContainer : public IStorage
	{
	private:

		vector<T> components;
		vector<unsigned int> entities;
		vector<vector<int>> indicesByEntity;
		unordered_map<unsigned int, int> indexByID;

		vector<int>* FindIndices(unsigned int entity)
		{
			if (entity >= indicesByEntity.size())
				return nullptr;

			vector<int>& indices = indicesByEntity[entity];

			return indices.empty() ? nullptr : &indices;
		}

		const vector<int>* FindIndices(unsigned int entity) const
		{
			if (entity >= indicesByEntity.size())
				return nullptr;

			const vector<int>& indices = indicesByEntity[entity];

			return indices.empty() ? nullptr : &indices;
		}

		void Validate()
		{
#ifndef NDEBUG
			assert(components.size() == entities.size());
			assert(indexByID.size() == components.size());

			for (int i = 0; i < static_cast<int>(components.size()); ++i)
			{
				assert(indexByID.at(components[i].GetID()) == i);

				const vector<int>& owned = indicesByEntity.at(entities[i]);
				assert(find(owned.begin(), owned.end(), i) != owned.end());
			}

			for (unsigned int entity = 0; entity < indicesByEntity.size(); ++entity)
				for (int index : indicesByEntity[entity])
					assert(entities.at(index) == entity);
#endif
		}

		void RemoveByID(unsigned int componentID)
		{
			unordered_map<unsigned int, int>::iterator found = indexByID.find(componentID);

			if (found == indexByID.end())
				return;

			const unsigned int owner = entities[found->second];

			Component& componentToRemove = static_cast<Component&>(components[found->second]);

			componentToRemove.SetActive(false);
			componentToRemove.Dispose();

			found = indexByID.find(componentID);

			if (found == indexByID.end())
				return;

			const int index = found->second;
			const int last = static_cast<int>(components.size()) - 1;

			indexByID.erase(found);

			vector<int>& mine = indicesByEntity[owner];
			mine.erase(remove(mine.begin(), mine.end(), index), mine.end());

			if (index != last)
			{
				const unsigned int movedEntity = entities[last];
				const unsigned int movedID = components[last].GetID();

				components[index] = std::move(components[last]);

				components[index].SetID(movedID);
				components[index].SetOwnerID(movedEntity);

				entities[index] = movedEntity;
				indexByID[movedID] = index;

				vector<int>& theirs = indicesByEntity[movedEntity];
				replace(theirs.begin(), theirs.end(), last, index);
			}

			components.pop_back();
			entities.pop_back();

			Validate();
		}

	public:

		void Add(unsigned int entity, unsigned int componentID) override
		{
			if (entity == WObject::NULL_OBJECT || componentID == WObject::NULL_OBJECT)
				return;

			if (indexByID.contains(componentID))
				return;

			if (entity >= indicesByEntity.size())
				indicesByEntity.resize(entity + 1);

			const int index = static_cast<int>(components.size());

			components.emplace_back();
			entities.push_back(entity);
			indexByID[componentID] = index;
			indicesByEntity[entity].push_back(index);

			Component& component = static_cast<Component&>(components[index]);

			component.SetID(componentID);
			component.SetOwnerID(entity);
			component.SetActive(true);
			component.Init();

			unordered_map<unsigned int, int>::iterator it = indexByID.find(componentID);

			if (it != indexByID.end())
				components[it->second].LateInit();

			Validate();
		}

		bool Has(unsigned int entity) const override
		{
			return FindIndices(entity) != nullptr;
		}

		bool HasID(unsigned int componentID) const
		{
			if (componentID == WObject::NULL_OBJECT)
				return false;

			return indexByID.contains(componentID);
		}

		unsigned int Count(unsigned int entity) const override
		{
			const vector<int>* indices = FindIndices(entity);

			return indices ? static_cast<unsigned int>(indices->size()) : 0u;
		}

		void Remove(unsigned int entity) override
		{
			vector<int>* indices = FindIndices(entity);

			if (!indices)
				return;

			vector<unsigned int> ids;
			ids.reserve(indices->size());

			for (int index : *indices)
				ids.push_back(components[index].GetID());

			for (unsigned int id : ids)
				RemoveByID(id);
		}

		void RemoveByComponentID(unsigned int componentID)
		{
			RemoveByID(componentID);
		}

		T& GetByID(unsigned int componentID)
		{
			return components.at(indexByID.at(componentID));
		}

		T& Get(unsigned int entity)
		{
			vector<int>* indices = FindIndices(entity);

			if (!indices)
				throw out_of_range("ComponentContainer::Get: entity has no component of this type");

			return components.at(indices->front());
		}

		vector<T*> GetAll(unsigned int entity)
		{
			vector<T*> result;

			if (vector<int>* indices = FindIndices(entity))
			{
				result.reserve(indices->size());

				for (int index : *indices)
					result.push_back(&components[index]);
			}

			return result;
		}

		T* TryGet(unsigned int entity)
		{
			vector<int>* indices = FindIndices(entity);

			if (!indices)
				return nullptr;

			return &components.at(indices->front());
		}

		bool TryGet(unsigned int entity, T*& component)
		{
			component = TryGet(entity);
			return component != nullptr;
		}

		Component& GetBase(unsigned int entity) override
		{
			return static_cast<Component&>(Get(entity));
		}

		T& GetFirst()
		{
			return components.at(0);
		}

		T* TryGetByID(unsigned int componentID)
		{
			unordered_map<unsigned int, int>::iterator it = indexByID.find(componentID);

			if (it == indexByID.end())
				return nullptr;

			return &components[it->second];
		}

		bool TryGetByID(unsigned int componentID, T*& component)
		{
			component = TryGetByID(componentID);
			return component != nullptr;
		}

		vector<T>& GetComponents()
		{
			return components;
		}

		vector<Component*> GetBaseComponents() override
		{
			vector<Component*> componentAsBase;
			componentAsBase.reserve(components.size());

			for (T& component : components)
				componentAsBase.push_back(&component);

			return componentAsBase;
		}

		vector<Component*> GetBaseComponents(unsigned int entity)
		{
			vector<Component*> result;

			if (vector<int>* indices = FindIndices(entity))
			{
				result.reserve(indices->size());

				for (int index : *indices)
					result.push_back(&components[index]);
			}

			return result;
		}

		const vector<unsigned int>& GetEntities() const
		{
			return entities;
		}

		constexpr bool GetIsTypeWaveBehaviour() override
		{
			return std::is_base_of_v<WaveBehaviour, T>;
		}

		WaveBehaviour* GetAsWaveBehaviour(unsigned int entity) override
		{
			if constexpr (std::is_base_of_v<WaveBehaviour, T>)
			{
				if (Has(entity))
					return &Get(entity);
			}

			return nullptr;
		}

		void CopyComponent(unsigned int dst, unsigned int src) override
		{
			vector<int>* from = FindIndices(src);
			vector<int>* to = FindIndices(dst);

			if (!from || !to)
				return;

			const size_t count = min(from->size(), to->size());

			for (size_t i = 0; i < count; ++i)
			{
				Component& destiny = static_cast<Component&>(components[(*to)[i]]);
				const Component& source = static_cast<Component&>(components[(*from)[i]]);

				const unsigned int id = destiny.GetID();

				destiny.Copy(source);

				destiny.SetID(id);
				destiny.SetOwnerID(dst);
			}
		}

		T& operator[](unsigned int entityID)
		{
			return Get(entityID);
		}
	};
}