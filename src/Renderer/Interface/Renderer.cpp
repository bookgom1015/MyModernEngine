#include "Renderer/Interface/pch.h"
#include "Renderer/Interface/Renderer.hpp"

Renderer::Renderer() 
	: mbCleanedUp{} {}

Renderer::~Renderer() {}

bool Renderer::AddTexture(const std::wstring& filePath, const std::wstring& key) { return true; }

bool Renderer::AddMesh(const std::wstring& key, const RenderMeshDesc& desc) { return true; }

const std::wstring& Renderer::GetGlobalDiffuseIrradianceMapPath() const { throw std::exception{}; }

void Renderer::SetGlobalDiffuseIrradianceMap(const std::wstring& key) {}

const std::wstring& Renderer::GetGlobalSpecularIrradianceMapPath() const { throw std::exception{}; }

void Renderer::SetGlobalSpecularIrradianceMap(const std::wstring& key) {}

bool Renderer::BakeReflectionProbes() { return true; }

ReflectionProbeID Renderer::AddReflectionProbe(const ReflectionProbeDesc& desc) { return ReflectionProbeID{}; }

bool Renderer::HasReflectionProbe(const ReflectionProbeID& id) const { return true; }

void Renderer::UpdateReflectionProbe(ReflectionProbeID id, const ReflectionProbeDesc& desc) {}

void Renderer::RemoveReflectionProbe(const ReflectionProbeID& id) {}

void Renderer::AddDebugColliderShape(const DebugColliderShape& shape) {}

void Renderer::ClearRenderObjects() {
	for (auto& objects : mRenderObjectDescs) 
		objects.clear();
}

void Renderer::UpdateRenderObjects(ERenderObjectDomain::Type domain, const std::vector<RenderObjectDesc>& objects) {
	assert(domain >= 0 && domain < ERenderObjectDomain::Count);

	mRenderObjectDescs[domain] = objects;
}

void Renderer::AddDisplayTexture(const std::string& name, std::uint64_t id) {
	if (mDisplayTexture) 
		mDisplayTexture(name, id);
}