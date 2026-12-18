#include "WaveObjectFactory.h"

#include <string>

#include "WaveObject.h"
#include "WaveObjectRegistry.h"
#include "ServiceProvider/Service.h"
#include "ECS/Transform/ECSTransform.h"
#include "ServiceProvider/ServiceProvider.h"
#include "ECS/BoundingBoxComp/BoundingBoxComp.h"
#include "ECS/CompontRegistry/ComponentRegistry.h"
#include "ECS/OrientedBoundingBoxComp/OrientedBoundingBoxComp.h"
#include <typeindex>
#include <vector>

namespace WaveEngine
{
	WaveObjectFactory::WaveObjectFactory() : Service()
	{

	}

	WaveObjectFactory::~WaveObjectFactory()
	{
	}

	WaveObject& WaveObjectFactory::Instantiate(const char* name)
	{
		WaveObject* newWaveObject = CreateNewWaveObject();

		GetWaveObjectRegistry()->AddObject(newWaveObject, name != nullptr ? name : "WaveObject_" + to_string(currentObjectID));

		return *newWaveObject;
	}

	WaveObject& WaveObjectFactory::Instantiate(WaveObject& waveObject, const char* name)
	{
		WaveObject* newWaveObject = CreateNewWaveObject();

		GetWaveObjectRegistry()->AddObject(newWaveObject, GetWaveObjectRegistry()->GetValidName(name != nullptr ? name : waveObject.GetName().c_str()));

		CloneHierarchy(*newWaveObject, waveObject);

		newWaveObject->GetTransform().ForceDirty();

		return *newWaveObject;
	}

	WaveObject* WaveObjectFactory::CreateNewWaveObject()
	{
		WaveObject* newWaveObject = new WaveObject();
		newWaveObject->SetID(++currentObjectID);
		AddDefaultComponents(*newWaveObject);

		return newWaveObject;
	}

	void WaveObjectFactory::AddDefaultComponents(WaveObject& waveObject)
	{
		waveObject.AddComponent<ECSTransform>();
		waveObject.AddComponent<BoundingBoxComp>();
		waveObject.AddComponent<OrientedBoundingBoxComp>();
	}

	void WaveObjectFactory::CloneHierarchy(WaveObject& newWaveObject, WaveObject& sampleObject)
	{
		vector<type_index> types(GetComponenetRegistry()->GetComponentsType(sampleObject).begin(),
			GetComponenetRegistry()->GetComponentsType(sampleObject).end());

		for (type_index type : types)
		{
			GetComponenetRegistry()->AddComponent(newWaveObject, type);
			GetComponenetRegistry()->CopyComponent(newWaveObject, sampleObject, type);
		}

		newWaveObject.SetStatic(sampleObject.GetIsStatic());

		for (WaveObject* sampleChild : sampleObject.GetTransform().GetChilds())
		{
			WaveObject& newChild = Instantiate(*sampleChild);

			newWaveObject.GetTransform().AddChild(newChild.GetID());
			newChild.GetTransform().SetParent(newWaveObject.GetID());
		}
	}

	ComponentRegistry* WaveObjectFactory::GetComponenetRegistry()
	{
		return ServiceProvider::Instance().Get<ComponentRegistry>();
	}

	WaveObjectRegistry* WaveObjectFactory::GetWaveObjectRegistry()
	{
		return ServiceProvider::Instance().Get<WaveObjectRegistry>();
	}
}
