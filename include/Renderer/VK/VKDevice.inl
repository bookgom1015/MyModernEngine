#ifndef __VK_DEVICE_INL__
#define __VK_DEVICE_INL__

VkPhysicalDevice VKDevice::GetPhysicalDevice() const { return mPhysicalDevice; }

VkDevice VKDevice::GetDevice() const { return mDevice; }

bool VKDevice::IsRaytracingSupported() const { return mbRaytracingSupported; }

bool VKDevice::IsBindlessSupported() const { return mbBindlessSupported; }

VmaAllocator& VKDevice::GetVmaAllocator() { return mVmaAllocator; }

const VmaAllocator& VKDevice::GetVmaAllocator() const { return mVmaAllocator; }

std::uint32_t VKDevice::GetCurrentFrame() const { return mCurrentFrame; }

std::uint32_t VKDevice::GetPreviousFrame() const { return mPreviousFrame; }

#endif // __VK_DEVICE_INL__