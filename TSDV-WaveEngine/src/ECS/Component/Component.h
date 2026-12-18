#pragma once

#include "Export.h"
#include "TypeComponent.h"
#include "ECS/WObject/WObject.h"

namespace WaveEngine
{
	class WaveObject;
	class ECSTransform;
	class BoundingBoxComp;

	template<TypeComponent T>
	class ComponentContainer;

	class WAVEEXPORT Component : public WObject
	{
	private:

		template<TypeComponent T>
		friend class ComponentContainer;

		unsigned int ownerID = WObject::NULL_OBJECT;
		bool isActive = true;

		void SetOwnerID(unsigned int ownerID);

		virtual void Copy(const Component& component);

	public:

		Component();
		virtual ~Component();

		virtual void Init();
		virtual void LateInit();
		virtual void Dispose();

		WaveObject& GetWaveObject() const;

		ECSTransform& GetTransform() const;

		BoundingBoxComp& GetBounds() const;

		virtual void SetActive(bool isActive);
		bool GetIsActive() const;
	};
}