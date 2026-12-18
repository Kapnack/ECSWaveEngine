#pragma once

#include "ECS/Component/Component.h"

#include "Export.h"
#include "Mesh/Mesh.h"

namespace WaveEngine
{
	struct WAVEEXPORT MeshID : public Component
	{
	private:

		void Copy(const Component& component) override;
		void Copy(const MeshID& component);

	public:

		unsigned int meshID = WObject::NULL_OBJECT;

		MeshID() : Component()
		{
		}
	};
}