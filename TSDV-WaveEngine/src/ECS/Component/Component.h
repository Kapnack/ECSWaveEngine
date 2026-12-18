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

		bool isActive = true;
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