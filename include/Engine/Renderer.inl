#ifndef __RENDERER_INL__
#define __RENDERER_INL__

void Renderer::SetShaderDirectory(const std::wstring& directory) noexcept { mShaderDirectory = directory; }

void Renderer::UpdateLights(const std::vector<LightData>& lights) noexcept { mLights = lights; }

void Renderer::UpdateCamera(const RenderCameraDesc& desc) noexcept { mCamera = desc; }

void Renderer::SetEditorCallbacks(std::function<void(const std::string&, std::uint64_t)> displayTexture, std::function<bool()> draw) noexcept {
	mDisplayTexture = std::move(displayTexture);
	mDrawEditor = std::move(draw);
}

#endif // __RENDERER_INL__