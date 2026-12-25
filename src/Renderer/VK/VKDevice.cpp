#include "Renderer/VK/pch.h"
#include "Renderer/VK/VKDevice.hpp"
#include "Renderer/VK/VKContext.hpp"
#include "Renderer/VK/VKUtil.hpp"

namespace {
	static const std::uint32_t MaxNumPoolElements = 128;

	VkDescriptorPoolSize PoolSizes[] = {
		{ VK_DESCRIPTOR_TYPE_SAMPLER, MaxNumPoolElements },
		{ VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, MaxNumPoolElements },
		{ VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, MaxNumPoolElements },
		{ VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, MaxNumPoolElements },
		{ VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER, MaxNumPoolElements },
		{ VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER, MaxNumPoolElements },
		{ VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, MaxNumPoolElements },
		{ VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, MaxNumPoolElements },
		{ VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, MaxNumPoolElements },
		{ VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC, MaxNumPoolElements },
		{ VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT, MaxNumPoolElements }
	};

	static const std::uint32_t BindlessTextureBinding = 10;
	static const std::uint32_t MaxNumBindlessResources = 1024;

	static size_t UboAlignment = 256;
	static size_t SsboAlignemnt = 256;
}

VKDevice::VKDevice() 
	: bIsCleanedUp(false)
	, mPhysicalDevice(VK_NULL_HANDLE)
	, mDevice(VK_NULL_HANDLE)
	, mDescriptorPool(VK_NULL_HANDLE)
	, mBindlessDescriptorPool(VK_NULL_HANDLE)
	, mBindlessDescriptorSetLayout(VK_NULL_HANDLE)
	, mBindlessDescriptorSet(VK_NULL_HANDLE)
	, mVmaAllocator(VK_NULL_HANDLE)
	, mbBindlessSupported(false)
	, mbRaytracingSupported(false)
	, mDebugUtilsExtensionPresent(false)
	, mSetDebugUtilsObjectName(nullptr)
	, mCmdBeginDebugUtilsLabel(nullptr)
	, mCmdEndDebugUtilsLabel(nullptr)
	, mPresentMode(PresentMode::VSync)
	, mCurrentFrame(0)
	, mPreviousFrame(0) {}

VKDevice::~VKDevice() {
	if (!bIsCleanedUp)
		CleanUp();
}

bool VKDevice::Initialize(VKContext* const pContext) {
	mDebugUtilsExtensionPresent = pContext->IsDebugUtilsExtensionPresent();

	CheckReturn(SelectPhysicalDevices(pContext));
	CheckReturn(CreateLogicalDevice(pContext));

#ifdef _DEBUG
	if (mDebugUtilsExtensionPresent) {
		mSetDebugUtilsObjectName = reinterpret_cast<PFN_vkSetDebugUtilsObjectNameEXT>(
			vkGetDeviceProcAddr(mDevice, "vkSetDebugUtilsObjectNameEXT"));
		mCmdBeginDebugUtilsLabel = reinterpret_cast<PFN_vkCmdBeginDebugUtilsLabelEXT>(
			vkGetDeviceProcAddr(mDevice, "vkCmdBeginDebugUtilsLabelEXT"));
		mCmdEndDebugUtilsLabel = reinterpret_cast<PFN_vkCmdEndDebugUtilsLabelEXT>(
			vkGetDeviceProcAddr(mDevice, "vkCmdEndDebugUtilsLabelEXT"));
	}
#endif

	CheckReturn(InitializeVulkanMemoryAllocator(pContext));

	CheckReturn(CreateDescriptorPool());

	return true;
}

void VKDevice::CleanUp() {
	mSetDebugUtilsObjectName = nullptr;
	mCmdBeginDebugUtilsLabel = nullptr;
	mCmdEndDebugUtilsLabel = nullptr;

	{
		
		if (VKIsValid(mBindlessDescriptorPool)) {
			vkDestroyDescriptorPool(mDevice, mBindlessDescriptorPool, nullptr);
			mBindlessDescriptorPool = VK_NULL_HANDLE;
		}
		if (VKIsValid(mDescriptorPool)) {
			vkDestroyDescriptorPool(mDevice, mDescriptorPool, nullptr);
			mDescriptorPool = VK_NULL_HANDLE;
		}
		if (VKIsValid(mBindlessDescriptorSetLayout)) {
			vkDestroyDescriptorSetLayout(mDevice, mBindlessDescriptorSetLayout, nullptr);
			mBindlessDescriptorSetLayout = VK_NULL_HANDLE;
		}
		if (VKIsValid(mVmaAllocator)) {
			vmaDestroyAllocator(mVmaAllocator);
			mVmaAllocator = VK_NULL_HANDLE;
		}
	}

	if (VKIsValid(mDevice)) {
		vkDestroyDevice(mDevice, nullptr);
		mDevice = VK_NULL_HANDLE;
	}

	mCandidates.clear();

	mPhysicalDevice = VK_NULL_HANDLE;

	bIsCleanedUp = true;
}

bool VKDevice::Present() {
	if (mTextureToUpdateBindless.size()) {
		// Handle deferred writes to bindless textures.
		VkWriteDescriptorSet bindless_descriptor_writes[MaxNumBindlessResources];
		VkDescriptorImageInfo bindless_image_info[MaxNumBindlessResources];

		Texture* vk_dummy_texture = AccessTexture(mDummyTexture);

		std::uint32_t currentWriteIndex = 0;
		for (int iter = static_cast<int>(mTextureToUpdateBindless.size()) - 1; iter >= 0; iter--) {
			ResourceUpdate& textureToUpdate = mTextureToUpdateBindless[iter];

			//if ( texture_to_update.current_frame == current_frame )
			{
				Texture* texture = AccessTexture({ textureToUpdate.Handle });
				VkWriteDescriptorSet& descriptor_write = bindless_descriptor_writes[currentWriteIndex];
				descriptor_write = { VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET };
				descriptor_write.descriptorCount = 1;
				descriptor_write.dstArrayElement = textureToUpdate.Handle;
				descriptor_write.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
				descriptor_write.dstSet = mBindlessDescriptorSet;
				descriptor_write.dstBinding = BindlessTextureBinding;

				// Handles should be the same.
				if (!(texture->Handle.Index == textureToUpdate.Handle))
					ReturnFalse("Texture handle mismatch");

				Sampler* vk_default_sampler = AccessSampler(mDefaultSampler);
				VkDescriptorImageInfo& descriptor_image_info = bindless_image_info[currentWriteIndex];

				if (texture->Sampler != nullptr) {
					descriptor_image_info.sampler = texture->Sampler->VkSampler;
				}
				else {
					descriptor_image_info.sampler = vk_default_sampler->VkSampler;
				}

				descriptor_image_info.imageView = texture->VkFormat != VK_FORMAT_UNDEFINED 
					? texture->VkImageView : vk_dummy_texture->VkImageView;
				descriptor_image_info.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
				descriptor_write.pImageInfo = &descriptor_image_info;

				textureToUpdate.CurrentFrame = std::numeric_limits<std::uint32_t>::max();

				mTextureToUpdateBindless.erase(mTextureToUpdateBindless.begin() + iter);

				++currentWriteIndex;
			}
		}

		if (currentWriteIndex) 
			vkUpdateDescriptorSets(mDevice, currentWriteIndex, bindless_descriptor_writes, 0, nullptr);
	}

	return true;
}

bool VKDevice::SetResourceName(VkObjectType objectType, std::uint64_t objectHandle, const char* const pName) {
	if (!mSetDebugUtilsObjectName || !objectHandle) return false;

	VkDebugUtilsObjectNameInfoEXT info{};
	info.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT;
	info.objectType = objectType;
	info.objectHandle = objectHandle;
	info.pObjectName = pName;

	if (VKFailed(mSetDebugUtilsObjectName(mDevice, &info)))
		ReturnFalse("Failed to set Vulkan resource name");

	return true;
}

void VKDevice::AddTextureToUpdateBindless(const ResourceUpdate& update) {
	mTextureToUpdateBindless.push_back(update);
}

Texture* VKDevice::AccessTexture(const TextureHandle& handle) {
	return reinterpret_cast<Texture*>(mTextures.AccessResource(handle.Index));
}

const Texture* VKDevice::AccessTexture(const TextureHandle& handle) const {
	return reinterpret_cast<const Texture*>(mTextures.AccessResource(handle.Index));
}

Sampler* VKDevice::AccessSampler(const SamplerHandle& handle) {
	return reinterpret_cast<Sampler*>(mSamplers.AccessResource(handle.Index));
}

const Sampler* VKDevice::AccessSampler(const SamplerHandle& handle) const {
	return reinterpret_cast<const Sampler*>(mSamplers.AccessResource(handle.Index));
}

bool VKDevice::InitializeVulkanMemoryAllocator(VKContext* const pContext) {
	VmaAllocatorCreateInfo allocatorInfo = {};
	allocatorInfo.physicalDevice = mPhysicalDevice;
	allocatorInfo.device = mDevice;
	allocatorInfo.instance = pContext->GetInstance();

	if (VKFailed(vmaCreateAllocator(&allocatorInfo, &mVmaAllocator)))
		ReturnFalse("Failed to create Vulkan Memory Allocator");

	return true;
}

bool VKDevice::SelectPhysicalDevices(VKContext* const pContext) {
	mCandidates.clear();

	std::uint32_t deviceCount = 0;
	if (vkEnumeratePhysicalDevices(pContext->GetInstance(), &deviceCount, nullptr) != VK_SUCCESS)
		ReturnFalse("Failed to count Vulkan physical devices");
	if (deviceCount == 0) 
		ReturnFalse("Failed to find GPU(s) with Vulkan support");

	std::vector<VkPhysicalDevice> devices(deviceCount);
	if (vkEnumeratePhysicalDevices(pContext->GetInstance(), &deviceCount, devices.data()) != VK_SUCCESS)
		ReturnFalse("Failed to enumerate Vulkan physical devices");
	devices.resize(deviceCount);

	for (const auto& Device : devices) {
		const auto Score = VKUtil::RateDeviceSuitability(Device, pContext->GetSurface());
		mCandidates.emplace_back(Score, Device);
	}

	std::sort(mCandidates.begin(), mCandidates.end(), [](const auto& a, const auto& b) {
		return a.first > b.first;
	});

	for (const auto& Pair : mCandidates) {
		const auto Device = Pair.second;
		CheckReturn(VKUtil::ShowDeviceInfo(Device));
	}

	if (mCandidates.empty() || mCandidates.front().first <= 0)
		ReturnFalse("No suitable Vulkan physical device found");

	mPhysicalDevice = mCandidates.front().second;

	VkPhysicalDeviceProperties deviceProperties{};
	vkGetPhysicalDeviceProperties(mPhysicalDevice, &deviceProperties);
	Logln("Selected physical device: {}", deviceProperties.deviceName);

	if (VKUtil::IsDescriptorIndexingSupported(mPhysicalDevice)) {
		mbBindlessSupported = true;
		Logln("{} supports descriptor indexing", deviceProperties.deviceName);
	}
	else {
		mbBindlessSupported = false;
		Logln("{} does not support descriptor indexing", deviceProperties.deviceName);
	}

	if (VKUtil::IsRaytracingSupported(mPhysicalDevice)) {
		mbRaytracingSupported = true;
		Logln("{} supports ray-tracing", deviceProperties.deviceName);
	}
	else {
		mbRaytracingSupported = false;
		Logln("{} does not support ray-tracing", deviceProperties.deviceName);
	}

	return true;
}

bool VKDevice::CreateLogicalDevice(VKContext* const pContext) {
	float queuePriority = 1.f;

	VKUtil::QueueFamilyIndices indices = VKUtil::QueueFamilyIndices::FindQueueFamilies(mPhysicalDevice, pContext->GetSurface());

	const auto QueueCreateInfos = VKUtil::QueueFamilyIndices::BuildQueueCreateInfos(indices, &queuePriority);

	VkPhysicalDeviceFeatures deviceFeatures{};
	deviceFeatures.samplerAnisotropy = VK_TRUE;
	deviceFeatures.sampleRateShading = VK_TRUE;

	VkPhysicalDeviceDescriptorIndexingFeatures indexingFeatures{ VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES };
	indexingFeatures.descriptorBindingPartiallyBound = VK_TRUE;
	indexingFeatures.runtimeDescriptorArray = VK_TRUE;
	indexingFeatures.descriptorBindingSampledImageUpdateAfterBind = VK_TRUE;
	indexingFeatures.descriptorBindingStorageImageUpdateAfterBind = VK_TRUE;

	VkPhysicalDeviceFeatures2 enabledFeatures{ VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2 };
	enabledFeatures.features = deviceFeatures;
	if (mbBindlessSupported)
		enabledFeatures.pNext = &indexingFeatures;

	VkDeviceCreateInfo deviceCreateInfo{};
	deviceCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
	deviceCreateInfo.pNext = &enabledFeatures;
	deviceCreateInfo.pQueueCreateInfos = QueueCreateInfos.data();
	deviceCreateInfo.queueCreateInfoCount = static_cast<UINT>(QueueCreateInfos.size());
	deviceCreateInfo.enabledExtensionCount = static_cast<UINT>(VKUtil::DeviceExtensions.size());
	deviceCreateInfo.ppEnabledExtensionNames = VKUtil::DeviceExtensions.data();
#ifdef _DEBUG
	deviceCreateInfo.enabledLayerCount = static_cast<UINT>(VKUtil::ValidationLayers.size());
	deviceCreateInfo.ppEnabledLayerNames = VKUtil::ValidationLayers.data();
#else
	deviceCreateInfo.enabledLayerCount = 0;
#endif

	if (VKFailed(vkCreateDevice(mPhysicalDevice, &deviceCreateInfo, nullptr, &mDevice)))
		ReturnFalse("Failed to create logical device");

	return true;
}

bool VKDevice::CreateDescriptorPool() {	
	VkDescriptorPoolCreateInfo poolCreateInfo = {};
	poolCreateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
	poolCreateInfo.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
	poolCreateInfo.maxSets = MaxNumPoolElements * _countof(PoolSizes);
	poolCreateInfo.poolSizeCount = _countof(PoolSizes);
	poolCreateInfo.pPoolSizes = PoolSizes;
	
	if (VKFailed(vkCreateDescriptorPool(mDevice, &poolCreateInfo, nullptr, &mDescriptorPool)))
		ReturnFalse("Failed to create descriptor pool");

	// Bindless가 지원되는 경우, bindless에 사용되는 Descriptor Pool을 생성합니다. 이때, bind flag 이후에 업데이트가 필요합니다.
	if (mbBindlessSupported) {
		VkDescriptorPoolSize poolSizezBindless[] = {
			{ VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, MaxNumBindlessResources },
			{ VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, MaxNumBindlessResources },
		};

		// 바인드 후 업데이트가 필요하므로, 각 바인딩 및 디스크립터 세트 레이아웃 생성 시 업데이트가 필요합니다.
		poolCreateInfo.flags = VK_DESCRIPTOR_POOL_CREATE_UPDATE_AFTER_BIND_BIT_EXT;
		poolCreateInfo.maxSets = MaxNumPoolElements * _countof(poolSizezBindless);
		poolCreateInfo.poolSizeCount = _countof(poolSizezBindless);
		poolCreateInfo.pPoolSizes = poolSizezBindless;
		if (VKFailed(vkCreateDescriptorPool(mDevice, &poolCreateInfo, nullptr, &mBindlessDescriptorPool)))
			ReturnFalse("Failed to create bindless descriptor pool");

		const std::uint32_t PoolCount = _countof(poolSizezBindless);
		VkDescriptorSetLayoutBinding layoutBinding[4]{};

		// 실제 사용되는 descriptor set layout binding은 2개입니다. (COMBINED_IMAGE_SAMPLER, STORAGE_IMAGE)
		auto& imageSamplerBinding = layoutBinding[0];
		imageSamplerBinding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
		imageSamplerBinding.descriptorCount = MaxNumBindlessResources;
		imageSamplerBinding.binding = BindlessTextureBinding;
		imageSamplerBinding.stageFlags = VK_SHADER_STAGE_ALL;
		imageSamplerBinding.pImmutableSamplers = nullptr;

		auto& storageImageBinding = layoutBinding[1];
		storageImageBinding.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
		storageImageBinding.descriptorCount = MaxNumBindlessResources;
		storageImageBinding.binding = BindlessTextureBinding + 1;
		storageImageBinding.stageFlags = VK_SHADER_STAGE_ALL;
		storageImageBinding.pImmutableSamplers = nullptr;

		VkDescriptorSetLayoutCreateInfo layoutCreateInfo = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO };
		layoutCreateInfo.bindingCount = PoolCount;
		layoutCreateInfo.pBindings = layoutBinding;
		layoutCreateInfo.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_UPDATE_AFTER_BIND_POOL_BIT_EXT;

		// 바인딩 플래그를 설정하여, 바인딩 후 업데이트가 가능하도록 합니다. 또한, 바인딩 수를 제한하지 않도록 설정합니다.
		VkDescriptorBindingFlags bindlessFlags = 
			VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT_EXT 
			// | VK_DESCRIPTOR_BINDING_VARIABLE_DESCRIPTOR_COUNT_BIT_EXT
			| VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT_EXT;
		VkDescriptorBindingFlags bindingFlags[4];

		bindingFlags[0] = bindlessFlags;
		bindingFlags[1] = bindlessFlags;

		VkDescriptorSetLayoutBindingFlagsCreateInfoEXT extendedCreateInfo{ 
			VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_BINDING_FLAGS_CREATE_INFO_EXT, nullptr 
		};
		extendedCreateInfo.bindingCount = PoolCount;
		extendedCreateInfo.pBindingFlags = bindingFlags;

		layoutCreateInfo.pNext = &extendedCreateInfo;

		if (VKFailed(vkCreateDescriptorSetLayout(mDevice, &layoutCreateInfo, nullptr, &mBindlessDescriptorSetLayout)))
			ReturnFalse("Failed to create bindless descriptor set layout");

		VkDescriptorSetAllocateInfo allocInfo{ VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO };
		allocInfo.descriptorPool = mBindlessDescriptorPool;
		allocInfo.descriptorSetCount = 1;
		allocInfo.pSetLayouts = &mBindlessDescriptorSetLayout;

		VkDescriptorSetVariableDescriptorCountAllocateInfoEXT countInfo{ 
			VK_STRUCTURE_TYPE_DESCRIPTOR_SET_VARIABLE_DESCRIPTOR_COUNT_ALLOCATE_INFO_EXT 
		};
		std::uint32_t maxBinding = MaxNumBindlessResources - 1;
		countInfo.descriptorSetCount = 1;
		// This number is the max allocatable count
		countInfo.pDescriptorCounts = &maxBinding;
		// allocInfo.pNext = &count_info;

		if (VKFailed(vkAllocateDescriptorSets(mDevice, &allocInfo, &mBindlessDescriptorSet)))
			ReturnFalse("Failed to allocate bindless descriptor set");
	}

	return true;
}
