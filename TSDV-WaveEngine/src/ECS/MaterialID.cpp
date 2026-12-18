#include "MaterialID.h"

namespace WaveEngine
{
	void MeshRenderer::Copy(const Component& component)
	{
		Copy(static_cast<const MeshRenderer&>(component));
	}

	void MeshRenderer::Copy(const MeshRenderer& meshRenderer)
	{
		materialID = meshRenderer.materialID;
	}
}