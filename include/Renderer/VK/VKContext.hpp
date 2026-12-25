#pragma once

class VKContext {
public:
	VKContext();
	virtual ~VKContext();

	DISALLOW_COPY_AND_MOVE(VKContext)

public:
	__forceinline VkInstance GetInstance() const;
	__forceinline VkSurfaceKHR GetSurface() const;
	__forceinline bool IsDebugUtilsExtensionPresent() const;

public:
	bool Initialize(HWND hWnd);
	void CleanUp();

private:
	bool CreateInstance();
	bool CreateSurface(HWND hWnd);

private:
	bool bIsCleanedUp;
	bool mDebugUtilsExtensionPresent = false;

	VkInstance mInstance;
	VkDebugUtilsMessengerEXT mDebugMessenger = VK_NULL_HANDLE;

	VkSurfaceKHR mSurface;
};

VkInstance VKContext::GetInstance() const { return mInstance; }

VkSurfaceKHR VKContext::GetSurface() const { return mSurface; }

bool VKContext::IsDebugUtilsExtensionPresent() const { return mDebugUtilsExtensionPresent; }