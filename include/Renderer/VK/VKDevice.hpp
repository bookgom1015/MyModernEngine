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

public:
	bool Initialize(VKContext* const pContext);
	void CleanUp();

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
};

#include "VKDevice.inl"