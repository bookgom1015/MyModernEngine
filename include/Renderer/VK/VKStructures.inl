#ifndef __VK_STRUCTURES_INL__
#define __VK_STRUCTURES_INL__

template<typename T>
inline bool ResourcePoolTyped<T>::Initialize(Allocator* allocator, std::uint32_t poolSize) {
    return ResourcePool::Initialize(allocator, poolSize, sizeof(T));
}

template<typename T>
inline void ResourcePoolTyped<T>::Shutdown() {
    if (FreeIndicesHead != 0) {
        Logln("Resource pool has unfreed resources");

        for (std::uint32_t i = 0; i < FreeIndicesHead; ++i) {
            Log("\tResource {}, {}\n", FreeIndices[i], Get(FreeIndices[i])->Name);
        }
    }
    ResourcePool::Shutdown();
}

template<typename T>
inline T* ResourcePoolTyped<T>::Obtain() {
    std::uint32_t resource_index = ResourcePool::ObtainResource();
    if (resource_index != std::numeric_limits<std::uint32_t>::max()) {
        T* resource = Get(resource_index);
        resource->PoolIndex = resource_index;
        return resource;
    }

    return nullptr;
}

template<typename T>
inline void ResourcePoolTyped<T>::Release(T* resource) {
    ResourcePool::ReleaseResource(resource->PoolIndex);
}

template<typename T>
inline T* ResourcePoolTyped<T>::Get(std::uint32_t index) {
    return (T*)ResourcePool::AccessResource(index);
}

template<typename T>
inline const T* ResourcePoolTyped<T>::Get(std::uint32_t index) const {
    return (const T*)ResourcePool::AccessResource(index);
}

#endif // __VK_STRUCTURES_INL__