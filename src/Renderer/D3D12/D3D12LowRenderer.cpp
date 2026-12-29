#include "Renderer/D3D12/pch.h"
#include "Renderer/D3D12/D3D12LowRenderer.hpp"

#include "Renderer/D3D12/D3D12Device.hpp"
#include "Renderer/D3D12/D3D12CommandObject.hpp"
#include "Renderer/D3D12/D3D12DescriptorHeap.hpp"
#include "Renderer/D3D12/D3D12SwapChain.hpp"
#include "Renderer/D3D12/D3D12DepthStencilBuffer.hpp"

D3D12LowRenderer::D3D12LowRenderer()
	: mhMainWnd{}
	, mbDlssAvailable{}
	, mDevice{}
	, mCommandObject{}
	, mDescriptorHeap{} {}

D3D12LowRenderer::~D3D12LowRenderer() {}

bool D3D12LowRenderer::Initialize(
	HWND hMainWnd
	, unsigned width
	, unsigned height) {
	mhMainWnd = hMainWnd;

	const bool streamlineInitialized = mStreamline.Initialize();

	CheckReturn(CreateDevice());
	if (streamlineInitialized) {
		const auto luid = mDevice->GetAdapterLuid();
		mbDlssAvailable = luid 
			&& mStreamline.CheckFeatureSupport(*luid) 
			&& mStreamline.RegisterDevice(mDevice->GetD3DDevice());
	}
	CheckReturn(CreateCommandObject());
	CheckReturn(CreateDescriptorHeap());
	CheckReturn(CreateSwapChain(width, height));
	CheckReturn(CreateDepthStencilBuffer());

	CheckReturn(AllocateDescriptors());
	if (mbDlssAvailable) {
		const auto OutputDepth = RENDER_PASS_MANAGER->Get<D3D12OutputDepth>();
		D3D12DepthStencilBuffer::InitData outputDepthData{
			.Device = mDevice.get(), .Width = width, .Height = height
		};

		CheckReturn(OutputDepth->Initialize(mDescriptorHeap.get(), &outputDepthData));
		CheckReturn(OutputDepth->AllocateDescriptors());
	}

	CheckReturn(mCommandObject->FlushDirectCommand());

	return true;
}

void D3D12LowRenderer::CleanUp() {
	const auto SwapChain = RENDER_PASS_MANAGER->Get<D3D12SwapChain>();

	if (SwapChain) {
		// 렌더러가 큐를 비운 뒤, Streamline이 로드된 상태에서 DLSS와 Present 프록시를 해제합니다.
		if (SwapChain->IsDlssEnabled()) mStreamline.ReleaseDlssResources();
		SwapChain->ReleaseSwapChain();
	}
	mStreamline.Shutdown();
}

bool D3D12LowRenderer::OnResize(unsigned width, unsigned height) {
	if (!width || !height) return true;
	mbNeedToResize = true;
	mWidth = width;
	mHeight = height;

	return true;
}

bool D3D12LowRenderer::Resize(unsigned width, unsigned height) {
	const auto SwapChain = RENDER_PASS_MANAGER->Get<D3D12SwapChain>();

	if (SwapChain->IsDlssEnabled())
		mStreamline.ReleaseDlssResources();

	auto renderWidth = width;
	auto renderHeight = height;
	const bool dlssEnabled = mbDlssAvailable && mStreamline.ConfigureDlss(width, height, renderWidth, renderHeight);
	CheckReturn(SwapChain->ResizeOutput(width, height, renderWidth, renderHeight, dlssEnabled));

	const auto RenderDepth = RENDER_PASS_MANAGER->Get<D3D12RenderDepth>();
	CheckReturn(RenderDepth->OnResize(renderWidth, renderHeight));
	if (dlssEnabled) {
		const auto OutputDepth = RENDER_PASS_MANAGER->Get<D3D12OutputDepth>();
		CheckReturn(OutputDepth->OnResize(width, height));
	}

#ifdef _DEBUG
	ConsoleLog("DxRenderer resized (Width: {}, Height: {})", width, height);
#endif

	return true;
}

bool D3D12LowRenderer::CreateDevice() {
	mDevice = std::make_unique<D3D12Device>();

	CheckReturn(mDevice->Initialize());

	return true;
}

bool D3D12LowRenderer::CreateCommandObject() {
	mCommandObject = std::make_unique<D3D12CommandObject>();

	CheckReturn(mCommandObject->Initialize(mDevice.get()));

	return true;
}

bool D3D12LowRenderer::CreateDescriptorHeap() {
	mDescriptorHeap = std::make_unique<D3D12DescriptorHeap>();

	CheckReturn(mDescriptorHeap->Initialize(mDevice.get()));

	return true;
}

bool D3D12LowRenderer::CreateSwapChain(unsigned width, unsigned height) {
	const auto SwapChain = RENDER_PASS_MANAGER->Get<D3D12SwapChain>();

	auto renderWidth = width;
	auto renderHeight = height;
	const bool dlssEnabled = mbDlssAvailable && mStreamline.ConfigureDlss(width, height, renderWidth, renderHeight);
	D3D12SwapChain::InitData data{
		.MainWndHandle = mhMainWnd,
		.Device = mDevice.get(),
		.CmdObject = mCommandObject.get(),
		.Width = width,
		.Height = height,
		.RenderWidth = renderWidth,
		.RenderHeight = renderHeight,
		.Streamline = mbDlssAvailable ? &mStreamline : nullptr,
		.DlssEnabled = dlssEnabled
	};

	CheckReturn(SwapChain->Initialize(mDescriptorHeap.get(), &data));
	mbDlssAvailable = SwapChain->HasStreamlineSwapChain();

	return true;
}

bool D3D12LowRenderer::CreateDepthStencilBuffer() {
	const auto RenderDepth = RENDER_PASS_MANAGER->Get<D3D12RenderDepth>();
	const auto SwapChain = RENDER_PASS_MANAGER->Get<D3D12SwapChain>();

	D3D12DepthStencilBuffer::InitData data{
		.Device = mDevice.get(),
		.Width = static_cast<UINT>(SwapChain->GetScreenViewport().Width),
		.Height = static_cast<UINT>(SwapChain->GetScreenViewport().Height)
	};
	CheckReturn(RenderDepth->Initialize(mDescriptorHeap.get(), &data));

	return true;
}

bool D3D12LowRenderer::AllocateDescriptors() {
	const auto SwapChain = RENDER_PASS_MANAGER->Get<D3D12SwapChain>();
	const auto RenderDepth = RENDER_PASS_MANAGER->Get<D3D12RenderDepth>();

	CheckReturn(SwapChain->AllocateDescriptors());
	CheckReturn(RenderDepth->AllocateDescriptors());

	return true;
}
