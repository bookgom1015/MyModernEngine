#ifndef __D3D12SHADOW_INL__
#define __D3D12SHADOW_INL__

GpuResource* D3D12Shadow::GetDepthMap() const { return mDepthArrayMap.get(); }

D3D12_GPU_DESCRIPTOR_HANDLE D3D12Shadow::GetDepthMapSrv() const {
	return mpDescHeap->GetGpuHandle(mhSrv);
}

D3D12_GPU_DESCRIPTOR_HANDLE D3D12Shadow::GetDepthMapSrv(UINT index) const {
	return mpDescHeap->GetGpuHandle(mhSrvs[index]);
}

#endif // __D3D12SHADOW_INL__