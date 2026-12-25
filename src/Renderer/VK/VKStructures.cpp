#include "Renderer/VK/pch.h"
#include "Renderer/VK/VKStructures.hpp"

bool ResourcePool::Initialize(Allocator* allocator, std::uint32_t poolSize, std::uint32_t resourceSize) {
    Alloc = allocator;
    PoolSize = poolSize;
    ResourceSize = resourceSize;

    // Group allocate ( resource size + u32 )
    size_t allocationSize = PoolSize * (ResourceSize + sizeof(std::uint32_t));
    Memory = reinterpret_cast<std::uint8_t*>(Alloc->Allocate(allocationSize, 1));
    memset(Memory, 0, allocationSize);

    // Allocate and add free indices
    FreeIndices = (std::uint32_t*)(Memory + PoolSize * ResourceSize);
    FreeIndicesHead = 0;

    for (std::uint32_t i = 0; i < PoolSize; ++i) {
        FreeIndices[i] = i;
    }

    UsedIndices = 0;

    return true;
}

void ResourcePool::Shutdown() {
    // Implementation for Shutdown
}

std::uint32_t ResourcePool::ObtainResource() {
    return 0;
}

void ResourcePool::ReleaseResource(std::uint32_t index) {
    // Implementation for ReleaseResource
}

void ResourcePool::FreeAllResources() {
    // Implementation for FreeAllResources
}

void* ResourcePool::AccessResource(std::uint32_t index) {
    return nullptr;
}

const void* ResourcePool::AccessResource(std::uint32_t index) const {
    return nullptr;
}