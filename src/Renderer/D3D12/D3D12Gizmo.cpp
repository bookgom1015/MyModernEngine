#include "Renderer\D3D12\pch.h"
#include "Renderer/D3D12/D3D12Gizmo.hpp"

#include "Renderer/D3D12/D3D12Device.hpp"
#include "Renderer/D3D12/D3D12Util.hpp"
#include "Renderer/D3D12/D3D12SwapChain.hpp"
#include "Renderer/D3D12/D3D12ShaderManager.hpp"
#include "Renderer/D3D12/D3D12FrameResource.hpp"
#include "Renderer/D3D12/D3D12CommandObject.hpp"
#include "Renderer/D3D12/D3D12RenderItem.hpp"
#include "Renderer/D3D12/D3D12MeshData.hpp"
#include "Renderer/D3D12/D3D12MaterialData.h"
#include "Renderer/D3D12/D3D12GpuResource.hpp"

using namespace DirectX;

namespace {
	const WCHAR* const HLSL_DrawAxisLine = L"D3D12DrawAxisLine.hlsl";
	const WCHAR* const HLSL_DrawAxisCap = L"D3D12DrawAxisCap.hlsl";
}

D3D12Gizmo::D3D12Gizmo() {}

D3D12Gizmo::~D3D12Gizmo() {}

bool D3D12Gizmo::Initialize(D3D12DescriptorHeap* const pDescHeap, void* const pData) {
	CheckReturn(D3D12RenderPass::Initialize(pDescHeap, pData));

	mInitData = *reinterpret_cast<InitData*>(pData);

	return OnResize(mInitData.Width, mInitData.Height);
}

bool D3D12Gizmo::OnResize(unsigned width, unsigned height) {
	const float quarterWidth = width * 0.25f;
	const float quarterHeight = height * 0.25f;

	mDrawAxisLineViewport = { 
		width - quarterWidth,
		quarterHeight * 0.25f,
		quarterWidth, 
		quarterHeight,
		0.f, 
		1.f };
	mDrawAxisLineScissorRect = { 
		0, 0, static_cast<LONG>(width), static_cast<LONG>(height) };

	return true;
}

bool D3D12Gizmo::Update(const D3D12RenderPassUpdateContext& context) {
	CheckReturn(UpdateGizmoCB(context));

	return true;
}

bool D3D12Gizmo::CompileShaders() {
	// 축을 나타내는 선을 그립니다.
	{
		const auto VS = D3D12ShaderManager::D3D12ShaderInfo(
			HLSL_DrawAxisLine, L"VS", L"vs_6_5");
		const auto PS = D3D12ShaderManager::D3D12ShaderInfo(
			HLSL_DrawAxisLine, L"PS", L"ps_6_5");
		CheckReturn(mInitData.ShaderManager->AddShader(
			VS, mShaderHashes[Gizmo::Shader::VS_DrawAxisLine]));
		CheckReturn(mInitData.ShaderManager->AddShader(
			PS, mShaderHashes[Gizmo::Shader::PS_DrawAxisLine]));
	}
	// 축 끝의 화살촉을 그립니다.
	{
		const auto VS = D3D12ShaderManager::D3D12ShaderInfo(
			HLSL_DrawAxisCap, L"VS", L"vs_6_5");
		const auto PS = D3D12ShaderManager::D3D12ShaderInfo(
			HLSL_DrawAxisCap, L"PS", L"ps_6_5");
		CheckReturn(mInitData.ShaderManager->AddShader(
			VS, mShaderHashes[Gizmo::Shader::VS_DrawAxisCap]));
		CheckReturn(mInitData.ShaderManager->AddShader(
			PS, mShaderHashes[Gizmo::Shader::PS_DrawAxisCap]));
	}

	return true;
}

bool D3D12Gizmo::BuildRootSignatures() {
	decltype(auto) samplers = D3D12Util::GetStaticSamplers();

	CD3DX12_ROOT_PARAMETER slotRootParameter[Gizmo::RootSignature::DrawAxisLine::Count]{};
	slotRootParameter[Gizmo::RootSignature::DrawAxisLine::CB_Gizmo]
		.InitAsConstantBufferView(0);

	CD3DX12_ROOT_SIGNATURE_DESC rootSigDesc(
		_countof(slotRootParameter), slotRootParameter,
		D3D12Util::StaticSamplerCount, samplers,
		D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT);

	CheckReturn(D3D12Util::CreateRootSignature(
		mInitData.Device,
		rootSigDesc,
		IID_PPV_ARGS(&mRootSignatures[Gizmo::RootSignature::GR_DrawAxisLine]),
		L"Gizmo_GR_DrawAxisLine"));

	return true;
}

bool D3D12Gizmo::BuildPipelineStates() {
	// 축을 나타내는 선을 그립니다.
	{
		auto psoDesc = D3D12Util::FitToScreenPsoDesc();
		psoDesc.pRootSignature = mRootSignatures[Gizmo::RootSignature::GR_DrawAxisLine].Get();
		{
			const auto VS = mInitData.ShaderManager->GetShader(
				mShaderHashes[Gizmo::Shader::VS_DrawAxisLine]);
			NullCheck(VS);
			const auto PS = mInitData.ShaderManager->GetShader(
				mShaderHashes[Gizmo::Shader::PS_DrawAxisLine]);
			NullCheck(PS);
			psoDesc.VS = { reinterpret_cast<BYTE*>(VS->GetBufferPointer()), VS->GetBufferSize() };
			psoDesc.PS = { reinterpret_cast<BYTE*>(PS->GetBufferPointer()), PS->GetBufferSize() };
		}
		psoDesc.RTVFormats[0] = HDR_FORMAT;
		psoDesc.DepthStencilState = CD3DX12_DEPTH_STENCIL_DESC(D3D12_DEFAULT);
		psoDesc.DSVFormat = DepthStencilBuffer::DepthStencilBufferFormat;

		CheckReturn(D3D12Util::CreateGraphicsPipelineState(
			mInitData.Device,
			psoDesc,
			IID_PPV_ARGS(&mPipelineStates[Gizmo::PipelineState::GP_DrawAxisLine]),
			L"Gizmo_GP_DrawAxisLine"));
	}
	// 축 끝의 화살촉을 그립니다.
	{
		auto psoDesc = D3D12Util::FitToScreenPsoDesc();
		psoDesc.pRootSignature = mRootSignatures[Gizmo::RootSignature::GR_DrawAxisLine].Get();
		{
			const auto VS = mInitData.ShaderManager->GetShader(
				mShaderHashes[Gizmo::Shader::VS_DrawAxisCap]);
			NullCheck(VS);
			const auto PS = mInitData.ShaderManager->GetShader(
				mShaderHashes[Gizmo::Shader::PS_DrawAxisCap]);
			NullCheck(PS);
			psoDesc.VS = { reinterpret_cast<BYTE*>(VS->GetBufferPointer()), VS->GetBufferSize() };
			psoDesc.PS = { reinterpret_cast<BYTE*>(PS->GetBufferPointer()), PS->GetBufferSize() };
		}
		psoDesc.RTVFormats[0] = HDR_FORMAT;
		psoDesc.DepthStencilState = CD3DX12_DEPTH_STENCIL_DESC(D3D12_DEFAULT);
		psoDesc.DSVFormat = DepthStencilBuffer::DepthStencilBufferFormat;

		CheckReturn(D3D12Util::CreateGraphicsPipelineState(
			mInitData.Device,
			psoDesc,
			IID_PPV_ARGS(&mPipelineStates[Gizmo::PipelineState::GP_DrawAxisCap]),
			L"Gizmo_GP_DrawAxisCap"));
	}

	return true;
}

bool D3D12Gizmo::DrawAxisLine(
	D3D12FrameResource* const pFrameResource
	, GpuResource* const pBackBuffer
	, D3D12_CPU_DESCRIPTOR_HANDLE ro_backBuffer
	, GpuResource* const pDepthBuffer
	,	D3D12_CPU_DESCRIPTOR_HANDLE dio_depthBuffer) {
	CheckReturn(mInitData.CommandObject->ResetDirectCommandList(
		pFrameResource->FrameCommandAllocator(),
		mPipelineStates[Gizmo::PipelineState::GP_DrawAxisLine].Get()));

	const auto CmdList = mInitData.CommandObject->GetDirectCommandList();
	CheckReturn(mpDescHeap->SetDescriptorHeap(CmdList));

	{
		CmdList->SetGraphicsRootSignature(mRootSignatures[Gizmo::RootSignature::GR_DrawAxisLine].Get());

		CmdList->RSSetViewports(1, &mDrawAxisLineViewport);
		CmdList->RSSetScissorRects(1, &mDrawAxisLineScissorRect);

		pBackBuffer->Transite(CmdList, D3D12_RESOURCE_STATE_RENDER_TARGET);
		pDepthBuffer->Transite(CmdList, D3D12_RESOURCE_STATE_DEPTH_WRITE);

		CmdList->OMSetRenderTargets(1, &ro_backBuffer, TRUE, &dio_depthBuffer);

		CmdList->SetGraphicsRootConstantBufferView(
			Gizmo::RootSignature::DrawAxisLine::CB_Gizmo, pFrameResource->GizmoCB.CBAddress());

		CmdList->IASetVertexBuffers(0, 0, nullptr);
		CmdList->IASetIndexBuffer(nullptr);
		CmdList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		CmdList->DrawInstanced(6, 3, 0, 0);
	}

	CheckReturn(mInitData.CommandObject->ExecuteDirectCommandList());

	return true;
}

bool D3D12Gizmo::DrawAxisCap(
	D3D12FrameResource* const pFrameResource
	, GpuResource* const pBackBuffer
	, D3D12_CPU_DESCRIPTOR_HANDLE ro_backBuffer
	, GpuResource* const pDepthBuffer
	, D3D12_CPU_DESCRIPTOR_HANDLE dio_depthBuffer) {
	CheckReturn(mInitData.CommandObject->ResetDirectCommandList(
		pFrameResource->FrameCommandAllocator(),
		mPipelineStates[Gizmo::PipelineState::GP_DrawAxisCap].Get()));

	const auto CmdList = mInitData.CommandObject->GetDirectCommandList();
	CheckReturn(mpDescHeap->SetDescriptorHeap(CmdList));

	{
		CmdList->SetGraphicsRootSignature(mRootSignatures[Gizmo::RootSignature::GR_DrawAxisLine].Get());

		CmdList->RSSetViewports(1, &mDrawAxisLineViewport);
		CmdList->RSSetScissorRects(1, &mDrawAxisLineScissorRect);

		pBackBuffer->Transite(CmdList, D3D12_RESOURCE_STATE_RENDER_TARGET);
		pDepthBuffer->Transite(CmdList, D3D12_RESOURCE_STATE_DEPTH_WRITE);

		CmdList->OMSetRenderTargets(1, &ro_backBuffer, TRUE, &dio_depthBuffer);

		CmdList->SetGraphicsRootConstantBufferView(
			Gizmo::RootSignature::DrawAxisLine::CB_Gizmo, pFrameResource->GizmoCB.CBAddress());

		CmdList->IASetVertexBuffers(0, 0, nullptr);
		CmdList->IASetIndexBuffer(nullptr);
		CmdList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		CmdList->DrawInstanced(6, 4, 0, 0);
	}

	CheckReturn(mInitData.CommandObject->ExecuteDirectCommandList());

	return true;
}

bool D3D12Gizmo::UpdateGizmoCB(const D3D12RenderPassUpdateContext& context) {
	auto view = context.Camera.UnitViewMatrix;

	auto det = XMMatrixDeterminant(view);
	auto invView = XMMatrixInverse(&det, view);

	auto proj = context.Camera.OrthoProjMatrix;
	auto viewProj = XMMatrixMultiply(view, proj);

	const auto SwapChain = RENDER_PASS_MANAGER->Get<D3D12SwapChain>();

	GizmoCB gizmoCB{
		.View = XMMatrixTranspose(view),
		.InvView = XMMatrixTranspose(invView),
		.Proj = XMMatrixTranspose(proj),
		.UnitViewProj = XMMatrixTranspose(viewProj),
		.ViewportSize = Vec2(SwapChain->GetScreenViewport().Width, SwapChain->GetScreenViewport().Height),
		.LineThickness = 48.f
	};

	context.FrameResourcePtr->GizmoCB.CopyCB(gizmoCB);

	return true;
}