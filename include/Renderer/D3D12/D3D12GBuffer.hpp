#pragma once

#include "D3D12RenderPassManager.hpp"

struct D3D12RenderItem;

namespace GBuffer {
	namespace Shader {
		enum Type {
			VS_GBuffer_Static = 0,
			VS_GBuffer_Skinned,
			MS_GBuffer_Static,
			MS_GBuffer_Skinned,
			PS_GBuffer,
			VS_Fullscreen,
			PS_BackgroundVelocity,
			PS_UpscaleDepth,
			PS_CopyDepth,
			Count
		};
	}

	namespace RootSignature {
		namespace Default {
			enum {
				CB_Pass = 0,
				CB_Object,
				CB_Material,
				RC_Consts,
				SB_StaticVertexBuffer,
				SB_SkinnedVertexBuffer,
				SB_IndexBuffer,
				SB_CurrBonePalette,
				SB_PrevBonePalette,
				SI_Textures_AlbedoMap,
				SI_Textures_NormalMap,
				SI_DepthForUpscale,
				Count
			};
		}
	}

	namespace PipelineState {
		enum Type {
			GP_GBuffer_Static = 0,
			GP_GBuffer_Skinned,
			MP_GBuffer_Static,
			MP_GBuffer_Skinned,
			GP_BackgroundVelocity,
			GP_UpscaleDepth,
			GP_CopyDepth,
			Count
		};
	}

	namespace Resource {
		enum Type {
			E_Albedo = 0,
			E_Normal,
			E_NormalDepth,
			E_ReprojNormalDepth,
			E_CachedNormalDepth,
			E_RMS,
			E_Velocity,
			E_Position,
			Count
		};
	}

	namespace Descriptor {
		namespace Srv {
			enum Type {
				E_Albedo = 0,
				E_Normal,
				E_NormalDepth,
				E_ReprojNormalDepth,
				E_CachedNormalDepth,
				E_RMS,
				E_Velocity,
				E_Position,
				Count
			};
		}

		namespace Rtv {
			enum Type {
				E_Albedo = 0,
				E_Normal,
				E_NormalDepth,
				E_ReprojNormalDepth,
				E_RMS,
				E_Velocity,
				E_Position,
				Count
			};
		}
	}
}

class D3D12GBuffer : public D3D12RenderPass {
public:
	struct InitData {
		D3D12Device* Device;
		D3D12CommandObject* CommandObject;
		D3D12ShaderManager* ShaderManager;
		UINT Width;
		UINT Height;
	};

public:
	D3D12GBuffer();
	virtual ~D3D12GBuffer();

public:
	virtual bool Initialize(
		D3D12DescriptorHeap* const pDescHeap,
		void* const pData) override;

	virtual bool CompileShaders() override;
	virtual bool BuildRootSignatures() override;
	virtual bool BuildPipelineStates() override;
	virtual bool AllocateDescriptors() override;

	virtual bool OnResize(unsigned width, unsigned height) override;

public:
	bool DrawGBuffer(
		D3D12FrameResource* const pFrameResource,
		D3D12_VIEWPORT viewport,
		D3D12_RECT scissorRect,
		GpuResource* const backBuffer,
		D3D12_CPU_DESCRIPTOR_HANDLE ro_backBuffer,
		GpuResource* const depthBuffer,
		D3D12_CPU_DESCRIPTOR_HANDLE do_depthBuffer,
		const std::vector<D3D12RenderItem*>& staticRitems,
		const std::vector<D3D12RenderItem*>& skinnedRitems,
		FLOAT ditheringMaxDist, FLOAT ditheringMinDist);

	//-----------------------------------------------------------------------------------------------------------
	// 
	// GBuffer를 그린 뒤, 깊이가 초기값인 배경 픽셀에만 모션 벡터를 기록합니다.
	// 현재 화면 좌표에서 시선 방향을 구하고 이전 프레임에 투영해, 
	// 카메라 회전으로 배경이 화면에서 얼마나 움직였는지 계산합니다.
	// 이미 그려진 물체의 모션 벡터는 보존합니다.
	// 
	// @param frame		: 현재 프레임의 프레임 리소스
	// @param viewport	: 현재 프레임의 뷰포트
	// @param scissor	: 현재 프레임의 스키서
	// @param depth		: 현재 프레임의 깊이·스텐실 버퍼
	// @param depthDsv	: 현재 프레임의 깊이·스텐실 버퍼 DSV 핸들
	// 
	// @return			: 성공 여부
	//
	bool DrawBackgroundVelocity(
		D3D12FrameResource* const frame, 
		const D3D12_VIEWPORT& viewport, const D3D12_RECT& scissor, 
		GpuResource* const depth, D3D12_CPU_DESCRIPTOR_HANDLE depthDsv);
	//-----------------------------------------------------------------------------------------------------------
	/**/
	//-----------------------------------------------------------------------------------------------------------
	// 
	// 기존 깊이·스텐실 버퍼의 깊이 값을 같은 렌더 해상도의 R32_FLOAT 텍스처에 픽셀 단위로 옮깁니다. 
	// 지터 보정이나 선형화 없이 복사한 이 텍스처가 DLSS의 깊이 입력입니다.
	//
	// @param frame		: 현재 프레임의 프레임 리소스
	// @param viewport	: 현재 프레임의 뷰포트
	// @param scissor	: 현재 프레임의 스키서
	// @param source	: 기존 깊이·스텐실 버퍼
	// @param sourceSrv	: 기존 깊이·스텐실 버퍼 SRV 핸들
	// @param target	: 깊이 복사용 R32_FLOAT 텍스처
	// @param targetRtv: 깊이 복사용 R32_FLOAT 텍스처 RTV 핸들
	//
	// @return			: 성공 여부
	//
	bool CopyDepth(
		D3D12FrameResource* const frame, 
		const D3D12_VIEWPORT& viewport, const D3D12_RECT& scissor,
		GpuResource* const source, D3D12_GPU_DESCRIPTOR_HANDLE sourceSrv, 
		GpuResource* const target, D3D12_CPU_DESCRIPTOR_HANDLE targetRtv);
	//-----------------------------------------------------------------------------------------------------------
	/**/
	//-----------------------------------------------------------------------------------------------------------
	//
	// 기존 깊이·스텐실 버퍼를 출력 해상도에서 포인트 샘플링하고, 
	// 샘플 좌표에 현재 프레임의 지터를 반영해 출력용 깊이 버퍼에 씁니다. 
	// 기즈모와 디버그 선을 그릴 때 장면에 가려져야 할 부분을 깊이 테스트로 처리하는 데 사용합니다.
	//
	// @param frame		: 현재 프레임의 프레임 리소스
	// @param viewport	: 현재 프레임의 뷰포트
	// @param scissor	: 현재 프레임의 스키서
	// @param source	: 기존 깊이·스텐실 버퍼
	// @param sourceSrv	: 기존 깊이·스텐실 버퍼 SRV 핸들
	// @param target	: 출력용 깊이 버퍼
	// @param targetDsv	: 출력용 깊이 버퍼 DSV 핸들
	//
	// @return			: 성공 여부
	//
	bool UpscaleDepth(
		D3D12FrameResource* const frame, 
		const D3D12_VIEWPORT& viewport, const D3D12_RECT& scissor,
		GpuResource* const source, D3D12_GPU_DESCRIPTOR_HANDLE sourceSrv,
		GpuResource* const target, D3D12_CPU_DESCRIPTOR_HANDLE targetDsv);
	//-----------------------------------------------------------------------------------------------------------

public:
	__forceinline GpuResource* GetAlbedoMap() const noexcept;
	__forceinline D3D12_GPU_DESCRIPTOR_HANDLE GetAlbedoMapSrv() const noexcept;

	__forceinline GpuResource* GetNormalMap() const noexcept;
	__forceinline D3D12_GPU_DESCRIPTOR_HANDLE GetNormalMapSrv() const noexcept;

	__forceinline GpuResource* GetNormalDepthMap() const noexcept;
	__forceinline D3D12_GPU_DESCRIPTOR_HANDLE GetNormalDepthMapSrv() const noexcept;

	__forceinline GpuResource* GetReprojNormalDepthMap() const noexcept;
	__forceinline D3D12_GPU_DESCRIPTOR_HANDLE GetReprojNormalDepthMapSrv() const noexcept;

	__forceinline GpuResource* GetCachedNormalDepthMap() const noexcept;
	__forceinline D3D12_GPU_DESCRIPTOR_HANDLE GetCachedNormalDepthMapSrv() const noexcept;

	__forceinline GpuResource* GetRMSMap() const noexcept;
	__forceinline D3D12_GPU_DESCRIPTOR_HANDLE GetRMSMapSrv() const noexcept;

	__forceinline GpuResource* GetVelocityMap() const noexcept;
	__forceinline D3D12_GPU_DESCRIPTOR_HANDLE GetVelocityMapSrv() const noexcept;

	__forceinline GpuResource* GetPositionMap() const noexcept;
	__forceinline D3D12_GPU_DESCRIPTOR_HANDLE GetPositionMapSrv() const noexcept;

private:
	bool DrawGBufferForStaticRitems(
		D3D12FrameResource* const pFrameResource,
		D3D12_VIEWPORT viewport,
		D3D12_RECT scissorRect,
		GpuResource* const backBuffer,
		D3D12_CPU_DESCRIPTOR_HANDLE ro_backBuffer,
		GpuResource* const depthBuffer,
		D3D12_CPU_DESCRIPTOR_HANDLE do_depthBuffer,
		const std::vector<D3D12RenderItem*>& ritems,
		FLOAT ditheringMaxDist, FLOAT ditheringMinDist);
	bool DrawGBufferForSkinnedRitems(
		D3D12FrameResource* const pFrameResource,
		D3D12_VIEWPORT viewport,
		D3D12_RECT scissorRect,
		GpuResource* const backBuffer,
		D3D12_CPU_DESCRIPTOR_HANDLE ro_backBuffer,
		GpuResource* const depthBuffer,
		D3D12_CPU_DESCRIPTOR_HANDLE do_depthBuffer,
		const std::vector<D3D12RenderItem*>& ritems,
		FLOAT ditheringMaxDist, FLOAT ditheringMinDist);
	bool DrawRenderItems(
		D3D12FrameResource* const pFrameResource,
		ID3D12GraphicsCommandList6* const pCmdList,
		const std::vector<D3D12RenderItem*>& ritems,
		FLOAT ditheringMaxDist, FLOAT ditheringMinDist,
		bool isSkinned);

	bool CacheNormalDepth(ID3D12GraphicsCommandList6* const pCmdList);

	bool BuildResources();
	bool BuildDescriptors();

private:
	InitData mInitData;

	std::array<Hash, GBuffer::Shader::Count> mShaderHashes;

	Microsoft::WRL::ComPtr<ID3D12RootSignature> mRootSignature;
	std::array<Microsoft::WRL::ComPtr<ID3D12PipelineState>, GBuffer::PipelineState::Count> mPipelineStates;

	std::array<std::unique_ptr<GpuResource>, GBuffer::Resource::Count> mResources;
	std::array<D3D12DescriptorHeap::DescriptorAllocation, GBuffer::Descriptor::Srv::Count> mhSrvs;
	std::array<D3D12DescriptorHeap::DescriptorAllocation, GBuffer::Descriptor::Rtv::Count> mhRtvs;
};

#include "D3D12GBuffer.inl"

REGISTER_RENDER_PASS(D3D12GBuffer);
