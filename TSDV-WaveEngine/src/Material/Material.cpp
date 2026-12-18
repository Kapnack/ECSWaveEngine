#include "Material.h"

#include <string>
#include <GL/glew.h>

#include "Color/Color.h"
#include "MaterialRegistry.h"
#include "ECS/WObject/WObject.h"
#include "Material/MaterialFactory.h"
#include "ServiceProvider/ServiceProvider.h"
#include "WaveMaterialBehaviour/WaveMaterialBehaviour.h"

using namespace std;

namespace WaveEngine
{
	Material::Material() : WObject()
	{
	}

	Material::~Material()
	{
	}

	Material* Material::Create(const char* name, const char* vertexShader, const char* fragmentShader)
	{
		return ServiceProvider::Instance().Get<MaterialFactory>()->CreateMaterial(name, vertexShader, fragmentShader);
	}

	Material* Material::Load(const char* name, const char* vertexShaderDir, const char* fragmentShaderDir)
	{
		return ServiceProvider::Instance().Get<MaterialFactory>()->LoadMaterial(name, vertexShaderDir, fragmentShaderDir);
	}

	WaveMaterialBehaviour* Material::GetBehaviour() const
	{
		return ServiceProvider::Instance().Get<MaterialRegistry>()->GetMaterialBehaviour(GetID());
	}

	bool Material::TryGetBehaviour(WaveMaterialBehaviour*& waveMaterialBehaviour) const
	{
		return ServiceProvider::Instance().Get<MaterialRegistry>()->TryGetMaterialBehaviour(GetID(), waveMaterialBehaviour);
	}

	const string& Material::GetName() const
	{
		return name;
	}

	Color Material::GetColor() const
	{
		return color;
	}

	float Material::GetMetallic() const
	{
		return metalic;
	}

	float Material::GetRoughness() const
	{
		return roughness;
	}

	unsigned int Material::GetGPUID() const
	{
		return gpuID;
	}

	void Material::SetTexture(const std::string& uniformName, unsigned int ID)
	{
		textures[uniformName] = ID;
	}

	void Material::AddAlbedoTexture(const unsigned int& textureGPUID)
	{
		const string albedoParamName = "uAlbedo";

		SetTexture(albedoParamName, textureGPUID);
	}

	void Material::AddNormalMap(const unsigned int& textureGPUID)
	{
		const string albedoParamName = "uNormal";

		SetTexture(albedoParamName, textureGPUID);
	}

	void Material::SetName(const string& name)
	{
		this->name = name;
	}

	void Material::AddUniform(const std::string& name, const GLenum& type, const GLint& location, const GLint& size)
	{
		if (location == -1)
			return;

		uniforms[name] = { name, type, location, size };

		if (type == GL_SAMPLER_2D)
			samplerUniforms.push_back(&uniforms[name]);
	}

	void Material::SetColor(Color color)
	{
		this->color = color;
	}

	void Material::SetMetallic(float metallic)
	{
		this->metalic = metallic;
	}

	void Material::SetRoughness(float roughtness)
	{
		this->roughness = roughtness;
	}

	void Material::SetVec2(const std::string& name, Vector2 value)
	{
		SetVec2(name, value.x, value.y);
	}

	void Material::SetVec2(const std::string& name, float x, float y)
	{
		unordered_map<string, Uniform>::iterator it = uniforms.find(name);
		if (it == uniforms.end())
			return;

		glUniform2f(it->second.location, x, y);
	}

	void Material::SetVec3(const std::string& name, Vector3 value)
	{
		SetVec3(name, value.x, value.y, value.z);
	}

	void Material::SetVec3(const std::string& name, float x, float y, float z)
	{
		unordered_map<string, Uniform>::iterator it = uniforms.find(name);
		if (it == uniforms.end())
			return;

		glUniform3f(it->second.location, x, y, z);
	}

	void Material::SetVec4(const std::string& name, const Vector4& value)
	{
		SetVec4(name, value.x, value.y, value.z, value.w);
	}

	void Material::SetVec4(const std::string& name, Color value)
	{
		SetVec4(name, value.r, value.g, value.b, value.a);
	}

	void Material::SetVec4(const std::string& name, float x, float y, float z, float w)
	{
		unordered_map<string, Uniform>::iterator it = uniforms.find(name);
		if (it == uniforms.end())
			return;

		glUniform4f(it->second.location, x, y, z, w);
	}

	void Material::SetMat4(const std::string& name, const Matrix4x4& value)
	{
		unordered_map<string, Uniform>::iterator it = uniforms.find(name);
		if (it == uniforms.end())
			return;

		glUniformMatrix4fv(it->second.location, it->second.size, GL_FALSE, &value.m00);
	}

	void Material::SetFloat(const std::string& name, float value)
	{
		unordered_map<string, Uniform>::iterator it = uniforms.find(name);
		if (it == uniforms.end())
			return;

		glUniform1fv(it->second.location, it->second.size, &value);
	}

	void Material::SetInt(const std::string& name, const int& value)
	{
		unordered_map<string, Uniform>::iterator it = uniforms.find(name);
		if (it == uniforms.end())
			return;

		glUniform1i(it->second.location, value);
	}

	void Material::SetBool(const std::string& name, const bool& value)
	{
		unordered_map<string, Uniform>::iterator it = uniforms.find(name);
		if (it == uniforms.end())
			return;

		glUniform1i(it->second.location, value);
	}

	void Material::Bind()
	{
		glUseProgram(gpuID);

		unsigned int textureSlot = 0;
		for (Uniform* u : samplerUniforms)
		{
			unordered_map<string, unsigned int>::iterator it = textures.find(u->name);
			if (it == textures.end())
			{
				SetBool("has" + u->name, false);
				continue;
			}

			glActiveTexture(GL_TEXTURE0 + textureSlot);
			glBindTexture(GL_TEXTURE_2D, it->second);
			glUniform1i(u->location, textureSlot++);
			SetBool("has" + u->name, true);
		}

		SetVec4("uMatColor", color);
		SetFloat("uMetallic", metalic);
		SetFloat("uRoughness", roughness);
	}

	void Material::UnBind()
	{
		glUseProgram(NULL);
	}
}