#pragma once

#include "Material/Material.h"
#include "Component/Component.h"

namespace WaveEngine
{
	struct MeshRenderer : public Component
	{
	private:

		void Copy(const Component& component) override;
		void Copy(const MeshRenderer& component);

	public:

		unsigned int materialID = WObject::NULL_OBJECT;

		MeshRenderer() : Component()
		{
		}
	};
}