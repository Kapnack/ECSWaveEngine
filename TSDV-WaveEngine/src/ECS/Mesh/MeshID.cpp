#include "MeshID.h"

namespace WaveEngine
{
	void MeshID::Copy(const Component& component)
	{
		Copy(static_cast<const MeshID&>(component));
	}

	void MeshID::Copy(const MeshID& meshID)
	{
		this->meshID = meshID.meshID;
	}
}
