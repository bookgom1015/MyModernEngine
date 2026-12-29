#pragma once

#include "D3D12RenderPassManager.hpp"

class D3D12DepthStencilBuffer : public D3D12RenderPass {
public:
	struct InitData {
		D3D12Device* Device;
		unsigned Width;
		unsigned Height;
	};

public:
	D3D12DepthStencilBuffer();
	virtual ~D3D12DepthStencilBuffer();

public:
	virtual bool Initialize(
		D3D12DescriptorHeap* const pDescHeap,
		void* const pData) override;

	virtual bool AllocateDescriptors() override;
	virtual bool OnResize(unsigned width, unsigned height) override;

public:
	__forceinline GpuResource* GetDepthStencilBuffer() const noexcept;
	D3D12_CPU_DESCRIPTOR_HANDLE GetDepthStencilBufferDsv() const;
	D3D12_GPU_DESCRIPTOR_HANDLE GetDepthStencilBufferSrv() const;

private:
	bool BuildResources();
	bool BuildDescriptors();

private:
	InitData mInitData;

	std::unique_ptr<GpuResource> mDepthStencilBuffer;
	D3D12DescriptorHeap::DescriptorAllocation mhDepthStencilBufferSrv;
	D3D12DescriptorHeap::DescriptorAllocation mhDepthStencilBufferDsv;
};

class D3D12RenderDepth final : public D3D12DepthStencilBuffer {};
class D3D12OutputDepth final : public D3D12DepthStencilBuffer {};

REGISTER_MANUAL_RENDER_PASS(D3D12RenderDepth);
REGISTER_MANUAL_RENDER_PASS(D3D12OutputDepth);

#include "D3D12DepthStencilBuffer.inl"