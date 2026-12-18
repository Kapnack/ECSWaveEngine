#pragma once

#include <new>
#include <vector>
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

		virtual void Add(unsigned int entitiy) = 0;

		virtual bool Has(unsigned int entity) const = 0;

		virtual void Remove(unsigned int entity) = 0;

		virtual Component& GetBase(unsigned int entity) = 0;
		virtual vector<Component*> GetBaseComponents() = 0;

		virtual void CopyComponent(unsigned int dst, unsigned int src) = 0;

		virtual constexpr bool GetIsTypeWaveBehaviour() { return false; };

		virtual WaveBehaviour* GetAsWaveBehaviour(unsigned int entity) { return nullptr; }
	};

	template <TypeComponent T>
	class ComponentContainer : public IStorage
	{
	private:

		vector<T> components;
		vector<unsigned int> entities;
		vector<unsigned int> componentByEntity;

		unsigned int ToSlot(int index)
		{
			return static_cast<unsigned int>(index) + 1;
		}

		int ToIndex(unsigned int slot)
		{
			return slot - 1;
		}

	public:

		void Add(unsigned int entity) override
		{
			if (entity == WObject::NULL_OBJECT)
				return;

			if (entity >= componentByEntity.size())
				componentByEntity.resize(entity + 1, WObject::NULL_OBJECT);

			size_t index = components.size();

			components.emplace_back();
			entities.push_back(entity);

			componentByEntity[entity] = ToSlot(index);

			T& component = Get(entity);

			component.SetID(entity);
			component.SetActive(true);
			component.Init();
			component.LateInit();
		}

		bool Has(unsigned int entity) const override
		{
			if (entity == WObject::NULL_OBJECT || entity >= componentByEntity.size())
				return false;

			return componentByEntity[entity] != WObject::NULL_OBJECT;
		}

		void Remove(unsigned int entity) override
		{
			Get(entity).SetActive(false);
			Get(entity).Dispose();

			size_t index = ToIndex(componentByEntity[entity]);
			size_t lastIndex = components.size() - 1;

			if (index != lastIndex)
			{
				components[index] = components[lastIndex];

				entities[index] = entities[lastIndex];

				componentByEntity[entities[index]] = ToSlot(index);
			}

			components.pop_back();
			entities.pop_back();

			componentByEntity[entity] = WObject::NULL_OBJECT;
		}

		T& Get(unsigned int entity)
		{
			return components.at(ToIndex(componentByEntity[entity]));
		}

		T* TryGet(unsigned int entity)
		{
			if (!Has(entity))
				return nullptr;

			return &components[ToIndex(componentByEntity[entity])];
		}

		Component& GetBase(unsigned int entity) override
		{
			return *static_cast<Component*>(&Get(entity));
		}

		T& GetFirst()
		{
			typename std::vector<T>::iterator it = components.begin();
			return *it;
		}

		bool TryGet(unsigned int entity, T*& component)
		{
			component = TryGet(entity);
			return component != nullptr;
		}

		vector<T>& GetComponents()
		{
			return components;
		}

		vector<Component*> GetBaseComponents()
		{
			vector<Component*> componentAsBase;

			for (T& component : components)
				componentAsBase.push_back(&component);

			return componentAsBase;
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
			Component& destiny = static_cast<Component&>(Get(dst));
			Component& source = static_cast<Component&>(Get(src));

			destiny.Copy(source);
		}

		T& operator[](unsigned int entityID)
		{
			return Get(entityID);
		}
	};
}