
#pragma once
#include <Jolt/Jolt.h>
#include <Jolt/Physics/Body/BodyID.h>
#include<HUNT/Math/float3.h>
#include<HUNT/Math/quat.h>
#include <HUNT/Objects/Components/HUNTBaseComponent.h>
#include <HUNT/Objects/Components/HUNTTransformComponent.h>

namespace HUNT {
	class HUNTRigidBodyComponent : public HUNTBaseComponent
	{
	public:
		HUNTRigidBodyComponent() = default;
		~HUNTRigidBodyComponent() = default;

		JPH::BodyID GetBodyID() const {
			return bodyID;
		}

		void SetBodyID(JPH::BodyID id) {
			bodyID = id;
			isInitialised = true;
		}

		bool IsInitialised() const {
			return isInitialised;
		}

		void SetTransform(HUNT::HUNTTransformComponent* transformIn) {
			transform = transformIn;
			currentPosition = transform->position;
		}

		HUNT::HUNTTransformComponent* GetTransform() const {
			return transform;
		}

		//Only supporting boxes for physcis currently
		void SetMotionType(JPH::EMotionType type) {
			motionType = type;
		}

		JPH::EMotionType GetMotionType() const {
			return motionType;
		}

		void SetBoxHalfExtent(const HUNT::float3& extent) {
			boxHalfExtent = extent;
		}

		HUNT::float3 GetBoxHalfExtent() const {
			return boxHalfExtent;
		}


		HUNT::float3 previousPosition{};
		HUNT::quat previousRotation{};
		HUNT::float3 currentPosition{};
		HUNT::quat currentRotation{};

	private:
		//Jolt ID
		JPH::BodyID bodyID;
		//"Front end" transform, will be manipulated by the physics system 
		HUNTTransformComponent* transform = nullptr;
		bool isInitialised = false;

		JPH::EMotionType motionType = JPH::EMotionType::Static;
		HUNT::float3 boxHalfExtent{ 0.5f, 0.5f, 0.5f };
	};
}