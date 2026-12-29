#include "Renderer/D3D12/pch.h"
#include "Renderer/D3D12/D3D12FrameBufferUpdater.hpp"

#include "Core/FrameTimings.hpp"

#include "Renderer/Interface/ShaderArgumentManager.hpp"

#include "Renderer/D3D12/D3D12Device.hpp"
#include "Renderer/D3D12/D3D12Util.hpp"
#include "Renderer/D3D12/D3D12ShaderManager.hpp"
#include "Renderer/D3D12/D3D12FrameResource.hpp"
#include "Renderer/D3D12/D3D12CommandObject.hpp"
#include "Renderer/D3D12/D3D12RenderItem.hpp"
#include "Renderer/D3D12/D3D12MeshData.hpp"
#include "Renderer/D3D12/D3D12MaterialData.h"
#include "Renderer/D3D12/D3D12GpuResource.hpp"
#include "Renderer/D3D12/D3D12RenderPassManager.hpp"
#include "Renderer/D3D12/D3D12SwapChain.hpp"
#include "Renderer/D3D12/D3D12Taa.hpp"

using namespace DirectX;

namespace {
	auto& PassConstantsTiming = FrameTimings::Get().Register("Renderer", { 1, "Render items and buffer updates" },
		"Pass constants", "Included in Update renderer buffers.");
	auto& LightConstantsTiming = FrameTimings::Get().Register("Renderer", { 1, "Render items and buffer updates" },
		"Light constants", "Included in Update renderer buffers.");
	auto& ObjectConstantsTiming = FrameTimings::Get().Register("Renderer", { 1, "Render items and buffer updates" },
		"Object constants", "Included in Update renderer buffers.");
	auto& MaterialConstantsTiming = FrameTimings::Get().Register("Renderer", { 1, "Render items and buffer updates" },
		"Material constants", "Included in Update renderer buffers.");
	auto& BoneBufferTiming = FrameTimings::Get().Register("Renderer", { 1, "Render items and buffer updates" },
		"Bone buffer", "Included in Update renderer buffers.");
}

bool D3D12FrameBufferUpdater::Initialize() {
	mPassCB = std::make_unique<PassCB>();
	mPassCB->ViewProj = Identity4x4;

	mLightCB = std::make_unique<LightCB>();

	return true;
}

bool D3D12FrameBufferUpdater::Update(const UpdateContext& context) {
	CheckReturn(PassConstantsTiming.Measure([this, &context] {
		return UpdatePassCB(context);
	}));
	CheckReturn(LightConstantsTiming.Measure([this, &context] {
		return UpdateLightCB(context);
	}));
	CheckReturn(ObjectConstantsTiming.Measure([this, &context] {
		return UpdateObjectCB(context);
	}));
	CheckReturn(MaterialConstantsTiming.Measure([this, &context] {
		return UpdateMaterialCB(context);
	}));
	CheckReturn(BoneBufferTiming.Measure([this, &context] {
		return UpdateBoneSB(context);
	}));

	return true;
}

bool D3D12FrameBufferUpdater::UpdatePassCB(const UpdateContext& context) {
	// NDC의 [-1, +1]² 범위를 텍스처 좌표의 [0, 1]² 범위로 변환합니다.
	const XMMATRIX T(
		0.5f, 0.f, 0.f, 0.f,
		0.f, -0.5f, 0.f, 0.f,
		0.f, 0.f, 1.f, 0.f,
		0.5f, 0.5f, 0.f, 1.f
	);

	const auto View = context.Camera.ViewMatrix;
	const auto Proj = context.Camera.ProjMatrix;
	const auto ViewProj = XMMatrixMultiply(View, Proj);

	const auto ViewDet = XMMatrixDeterminant(View);
	const auto InvView = XMMatrixInverse(const_cast<XMVECTOR*>(&ViewDet), View);

	const auto ProjDet = XMMatrixDeterminant(Proj);
	const auto InvProj = XMMatrixInverse(const_cast<XMVECTOR*>(&ProjDet), Proj);

	const auto ViewProjDet = XMMatrixDeterminant(ViewProj);
	const auto InvViewProj = XMMatrixInverse(const_cast<XMVECTOR*>(&ViewProjDet), ViewProj);

	const auto ViewProjTex = XMMatrixMultiply(ViewProj, T);

	mPassCB->PrevViewProj = mPassCB->ViewProj;
	mPassCB->View = XMMatrixTranspose(View);
	mPassCB->InvView = XMMatrixTranspose(InvView);
	mPassCB->Proj = XMMatrixTranspose(Proj);
	mPassCB->InvProj = XMMatrixTranspose(InvProj);
	mPassCB->ViewProj = XMMatrixTranspose(ViewProj);
	mPassCB->InvViewProj = XMMatrixTranspose(InvViewProj);
	mPassCB->ViewProjTex = XMMatrixTranspose(ViewProjTex);
	mPassCB->EyePosW = context.Camera.Position;
	mPassCB->JitteredOffset = context.JitteredOffset;
	mPassCB->DlssEnabled = context.DlssEnabled;
	
	context.FrameResourcePtr->PassCB.CopyCB(*mPassCB);

	return true;
}

bool D3D12FrameBufferUpdater::UpdateLightCB(const UpdateContext& context) {
	if (context.Lights.size() > MAX_LIGHT_COUNT)
		ReturnFalse("Light buffer overflow: {} > {}", context.Lights.size(), MAX_LIGHT_COUNT);

	const auto LightCount = static_cast<UINT>(context.Lights.size());

	mLightCB->LightCount = LightCount;

	const XMMATRIX T(
		0.5f, 0.f, 0.f, 0.f,
		0.f, -0.5f, 0.f, 0.f,
		0.f, 0.f, 1.f, 0.f,
		0.5f, 0.5f, 0.f, 1.f
	);

	for (UINT i = 0, idx = 0; i < LightCount; ++i) {
		auto light = &context.Lights[i];

		if (light->Type == ELight::E_Directional) {
			const XMVECTOR lightDir = light->Direction;
			const XMVECTOR lightPos = -2.f * context.SceneBounds.Radius * lightDir;
			const XMVECTOR targetPos = XMLoadFloat3(&context.SceneBounds.Center);
			const XMVECTOR lightUp = std::abs(light->Direction.y) > 0.9999f
				? UnitVector::ForwardVector : UnitVector::UpVector;
			const XMMATRIX lightView = XMMatrixLookAtLH(lightPos, targetPos, lightUp);

			// 경계 구를 광원 공간으로 변환합니다.
			Vec3 sphereCenterLS = XMVector3TransformCoord(targetPos, lightView);

			// 광원 공간의 직교 절두체가 장면을 감쌉니다.
			const FLOAT l = sphereCenterLS.x - context.SceneBounds.Radius;
			const FLOAT b = sphereCenterLS.y - context.SceneBounds.Radius;
			const FLOAT n = sphereCenterLS.z - context.SceneBounds.Radius;
			const FLOAT r = sphereCenterLS.x + context.SceneBounds.Radius;
			const FLOAT t = sphereCenterLS.y + context.SceneBounds.Radius;
			const FLOAT f = sphereCenterLS.z + context.SceneBounds.Radius;

			const XMMATRIX lightProj = XMMatrixOrthographicOffCenterLH(l, r, b, t, n, f);

			const XMMATRIX viewProj = XMMatrixMultiply(lightView, lightProj);
			light->Matrix0 = XMMatrixTranspose(viewProj);

			const XMMATRIX S = lightView * lightProj * T;
			light->Matrix1 = XMMatrixTranspose(S);

			light->Position = lightPos;

			light->BaseIndex = idx;
			light->IndexStride = 1;
			idx += 1;
		}
		else if (light->Type == ELight::E_Point || light->Type == ELight::E_Tube) {
			// 점광원은 PCF 탭과 선형 비교 필터가 면 경계를 넘지 않도록 각 가장자리에 여유를 둡니다.
			constexpr float PointShadowBorderTexels = 2.f;
			const float PointShadowProjectionScale = 1.f - 2.f * PointShadowBorderTexels / context.ShadowMapSize;

			const float Fov = light->Type == ELight::E_Point ? 2.f * std::atan(1.f / PointShadowProjectionScale) : XM_PIDIV2;
			const auto Proj = XMMatrixPerspectiveFovLH(Fov, 1.f, 0.1f, 50.f);

			XMVECTOR pos;
			if (light->Type == ELight::E_Tube) {
				const auto Pos0 = light->Position;
				const auto Pos1 = light->Position1;

				pos = (Pos0 + Pos1) * 0.5f;
			}
			else {
				pos = light->Position;
			}

			// +X 방향
			{
				const auto Target = pos + XMVectorSet(1.f, 0.f, 0.f, 0.f);
				const auto View_px = XMMatrixLookAtLH(pos, Target, XMVectorSet(0.f, 1.f, 0.f, 0.f));
				const auto Vp_px = View_px * Proj;
				light->Matrix0 = XMMatrixTranspose(Vp_px);
			}
			// -X 방향
			{
				const auto Target = pos + XMVectorSet(-1.f, 0.f, 0.f, 0.f);
				const auto View_nx = XMMatrixLookAtLH(pos, Target, XMVectorSet(0.f, 1.f, 0.f, 0.f));
				const auto Vp_nx = View_nx * Proj;
				light->Matrix1 = XMMatrixTranspose(Vp_nx);
			}
			// +Y 방향
			{
				const auto Target = pos + XMVectorSet(0.f, 1.f, 0.f, 0.f);
				const auto View_py = XMMatrixLookAtLH(pos, Target, XMVectorSet(0.f, 0.f, -1.f, 0.f));
				const auto Vp_py = View_py * Proj;
				light->Matrix2 = XMMatrixTranspose(Vp_py);
			}
			// -Y 방향
			{
				const auto Target = pos + XMVectorSet(0.f, -1.f, 0.f, 0.f);
				const auto View_ny = XMMatrixLookAtLH(pos, Target, XMVectorSet(0.f, 0.f, 1.f, 0.f));
				const auto Vp_ny = View_ny * Proj;
				light->Matrix3 = XMMatrixTranspose(Vp_ny);
			}
			// +Z 방향
			{
				const auto Target = pos + XMVectorSet(0.f, 0.f, 1.f, 0.f);
				const auto View_pz = XMMatrixLookAtLH(pos, Target, XMVectorSet(0.f, 1.f, 0.f, 0.f));
				const auto Vp_pz = View_pz * Proj;
				light->Matrix4 = XMMatrixTranspose(Vp_pz);
			}
			// -Z 방향
			{
				const auto Target = pos + XMVectorSet(0.f, 0.f, -1.f, 0.f);
				const auto View_nz = XMMatrixLookAtLH(pos, Target, XMVectorSet(0.f, 1.f, 0.f, 0.f));
				const auto Vp_nz = View_nz * Proj;
				light->Matrix5 = XMMatrixTranspose(Vp_nz);
			}

			light->BaseIndex = idx;
			light->IndexStride = 6;
			idx += 6;
		}
		else if (light->Type == ELight::E_Spot) {
			const auto Proj = XMMatrixPerspectiveFovLH(light->OuterConeAngle * 2.f * DegToRad, 1.f, 0.1f, light->AttenuationRadius);
			const auto Pos = light->Position;
			const auto Direction = light->Direction;

			const auto UpVector = D3D12Util::CalcUpVector(Direction);
			
			const auto Target = Pos + Direction;
			const auto View = XMMatrixLookAtLH(Pos, Target, UpVector);
			const auto ViewProj = View * Proj;
			light->Matrix0 = XMMatrixTranspose(ViewProj);

			const auto S = View * Proj * T;
			light->Matrix1 = XMMatrixTranspose(S);

			light->BaseIndex = idx;
			light->IndexStride = 1;
			idx += 1;
		}
		else if (light->Type == ELight::E_Rectangle) {
			const Vec3 lightDir = light->Direction;
			const Vec3 lightUp = D3D12Util::CalcUpVector(lightDir);
			const Vec3 lightRight = XMVector3Cross(lightUp, lightDir);
			light->Up = lightUp;
			light->Right = lightRight;

			const FLOAT HalfSizeX = light->RectSize.x * 0.5f;
			const FLOAT HalfSizeY = light->RectSize.y * 0.5f;

			const Vec3 LightCenter = XMLoadFloat3(&light->Center);
			const Vec3 LightPos0 = LightCenter + lightUp * HalfSizeY + lightRight * HalfSizeX;
			const Vec3 LightPos1 = LightCenter + lightUp * HalfSizeY - lightRight * HalfSizeX;
			const Vec3 LightPos2 = LightCenter - lightUp * HalfSizeY - lightRight * HalfSizeX;
			const Vec3 LightPos3 = LightCenter - lightUp * HalfSizeY + lightRight * HalfSizeX;
			light->Position = LightPos0;
			light->Position1 = LightPos1;
			light->Position2 = LightPos2;
			light->Position3 = LightPos3;

			light->BaseIndex = idx;
			light->IndexStride = 1;
			idx += 1;
		}

		mLightCB->Lights[i] = *light;
	}

	context.FrameResourcePtr->LightCB.CopyCB(*mLightCB);

	return true;
}

bool D3D12FrameBufferUpdater::UpdateObjectCB(const UpdateContext& context) {
	for (auto& layer : context.RenderItems) {
		for (auto& ritem : layer) {
			ObjectCB objCB{};

			objCB.PrevWorld = XMMatrixTranspose(ritem->PrevWorld);
			objCB.World = XMMatrixTranspose(ritem->World);
			objCB.TexTransform = XMMatrixTranspose(ritem->TexTransform);

			objCB.BonePaletteOffset = ritem->BonePaletteOffset;

			context.FrameResourcePtr->ObjectCB.CopyCB(objCB, ritem->ObjectCBIndex);
		}
	}

	return true;
}

bool D3D12FrameBufferUpdater::UpdateMaterialCB(const UpdateContext& context) {
	for (auto& matData : context.Materials) {
		MaterialCB matCB{};

		matCB.Albedo = matData.Albedo;
		matCB.Roughness = matData.Roughness;
		matCB.Metalness = matData.Metalness;
		matCB.Specular = matData.Specular;
		matCB.MatTransform = matData.MatTransform;

		context.FrameResourcePtr->MaterialCB.CopyCB(matCB, matData.MaterialCBIndex);
	}

	return true;
}

bool D3D12FrameBufferUpdater::UpdateBoneSB(const UpdateContext& context) {
	constexpr UINT Capacity = 1024; // 방금 생성한 리소스와 크기가 같습니다.
	const UINT Count = static_cast<UINT>(context.CurrentBonePalette.size());

	if (Count > Capacity)
		ReturnFalse("Bone palette overflow: {} > {}", Count, Capacity);

	for (UINT i = 0; i < Count; ++i) {
		context.FrameResourcePtr->BoneSB[D3D12FrameResource::CurrentBonePaletteIndex].CopyData(
			i, XMMatrixTranspose(context.CurrentBonePalette[i]));

		context.FrameResourcePtr->BoneSB[D3D12FrameResource::PreviousBonePaletteIndex].CopyData(
			i, XMMatrixTranspose(context.PreviousBonePalette[i]));
	}

	return true;
}