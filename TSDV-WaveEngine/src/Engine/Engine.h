#pragma once

#include "Export.h"
#include "Time/Time.h"
#include "WaveManager.h"
#include "Input/Input.h"
#include "Window/Window.h"
#include "Renderer/Renderer.h"
#include "WaveManagerConcept.h"
#include "MeshLogic/MeshLogic.h"
#include "FileReader/FileReader.h"
#include "WaveRandom/WaveRandom.h"
#include "ImGuiClass/ImGuiClass.h"
#include "ECS/Managers/DrawLogic.h"
#include "EventSystem/EventSystem.h"
#include "Material/MaterialRegistry.h"
#include "Material/MaterialFactory.h"
#include "ECS/WaveObject/WaveObject.h"
#include "CameraManager/CameraManager.h"
#include "Mesh/MeshFactory/MeshFactory.h"
#include "Mesh/MeshManager/MeshManager.h"
#include "ECS/RigidBody/RigidBodyLogic.h"
#include "TextureImporter/TextureManager.h"
#include "TextureImporter/TextureImporter.h"
#include "ECS/WaveObject/WaveObjectFactory.h"
#include "ECS/WaveObject/WaveObjectRegistry.h"
#include "ECS/CompontRegistry/ComponentRegistry.h"
#include "ECS/Managers/TransformLogic/TransformLogic.h"
#include "ECS/System/SystemExecution/WaveSystemExecution.h"
#include "ECS/Managers/WaveBehaviourLogic/WaveBehaviourLogic.h"
#include "ECS/Managers/BinarySpacePartition/BinarySpacePartition.h"


namespace WaveEngine
{
	class WAVEEXPORT Engine
	{
	private:

		Engine(WaveManager* waveManager);
		virtual ~Engine();

		void Run();

		void Init();

		void LateInit();

		void Dispose();

		void Update();

		void Draw();

		WaveManager* waveManager;

		DrawLogic drawLogic;
		TransformLogic transformLogic;
		MeshLogic meshLogic;
		RigidBodyLogic rigidBodyLogic;
		WaveBehaviourLogic waveBehaviourLogic;
		WaveSystemExecution waveSystemExecution;
		ImGuiClass imGui;

	protected:

		float GetDeltaTime() const;

		Renderer* GetRenderer() const;
		BinarySpacePartition* GetBinarySpacePartition() const;
		CameraManager* GetCameraManager() const;
		MaterialRegistry* GetMaterialRegistry() const;
		MaterialFactory* GetMaterialFactory() const;
		Input* GetInput() const;
		Time* GetTime() const;
		TextureManager* GetTextureManager() const;
		FileReader* GetFileReader() const;
		EventSystem* GetEventSystem() const;
		MeshFactory* GetMeshFactory() const;
		MeshManager* GetMeshManager() const;
		WaveObjectRegistry* GetWaveObjectRegistry() const;
		WaveObjectFactory* GetWaveObjectFactory() const;
		WaveRandom* GetWaveRandom() const;
		Window* GetWindow() const;
		TextureImporter* GetTextureImporter() const;
		ComponentRegistry* GetComponentRegistry() const;

	public:

		static bool isRunning;

		template<WaveManagerConcept T>
		static void StartEngine();

	};
}

#include "Engine.tpp"