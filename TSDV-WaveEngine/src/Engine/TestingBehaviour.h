#pragma once

#include <Export.h>

#include "Time/Time.h"
#include "ImGuiClass/ImGuiClass.h"
#include "WaveMath/Vector3/Vector3.h"
#include "ECS/WaveObject/WaveObject.h"
#include "ECS/WaveBehaviour/WaveBehaviour.h"
#include <ECS/Camera/Camera.h>
#include <ECS/Transform/ECSTransform.h>
#include <Input/Input.h>
#include <Window/Window.h>

namespace WaveEngine
{
	class WAVEEXPORT TanakaWaveBehaviour final : public WaveBehaviour
	{
	private:

		WaveObject* tanakaPopSoda = nullptr;

	public:

		TanakaWaveBehaviour() : WaveBehaviour()
		{

		}

		void Init() override
		{
			const float defaultSize = 32.0f;
			const char* tanakaPopSodaAsset = "Models/Tanaka/source/Tanaka_Pop_Soda.fbx";

			tanakaPopSoda = &Instantiate(tanakaPopSodaAsset);

			tanakaPopSoda->GetTransform().SetPosition(Vector3::Right() * (defaultSize * 0.5f));
			tanakaPopSoda->GetTransform().SetScale(Vector3::One() * defaultSize);
			tanakaPopSoda->GetTransform().Rotate(Vector3::Y() * -90.0f);

			Camera& camera = GetWaveObject().AddComponent<Camera>();
			camera.SetFarPlane(1000000.0f);
			camera.SetNearPlane(0.1f);
			camera.SetOrthographic(false);
			GetTransform().SetPosition(Vector3::Zero());

			Window::Get().SetSize(800, 800);

			Window::Get().SetIcon(Texture::Import("Sprites/whiteImage.png"));

			WaveObject& tanakaClone = Instantiate(*tanakaPopSoda);
			tanakaClone.GetTransform().Translate(Vector3::X() * 1000);
		}

		void Update() override
		{
			const float camereSpeed = 180.0f * Time::Get().GetDeltaTime();

			if (Input::Get().IsKeyPressed(Keys::W))
				GetTransform().Translate(GetTransform().GetForward() * camereSpeed);

			if (Input::Get().IsKeyPressed(Keys::S))
				GetTransform().Translate(GetTransform().GetBack() * camereSpeed);

			if (Input::Get().IsKeyPressed(Keys::A))
				GetTransform().Translate(GetTransform().GetLeft() * camereSpeed);

			if (Input::Get().IsKeyPressed(Keys::D))
				GetTransform().Translate(GetTransform().GetRight() * camereSpeed);

			if (Input::Get().IsKeyPressed(Keys::SPACE))
				GetTransform().Translate(Vector3::Up() * camereSpeed);

			if (Input::Get().IsKeyPressed(Keys::LEFT_CONTROL))
				GetTransform().Translate(Vector3::Down() * camereSpeed);

			if (Input::Get().IsKeyPressed(Keys::Q))
				GetTransform().Rotate(Vector3::Up() * camereSpeed);

			if (Input::Get().IsKeyPressed(Keys::E))
				GetTransform().Rotate(Vector3::Down() * camereSpeed);

			if (Input::Get().IsKeyPressed(Keys::Z))
				GetTransform().Rotate(Vector3::Left() * camereSpeed);

			if (Input::Get().IsKeyPressed(Keys::X))
				GetTransform().Rotate(Vector3::Right() * camereSpeed);

			if (!tanakaPopSoda)
				return;

			if (Input::Get().IsKeyPressed(Keys::P))
			{
				Destroy(*tanakaPopSoda);
				tanakaPopSoda = nullptr;
			}

			if (Input::Get().IsKeyPressed(Keys::R))
				if (tanakaPopSoda->GetTransform().GetChilds().size() > 0)
					DestroyImmediate(*tanakaPopSoda->GetTransform().GetChilds()[0]);

			if (Input::Get().IsKeyPressed(Keys::UP))
				tanakaPopSoda->GetTransform().Translate(GetTransform().GetForward() * camereSpeed);

			if (Input::Get().IsKeyPressed(Keys::DOWN))
				tanakaPopSoda->GetTransform().Translate(GetTransform().GetBack() * camereSpeed);

			if (Input::Get().IsKeyPressed(Keys::LEFT))
				tanakaPopSoda->GetTransform().Translate(GetTransform().GetLeft() * camereSpeed);

			if (Input::Get().IsKeyPressed(Keys::RIGHT))
				tanakaPopSoda->GetTransform().Translate(GetTransform().GetRight() * camereSpeed);
		}
	};
}