#pragma once

class VKContext;

class VKDevice {
public:
	VKDevice();
	virtual ~VKDevice();

	DISALLOW_COPY_AND_MOVE(VKDevice)

public:
	__forceinline VkPhysicalDevice GetPhysicalDevice() const;
	__forceinline VkDevice GetDevice() const;

	__forceinline bool IsRaytracingSupported() const;
	__forceinline bool IsBindlessSupported() const;

	__forceinline VmaAllocator& GetVmaAllocator();
	__forceinline const VmaAllocator& GetVmaAllocator() const;

	__forceinline std::uint32_t GetCurrentFrame() const;
	__forceinline std::uint32_t GetPreviousFrame() const;

public:
	bool Initialize(VKContext* const pContext);
	void CleanUp();

public:
	bool Present();

public:
	bool SetResourceName(VkObjectType objectType, std::uint64_t objectHandle, const char* const pName);

	void AddTextureToUpdateBindless(const ResourceUpdate& update);

	Texture* AccessTexture(const TextureHandle& handle);
	const Texture* AccessTexture(const TextureHandle& handle) const;

	Sampler* AccessSampler(const SamplerHandle& handle);
	const Sampler* AccessSampler(const SamplerHandle& handle) const;

private:
	bool InitializeVulkanMemoryAllocator(VKContext* const pContext);

	bool SelectPhysicalDevices(VKContext* const pContext);
	bool CreateLogicalDevice(VKContext* const pContext);
	bool CreateDescriptorPool();

private:
	bool bIsCleanedUp;

	std::vector<std::pair<int, VkPhysicalDevice>> mCandidates;

	VkPhysicalDevice mPhysicalDevice;
	VkDevice mDevice;

	VkDescriptorPool mDescriptorPool;

	VkDescriptorPool mBindlessDescriptorPool;
	VkDescriptorSetLayout mBindlessDescriptorSetLayout;
	VkDescriptorSet mBindlessDescriptorSet;

	VmaAllocator mVmaAllocator;

	bool mbBindlessSupported;
	bool mbRaytracingSupported;

	bool mDebugUtilsExtensionPresent;

	PFN_vkSetDebugUtilsObjectNameEXT mSetDebugUtilsObjectName;
	PFN_vkCmdBeginDebugUtilsLabelEXT mCmdBeginDebugUtilsLabel;
	PFN_vkCmdEndDebugUtilsLabelEXT mCmdEndDebugUtilsLabel;

	std::vector<ResourceUpdate> mTextureToUpdateBindless;

	PresentMode::Enum mPresentMode;
	std::uint32_t mCurrentFrame;
	std::uint32_t mPreviousFrame;

	ResourcePool mBuffers;
	ResourcePool mTextures;
	ResourcePool mPipelines;
	ResourcePool mSamplers;
	ResourcePool mDescriptorSetLayouts;
	ResourcePool mDescriptorSets;
	ResourcePool mRenderPasses;
	ResourcePool mCommandBuffers;
	ResourcePool mShaders;

	SamplerHandle mDefaultSampler;
	TextureHandle mDummyTexture;
};

#include "VKDevice.inl"
