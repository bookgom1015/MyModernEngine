#pragma once

struct ResourcePool {
    bool Initialize(Allocator* allocator, std::uint32_t poolSize, std::uint32_t resourceSize);
    void Shutdown();

    std::uint32_t ObtainResource(); // Returns an index to the resource
    void ReleaseResource(std::uint32_t index);
    void FreeAllResources();

    void* AccessResource(std::uint32_t index);
    const void* AccessResource(std::uint32_t index) const;

    uint8_t*        Memory          = nullptr;
    std::uint32_t*  FreeIndices     = nullptr;
    Allocator*      Alloc           = nullptr;

    std::uint32_t   FreeIndicesHead = 0;
    std::uint32_t   PoolSize        = 16;
    std::uint32_t   ResourceSize    = 4;
    std::uint32_t   UsedIndices     = 0;

}; // struct ResourcePool

template <typename T>
struct ResourcePoolTyped : public ResourcePool {
    bool Initialize(Allocator* allocator, std::uint32_t poolSize) override;
    void Shutdown() override;

    T* Obtain();
    void Release(T* resource);

    T* Get(std::uint32_t index);
    const T* Get(std::uint32_t index) const;

}; // struct ResourcePoolTyped

#include "VKStructures.inl"