#include "Renderer/VK/pch.h"
#include "Renderer/VK/VKUtil.hpp"

#include "Renderer/VK/VKDevice.hpp"

const std::vector<const CHAR*> VKUtil::ValidationLayers = { "VK_LAYER_KHRONOS_validation" };

const std::vector<const CHAR*> VKUtil::DeviceExtensions = {
	VK_KHR_SWAPCHAIN_EXTENSION_NAME,
	VK_EXT_DESCRIPTOR_INDEXING_EXTENSION_NAME
};

const std::vector<const CHAR*> VKUtil::RequiredExtensions = {
	VK_KHR_SURFACE_EXTENSION_NAME
	, VK_KHR_WIN32_SURFACE_EXTENSION_NAME
};

std::vector<std::uint32_t> VKUtil::QueueFamilyIndices::GetSwapChainQueueFamilyIndices() const {
	if (GraphicsFamily == PresentFamily)
		return { *GraphicsFamily };

	return {
		*GraphicsFamily ,
		*PresentFamily
	};
}

std::vector<VkQueueFamilyProperties> VKUtil::QueueFamilyIndices::GetQueueFamilyProperties(const VkPhysicalDevice& physicalDevice) {
	std::uint32_t familyCount = 0;
	vkGetPhysicalDeviceQueueFamilyProperties(
		physicalDevice,
		&familyCount,
		nullptr);

	if (familyCount == 0)
		throw std::runtime_error("No Vulkan queue families found");

	std::vector<VkQueueFamilyProperties> properties(familyCount);
	vkGetPhysicalDeviceQueueFamilyProperties(
		physicalDevice,
		&familyCount,
		properties.data());

	return properties;
}

VKUtil::QueueFamilyIndices VKUtil::QueueFamilyIndices::FindQueueFamilies(const VkPhysicalDevice& physicalDevice, const VkSurfaceKHR& surface) {
	const auto properties = GetQueueFamilyProperties(physicalDevice);
	const auto familyCount = static_cast<std::uint32_t>(properties.size());

	std::vector<VkBool32> presentSupport(familyCount, VK_FALSE);

	for (std::uint32_t i = 0; i < familyCount; ++i) {
		const auto result = vkGetPhysicalDeviceSurfaceSupportKHR(
			physicalDevice,
			i,
			surface,
			&presentSupport[i]);

		if (VKFailed(result))
			throw std::runtime_error("Failed to query queue family present support");
	}

	QueueFamilyIndices indices{};
	// 1. 하나의 큐 패밀리가 모든 역할을 담당할 수 있는지 먼저 검사합니다.
	for (std::uint32_t i = 0; i < familyCount; ++i) {
		const auto& family = properties[i];

		if (SupportsGraphics(family) && SupportsCompute(family) && SupportsTransfer(family) && presentSupport[i] == VK_TRUE) {
			indices.GraphicsFamily = i;
			indices.ComputeFamily = i;
			indices.TransferFamily = i;
			indices.PresentFamily = i;

			return indices;
		}
	}
	// 2. 그래픽스 큐 패밀리를 먼저 선택합니다.
	for (std::uint32_t i = 0; i < familyCount; ++i) {
		if (SupportsGraphics(properties[i])) {
			indices.GraphicsFamily = i;
			break;
		}
	}

	if (!indices.GraphicsFamily)
		throw std::runtime_error("No graphics-capable queue family found");

	const auto graphicsFamily = *indices.GraphicsFamily;
	const auto& graphicsProperties = properties[graphicsFamily];

	// 3. 그래픽스 큐 패밀리가 컴퓨트 작업을 지원하면 같은 큐를 사용합니다.
	if (SupportsCompute(graphicsProperties))
		indices.ComputeFamily = graphicsFamily;

	// 4. 그래픽스 큐 패밀리가 전송 명령을 지원하면 같은 큐를 사용합니다.
	if (SupportsTransfer(graphicsProperties))
		indices.TransferFamily = graphicsFamily;

	// 5. 그래픽스 큐 패밀리가 프레젠트를 지원하면 같은 큐를 사용합니다.
	if (presentSupport[graphicsFamily] == VK_TRUE)
		indices.PresentFamily = graphicsFamily;

	// 6. 컴퓨트 작업을 처리할 큐 패밀리가 없으면 별도로 찾습니다.
	if (!indices.ComputeFamily) {
		// 가능하면 그래픽스를 지원하지 않는 컴퓨트 큐 패밀리를 우선 선택합니다.
		for (std::uint32_t i = 0; i < familyCount; ++i) {
			if (IsDedicatedCompute(properties[i])) {
				indices.ComputeFamily = i;
				break;
			}
		}

		// 전용 큐 패밀리가 없으면 컴퓨트를 지원하는 큐 패밀리를 선택합니다.
		if (!indices.ComputeFamily) {
			for (std::uint32_t i = 0; i < familyCount; ++i) {
				if (SupportsCompute(properties[i])) {
					indices.ComputeFamily = i;
					break;
				}
			}
		}
	}

	// 7. 전송 작업을 처리할 큐 패밀리가 없으면 별도로 찾습니다.
	if (!indices.TransferFamily) {
		// 가능하면 전송 전용 큐 패밀리를 우선 선택합니다.
		for (std::uint32_t i = 0; i < familyCount; ++i) {
			if (IsDedicatedTransfer(properties[i])) {
				indices.TransferFamily = i;
				break;
			}
		}

		// 전용 큐 패밀리가 없으면 전송을 지원하는 큐 패밀리를 선택합니다.
		if (!indices.TransferFamily) {
			for (std::uint32_t i = 0; i < familyCount; ++i) {
				if (SupportsTransfer(properties[i])) {
					indices.TransferFamily = i;
					break;
				}
			}
		}
	}

	// 8. 프레젠트 큐 패밀리가 없으면 별도로 찾습니다.
	if (!indices.PresentFamily) {
		for (std::uint32_t i = 0; i < familyCount; ++i) {
			if (properties[i].queueCount > 0 && presentSupport[i] == VK_TRUE) {
				indices.PresentFamily = i;
				break;
			}
		}
	}

	if (!indices.IsComplete())
		throw std::runtime_error("Required Vulkan queue families are not available");

	return indices;
}

std::vector<VkDeviceQueueCreateInfo> VKUtil::QueueFamilyIndices::BuildQueueCreateInfos(
	const QueueFamilyIndices& indices
	, const float* const queuePriority) {
	if (!indices.IsComplete())
		throw std::runtime_error("Queue family indices are incomplete");

	const std::set<std::uint32_t> uniqueFamilyIndices = {
		*indices.GraphicsFamily,
		*indices.ComputeFamily,
		*indices.TransferFamily,
		*indices.PresentFamily 
	};
	
	std::vector<VkDeviceQueueCreateInfo> createInfos{};
	createInfos.reserve(uniqueFamilyIndices.size());

	for (const std::uint32_t familyIndex : uniqueFamilyIndices) {
		VkDeviceQueueCreateInfo createInfo{};
		createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
		createInfo.queueFamilyIndex = familyIndex;
		createInfo.queueCount = 1;
		createInfo.pQueuePriorities = queuePriority;

		createInfos.push_back(createInfo);
	}

	return createInfos;
}

bool VKUtil::QueueFamilyIndices::SupportsGraphics(const VkQueueFamilyProperties& props) {
	return props.queueCount > 0 && (props.queueFlags & VK_QUEUE_GRAPHICS_BIT);
}

bool VKUtil::QueueFamilyIndices::SupportsCompute(const VkQueueFamilyProperties& props) {
	return props.queueCount > 0 && (props.queueFlags & VK_QUEUE_COMPUTE_BIT);
}

bool VKUtil::QueueFamilyIndices::SupportsTransfer(const VkQueueFamilyProperties& props) {
	if (props.queueCount == 0)
		return false;

	constexpr VkQueueFlags flags = VK_QUEUE_TRANSFER_BIT 
		| VK_QUEUE_GRAPHICS_BIT 
		| VK_QUEUE_COMPUTE_BIT;

	return (props.queueFlags & flags) != 0;
}

bool VKUtil::QueueFamilyIndices::IsDedicatedCompute(const VkQueueFamilyProperties& props) {
	return SupportsCompute(props) && !SupportsGraphics(props);
}

bool VKUtil::QueueFamilyIndices::IsDedicatedTransfer(const VkQueueFamilyProperties& props) {
	return (props.queueFlags & VK_QUEUE_TRANSFER_BIT) != 0 
		&& (props.queueFlags & VK_QUEUE_GRAPHICS_BIT) == 0 
		&& (props.queueFlags & VK_QUEUE_COMPUTE_BIT) == 0;
}

bool VKUtil::QueueKey::operator==(const QueueKey& other) const {
	return FamilyIndex == other.FamilyIndex && QueueIndex == other.QueueIndex;
}

bool VKUtil::CheckValidationLayersSupport() {
	UINT layerCount = 0;
	if (VKFailed(vkEnumerateInstanceLayerProperties(&layerCount, nullptr)))
		ReturnFalse("Failed to get numbuer of instance layer properties");

	std::vector<VkLayerProperties> availableLayers(layerCount);
	if (VKFailed(vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data())))
		ReturnFalse("Failed to get instance layer properties");

#ifdef _DEBUG
	Logln("Available Layers:");
	for (const auto& layer : availableLayers)
		Logln("    {}", layer.layerName);
#endif

	std::vector<const char*> unsupportedLayers;
	bool status = true;

	for (const auto layerName : ValidationLayers) {
		bool layerFound = false;

		for (const auto& layer : availableLayers) {
			if (std::strcmp(layerName, layer.layerName) == 0) {
				layerFound = true;
				break;
			}
		}

		if (!layerFound) {
			unsupportedLayers.push_back(layerName);
			status = false;
		}
	}

	if (!status) {
		std::stringstream sstream{};

		for (const auto& layerName : unsupportedLayers)
			sstream << layerName << ' ';
		sstream << "is/are not supported";

		ReturnFalse("{}", sstream.str());
	}

	return true;
}

VkResult VKUtil::CreateDebugUtilsMessengerEXT(
	const VkInstance& instance
	, VkDebugUtilsMessengerCreateInfoEXT* const pCreateInfo
	, VkAllocationCallbacks* const pAllocator
	, VkDebugUtilsMessengerEXT* const pDebugMessenger) {
	const auto func = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(
		instance, 
		"vkCreateDebugUtilsMessengerEXT");

	if (func != nullptr) 
		return func(instance, pCreateInfo, pAllocator, pDebugMessenger);
	else 
		return VK_ERROR_EXTENSION_NOT_PRESENT;
}

void VKUtil::DestroyDebugUtilsMessengerEXT(
	const VkInstance& instance
	, VkDebugUtilsMessengerEXT debugMessenger
	, VkAllocationCallbacks* const pAllocator) {
	const auto func = (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(
		instance, 
		"vkDestroyDebugUtilsMessengerEXT");

	if (func != nullptr) 
		func(instance, debugMessenger, pAllocator);
}

namespace {
	VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(
		VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity
		, VkDebugUtilsMessageTypeFlagsEXT messageType
		, const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData
		, void* pUserData) {
		Logln("{}", pCallbackData->pMessage);

		return VK_FALSE;
	}
}

void VKUtil::PopulateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo, void* const pUserData) {
	createInfo = {};
	createInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
	createInfo.messageSeverity =
		VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
		VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
	createInfo.messageType =
		VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
		VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
		VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
	createInfo.pfnUserCallback = DebugCallback;
	createInfo.pUserData = pUserData;
}

bool VKUtil::SetUpDebugMessenger(
	const VkInstance& instance
	, VkDebugUtilsMessengerEXT& debugMessenger
	, void* pUserData) {
	VkDebugUtilsMessengerCreateInfoEXT createInfo{};
	PopulateDebugMessengerCreateInfo(createInfo, pUserData);

	if (VKFailed(CreateDebugUtilsMessengerEXT(instance, &createInfo, nullptr, &debugMessenger)))
		ReturnFalse("Failed to create debug messenger");

	return true;
}

bool VKUtil::CheckDeviceExtensionsSupport(const VkPhysicalDevice& physicalDevice) {
	UINT extensionCount = 0;
	if (VKFailed(vkEnumerateDeviceExtensionProperties(physicalDevice, nullptr, &extensionCount, nullptr)))
		return FALSE;

	std::vector<VkExtensionProperties> availableExtensions(extensionCount);
	if (VKFailed(vkEnumerateDeviceExtensionProperties(physicalDevice, nullptr, &extensionCount, availableExtensions.data())))
		return FALSE;

	std::set<std::string> requiredExtensions(DeviceExtensions.begin(), DeviceExtensions.end());
	for (const auto& extension : availableExtensions)
		requiredExtensions.erase(extension.extensionName);

	return requiredExtensions.empty();
}

VKUtil::SwapChainSupportDetails VKUtil::QuerySwapChainSupport(const VkPhysicalDevice& physicalDevice, const VkSurfaceKHR& surface) {
	SwapChainSupportDetails details{};

	vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physicalDevice, surface, &details.Capabilities);

	UINT formatCount = 0;
	vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, surface, &formatCount, nullptr);
	if (formatCount != 0) {
		details.Formats.resize(formatCount);
		vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, surface, &formatCount, details.Formats.data());
	}

	UINT presentModeCount = 0;
	vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, surface, &presentModeCount, nullptr);
	if (presentModeCount != 0) {
		details.PresentModes.resize(presentModeCount);
		vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, surface, &presentModeCount, details.PresentModes.data());
	}

	return details;
}

bool VKUtil::IsDeviceSuitable(const VkPhysicalDevice& physicalDevice, const VkSurfaceKHR& surface) {
	QueueFamilyIndices indices = QueueFamilyIndices::FindQueueFamilies(physicalDevice, surface);

	bool extensionSupported = CheckDeviceExtensionsSupport(physicalDevice);
	bool swapChainAdequate = false;
	if (extensionSupported) {
		SwapChainSupportDetails swapChainSupport = QuerySwapChainSupport(physicalDevice, surface);
		swapChainAdequate = !swapChainSupport.Formats.empty() && !swapChainSupport.PresentModes.empty();
	}

	VkPhysicalDeviceFeatures supportedFeatures{};
	vkGetPhysicalDeviceFeatures(physicalDevice, &supportedFeatures);

	return indices.IsComplete() && extensionSupported && swapChainAdequate
		&& supportedFeatures.samplerAnisotropy && supportedFeatures.sampleRateShading;
}

int VKUtil::RateDeviceSuitability(const VkPhysicalDevice& physicalDevice, const VkSurfaceKHR& surface) {
	int score = 0;

	VkPhysicalDeviceProperties deviceProperties{};
	vkGetPhysicalDeviceProperties(physicalDevice, &deviceProperties);

	switch (deviceProperties.deviceType) {
	case VK_PHYSICAL_DEVICE_TYPE_OTHER:
		score += 100;
		break;
	case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
		score += 300;
		break;
	case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
		score += 1000;
		break;
	case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
		score += 150;
		break;
	case VK_PHYSICAL_DEVICE_TYPE_CPU:
		score += 10;
		break;
	}
	score += deviceProperties.limits.maxImageDimension2D;

	VkPhysicalDeviceFeatures deviceFeatures{};
	vkGetPhysicalDeviceFeatures(physicalDevice, &deviceFeatures);

	if (deviceProperties.apiVersion < VK_API_VERSION_1_1
		|| !deviceFeatures.geometryShader || !IsDeviceSuitable(physicalDevice, surface)) {
		Logln("    This device is not suitable");
		return 0;
	}

	return score;
}

bool VKUtil::ShowDeviceInfo(const VkPhysicalDevice& physicalDevice) {
	VkPhysicalDeviceProperties deviceProperties{};
	vkGetPhysicalDeviceProperties(physicalDevice, &deviceProperties);

	Logln("Physical device properties:");
	Logln("    Device name: ", deviceProperties.deviceName);

	std::stringstream sstream{};
	sstream << "    Device type: ";
	switch (deviceProperties.deviceType) {
	case VK_PHYSICAL_DEVICE_TYPE_OTHER:
		sstream << "Other type";
		break;
	case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
		sstream << "Integrated GPU";
		break;
	case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
		sstream << "Discrete GPU";
		break;
	case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
		sstream << "Virtual GPU";
		break;
	case VK_PHYSICAL_DEVICE_TYPE_CPU:
		sstream << "CPU type";
		break;
	}
	Logln("{}", sstream.str());

	{
		UINT variant = VK_API_VERSION_VARIANT(deviceProperties.driverVersion);
		UINT major = VK_API_VERSION_MAJOR(deviceProperties.driverVersion);
		UINT minor = VK_API_VERSION_MINOR(deviceProperties.driverVersion);
		UINT patch = VK_API_VERSION_PATCH(deviceProperties.driverVersion);
		Logln("    Device version: {}.{}.{}.{}", variant, major, minor, patch);
	}
	{
		UINT variant = VK_API_VERSION_VARIANT(deviceProperties.apiVersion);
		UINT major = VK_API_VERSION_MAJOR(deviceProperties.apiVersion);
		UINT minor = VK_API_VERSION_MINOR(deviceProperties.apiVersion);
		UINT patch = VK_API_VERSION_PATCH(deviceProperties.apiVersion);
		Logln("    API version: {}.{}.{}.{}", variant, major, minor, patch);
	}

	return true;
}

bool VKUtil::IsRaytracingSupported(VkPhysicalDevice physicalDevice) {
	std::uint32_t extensionCount = 0;
	vkEnumerateDeviceExtensionProperties(physicalDevice, nullptr, &extensionCount, nullptr);

	std::vector<VkExtensionProperties> extensions(extensionCount);
	vkEnumerateDeviceExtensionProperties(physicalDevice, nullptr, &extensionCount, extensions.data());

	for (const auto& ext : extensions) {
		if (strcmp(ext.extensionName, VK_KHR_RAY_TRACING_PIPELINE_EXTENSION_NAME) == 0)
			return true;
	}

	return false;
}

bool VKUtil::IsDescriptorIndexingSupported(VkPhysicalDevice physicalDevice) {
	VkPhysicalDeviceDescriptorIndexingFeatures features{ VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES };

	VkPhysicalDeviceFeatures2 deviceFeatures{ VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2, &features };
	vkGetPhysicalDeviceFeatures2(physicalDevice, &deviceFeatures);

	return features.descriptorBindingPartiallyBound 
		&& features.runtimeDescriptorArray
		&& features.descriptorBindingSampledImageUpdateAfterBind
		&& features.descriptorBindingStorageImageUpdateAfterBind;
}

VkSurfaceFormatKHR VKUtil::ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& inAvailableFormats) {
	for (const auto& availableFormat : inAvailableFormats) {
		if (availableFormat.format == VK_FORMAT_R8G8B8A8_SRGB 
			&& availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) 
			return availableFormat;
	}

	return inAvailableFormats[0];
}

VkPresentModeKHR VKUtil::ChooseSwapPresentMode(const std::vector<VkPresentModeKHR>& inAvailablePresentMods) {
	for (const auto& availablePresentMode : inAvailablePresentMods) {
		if (availablePresentMode == VK_PRESENT_MODE_MAILBOX_KHR) 
			return availablePresentMode;
	}

	return VK_PRESENT_MODE_FIFO_KHR;
}

VkExtent2D VKUtil::ChooseSwapExtent(std::uint32_t width, std::uint32_t height, const VkSurfaceCapabilitiesKHR& inCapabilities) {
	if (inCapabilities.currentExtent.width != UINT32_MAX) 
		return inCapabilities.currentExtent;

	VkExtent2D actualExtent = { static_cast<std::uint32_t>(width), static_cast<std::uint32_t>(height) };

	actualExtent.width = std::max(
		inCapabilities.minImageExtent.width, 
		std::min(inCapabilities.maxImageExtent.width, actualExtent.width));

	actualExtent.height = std::max(
		inCapabilities.minImageExtent.height, 
		std::min(inCapabilities.maxImageExtent.height, actualExtent.height));

	return actualExtent;
}

bool VKUtil::CreateImageView(
	const VkDevice& device
	, const VkImage& image
	, const VkFormat& format
	, std::uint32_t mipLevels
	, const VkImageAspectFlags& aspectFlags
	, VkImageView& imageView) {
	VkImageViewCreateInfo viewInfo{};
	viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
	viewInfo.image = image;
	viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
	viewInfo.format = format;
	viewInfo.subresourceRange.aspectMask = aspectFlags;
	viewInfo.subresourceRange.baseMipLevel = 0;
	viewInfo.subresourceRange.levelCount = mipLevels;
	viewInfo.subresourceRange.baseArrayLayer = 0;
	viewInfo.subresourceRange.layerCount = 1;

	if (VKFailed(vkCreateImageView(device, &viewInfo, nullptr, &imageView)))
		ReturnFalse("Failed to create texture image view");

	return true;
}

bool VKUtil::CreateTexture(VKDevice* const pDevice, const TextureCreation& creation, TextureHandle handle, Texture* const pTexture) {
	pTexture->Width = creation.Width;
	pTexture->Height = creation.Height;
	pTexture->Depth = creation.Depth;
	pTexture->Mipmaps = creation.Mipmaps;
	pTexture->Type = creation.Type;
	pTexture->Name = creation.Name;
	pTexture->VkFormat = creation.Format;
	pTexture->Sampler = nullptr;
	pTexture->Flags = creation.Flags;

	pTexture->Handle = handle;

	//// Create the image
	VkImageCreateInfo imageInfo = { VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO };
	imageInfo.format = pTexture->VkFormat;
	imageInfo.flags = 0;
	imageInfo.imageType = ToVkImageType(creation.Type);
	imageInfo.extent.width = creation.Width;
	imageInfo.extent.height = creation.Height;
	imageInfo.extent.depth = creation.Depth;
	imageInfo.mipLevels = creation.Mipmaps;
	imageInfo.arrayLayers = 1;
	imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
	imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;

	const bool IsRenderTarget = (creation.Flags & TextureFlags::RenderTargetMask) == TextureFlags::RenderTargetMask;
	const bool IsComputeUsed = (creation.Flags & TextureFlags::ComputeMask) == TextureFlags::ComputeMask;

	// Default to always readable from shader.
	imageInfo.usage = VK_IMAGE_USAGE_SAMPLED_BIT;

	imageInfo.usage |= IsComputeUsed ? VK_IMAGE_USAGE_STORAGE_BIT : 0;

	if (TextureFormat::HasDepthOrStencil(creation.Format)) {
		// Depth/Stencil textures are normally textures you render into.
		imageInfo.usage |= VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;

	}
	else {
		imageInfo.usage |= VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT; // TODO
		imageInfo.usage |= IsRenderTarget ? VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT : 0;
	}

	imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
	imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

	VmaAllocationCreateInfo memoryInfo{};
	memoryInfo.usage = VMA_MEMORY_USAGE_GPU_ONLY;

	if (VKFailed(vmaCreateImage(pDevice->GetVmaAllocator(), &imageInfo, &memoryInfo, &pTexture->VkImage, &pTexture->VmaAllocation, nullptr)))
		ReturnFalse("Failed to create texture image");
	
	pDevice->SetResourceName(
		VK_OBJECT_TYPE_IMAGE, static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(pTexture->VkImage)), creation.Name);
	
	//// Create the image view
	VkImageViewCreateInfo info = { VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO };
	info.image = pTexture->VkImage;
	info.viewType = ToVkImageViewType(creation.Type);
	info.format = imageInfo.format;
	
	if (TextureFormat::HasDepthOrStencil(creation.Format)) {
	
		info.subresourceRange.aspectMask = TextureFormat::HasDepth(creation.Format) ? VK_IMAGE_ASPECT_DEPTH_BIT : 0;
		// TODO:gs
		//info.subresourceRange.aspectMask |= TextureFormat::HasStencil( creation.Format ) ? VK_IMAGE_ASPECT_STENCIL_BIT : 0;
	}
	else {
		info.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	}
	
	info.subresourceRange.levelCount = creation.Mipmaps;
	info.subresourceRange.layerCount = 1;
	if (VKFailed(vkCreateImageView(pDevice->GetDevice(), &info, nullptr, &pTexture->VkImageView)))
		ReturnFalse("Failed to create texture image view");
	
	pDevice->SetResourceName(
		VK_OBJECT_TYPE_IMAGE_VIEW, static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(pTexture->VkImageView)), creation.Name);
	
	pTexture->VkImageLayout = VK_IMAGE_LAYOUT_UNDEFINED;
	
	// Add deferred bindless update.
	if (pDevice->IsBindlessSupported()) {
		ResourceUpdate resourceUpdate{ ResourceDeletionType::Texture, pTexture->Handle.Index, pDevice->GetCurrentFrame() };
		pDevice->AddTextureToUpdateBindless(resourceUpdate);
	}

	return true;
}

bool VKUtil::AddImageBarrier(
	VkCommandBuffer commandBuffer
	, VkImage image
	, ResourceState oldState, ResourceState newState
	, std::uint32_t baseMipLevel, std::uint32_t mipCount
	, bool isDepth) {
	VkImageMemoryBarrier barrier{ VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER };
	barrier.image = image;
	barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	barrier.subresourceRange.aspectMask = isDepth ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
	barrier.subresourceRange.baseArrayLayer = 0;
	barrier.subresourceRange.layerCount = 1;
	barrier.subresourceRange.levelCount = mipCount;

	barrier.subresourceRange.baseMipLevel = baseMipLevel;
	barrier.oldLayout = UtilToVkImageLayout(oldState);
	barrier.newLayout = UtilToVkImageLayout(newState);
	barrier.srcAccessMask = UtilToVkAccessFlags(oldState);
	barrier.dstAccessMask = UtilToVkAccessFlags(newState);

	const VkPipelineStageFlags source_stage_mask = UtilDeterminePipelineStageFlags(barrier.srcAccessMask, QueueType::Graphics);
	const VkPipelineStageFlags destination_stage_mask = UtilDeterminePipelineStageFlags(barrier.dstAccessMask, QueueType::Graphics);

	vkCmdPipelineBarrier(commandBuffer, source_stage_mask, destination_stage_mask, 0, 0, nullptr, 0, nullptr, 1, &barrier);

	return true;
}