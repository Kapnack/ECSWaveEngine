#pragma once

#include <vector>
#include <string>
#include <typeindex>

#include "Export.h"
#include "ObjectNameSearch.h"
#include "ECS/Component/Component.h"
#include "EventSystem/EventSystem.h"
#include "ECS/Transform/ECSTransform.h"
#include "ECS/Component/TypeComponent.h"
#include "ECS/CompontRegistry/ComponentRegistry.h"

using namespace std;

namespace WaveEngine
{
	class BoundingBoxComp;
	class WaveObjectFactory;
	class WaveObjectRegistry;

	class WAVEEXPORT WaveObject : public WObject
	{
	private:

		bool isStatic = false;

		ComponentRegistry* GetComponentRegistry() const;
		EventSystem* GetEventSystem() const;
		WaveObjectRegistry* GetWaveObjectRegistry() const;
		WaveObjectFactory* GetWaveObjectFactory() const;

		WaveObject(unsigned int ID);

		friend class WObject;
		friend class WaveObjectFactory;
		friend class WaveObjectRegistry;

	public:

		template<TypeComponent... T>
		static WaveObject& Create(const char* name = nullptr);

		static WaveObject& Find(const char* name, ObjectNameSearch objectNamerSearch = ObjectNameSearch::Exact);
		static bool TryFind(const char* name, WaveObject*& waveObject, ObjectNameSearch objectNamerSearch = ObjectNameSearch::Exact);
		static WaveObject* TryFind(const char* name, ObjectNameSearch objectNamerSearch = ObjectNameSearch::Exact);
		static vector<WaveObject*> FindAll(const char* name, ObjectNameSearch objectNamerSearch = ObjectNameSearch::Contains);

		WaveObject();
		WaveObject(const char* name);
		~WaveObject();

		void SetName(const char* name);
		string GetName() const;

		void SetStatic(bool isStatic);
		bool GetIsStatic() const;

		ECSTransform& GetTransform() const;
		BoundingBoxComp& GetBounds() const;

		template<TypeComponent T>
		T& AddComponent();

		template<TypeComponent T>
		T& GetComponent() const;

		Component& GetComponent(type_index typeIndex) const;

		template<TypeComponent T>
		bool TryGetComponent(T*& component);

		template<TypeComponent T>
		T* TryGetComponent();

		//bool TryGetComponent(type_index typeIndex, Component*& component);
		//
		//Component* TryGetComponent(type_index typeIndex);

		template<TypeComponent T>
		void RemoveComponent();
	};
}

#include "WaveObject.tpp"