#ifndef __SWAPCHAIN_INL__
#define __SWAPCHAIN_INL__

const D3D12_VIEWPORT& D3D12SwapChain::GetScreenViewport() const noexcept { return mScreenViewport; }

const D3D12_RECT& D3D12SwapChain::GetScissorRect() const noexcept { return mScissorRect; }

GpuResource* D3D12SwapChain::GetCurrentBackBuffer() const { return mSwapChainBuffers[mCurrBackBuffer].get(); }

D3D12_GPU_DESCRIPTOR_HANDLE D3D12SwapChain::GetCurrentBackBufferSrv() const { 
	return mpDescHeap->GetGpuHandle(mhBackBufferSrvs[mCurrBackBuffer]);
}

D3D12_CPU_DESCRIPTOR_HANDLE D3D12SwapChain::GetCurrentBackBufferRtv() const {
	return mpDescHeap->GetCpuHandle(mhBackBufferRtvs[mCurrBackBuffer]);
}

GpuResource* D3D12SwapChain::GetHdrMap() const { return mHdrMap.get(); }

D3D12_GPU_DESCRIPTOR_HANDLE D3D12SwapChain::GetHdrMapSrv() const { return mpDescHeap->GetGpuHandle(mhHdrMapSrv); }

D3D12_CPU_DESCRIPTOR_HANDLE D3D12SwapChain::GetHdrMapRtv() const { return mpDescHeap->GetCpuHandle(mhHdrMapRtv); }

GpuResource* D3D12SwapChain::GetHdrMapCopy() const { return mHdrMapCopy.get(); }

D3D12_GPU_DESCRIPTOR_HANDLE D3D12SwapChain::GetHdrMapCopySrv() const { return mpDescHeap->GetGpuHandle(mhHdrMapCopySrv); }

GpuResource* D3D12SwapChain::GetSceneMap() const {	return mSceneMap.get(); }

D3D12_GPU_DESCRIPTOR_HANDLE D3D12SwapChain::GetSceneMapSrv() const { return mpDescHeap->GetGpuHandle(mhSceneMapSrv); }

D3D12_CPU_DESCRIPTOR_HANDLE D3D12SwapChain::GetSceneMapRtv() const { return mpDescHeap->GetCpuHandle(mhSceneMapRtv); }

GpuResource* D3D12SwapChain::GetSceneMapCopy() const { return mSceneMapCopy.get(); }

D3D12_GPU_DESCRIPTOR_HANDLE D3D12SwapChain::GetSceneMapCopySrv() const { return mpDescHeap->GetGpuHandle(mhSceneMapCopySrv); }

bool D3D12SwapChain::IsDlssEnabled() const { return mbDlssEnabled; }

bool D3D12SwapChain::HasStreamlineSwapChain() const { return mInitData.Streamline != nullptr; }

const D3D12_VIEWPORT& D3D12SwapChain::GetOutputViewport() const { return mOutputViewport; }

const D3D12_RECT& D3D12SwapChain::GetOutputScissorRect() const { return mOutputScissor; }

GpuResource* D3D12SwapChain::GetDlssOutput() const { return mDlssOutput.get(); }

GpuResource* D3D12SwapChain::GetDlssDepth() const { return mDlssDepth.get(); }

D3D12_CPU_DESCRIPTOR_HANDLE D3D12SwapChain::GetDlssDepthRtv() const { return mpDescHeap->GetCpuHandle(mhDlssDepthRtv); }

D3D12_GPU_DESCRIPTOR_HANDLE D3D12SwapChain::GetDlssOutputSrv() const { return mpDescHeap->GetGpuHandle(mhDlssOutputSrv); }

#endif // __SWAPCHAIN_INL__