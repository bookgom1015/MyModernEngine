#pragma once

#include "Renderer/VK/Service.hpp"

// Memory Methods /////////////////////////////////////////////////////
void MemoryCopy(void* destination, void* source, size_t size);

//
//  Calculate aligned memory size.
size_t MemoryAlign(size_t size, size_t alignment);

// Memory Structs /////////////////////////////////////////////////////
//
//
struct MemoryStatistics {
    size_t AllocatedBytes;
    size_t TotalBytes;

    std::uint32_t AllocationCount;

    void Add(size_t a);
}; // struct MemoryStatistics

//
//
struct Allocator {
    virtual ~Allocator() = default;
    virtual void* Allocate(size_t size, size_t alignment) = 0;
    virtual void* Allocate(size_t size, size_t alignment, const char* file, int line) = 0;

    virtual bool Deallocate(void* pointer) = 0;
}; // struct Allocator

//
//
struct HeapAllocator : public Allocator {
    ~HeapAllocator() override;

    bool Initialize(size_t size);
    void Shutdown();

    void* Allocate(size_t size, size_t alignment) override;
    void* Allocate(size_t size, size_t alignment, const char* file, int line) override;

    bool Deallocate(void* pointer) override;

    void*   TlsfHandle;
    void*   Memory;
    size_t  AllocatedSize   = 0;
    size_t  MaxSize         = 0;

}; // struct HeapAllocator

//
//
struct StackAllocator : public Allocator {
    bool Initialize(size_t size);
    void Shutdown();

    void* Allocate(size_t size, size_t alignment) override;
    void* Allocate(size_t size, size_t alignment, const char* file, int line) override;

    bool Deallocate(void* pointer) override;

    size_t GetMarker();
    void FreeMarker(size_t marker);

    void Clear();

    std::uint8_t*   Memory          = nullptr;
    size_t          TotalSize       = 0;
    size_t          AllocatedSize   = 0;

}; // struct StackAllocator

//
//
struct DoubleStackAllocator : public Allocator {
    bool Initialize(size_t size);
    void Shutdown();

    void* Allocate(size_t size, size_t alignment) override;
    void* Allocate(size_t size, size_t alignment, const char* file, int line) override;
    bool Deallocate(void* pointer) override;

    void* AllocateTop(size_t size, size_t alignment);
    void* AllocateBottom(size_t size, size_t alignment);

    bool DeallocateTop(size_t size);
    bool DeallocateBottom(size_t size);

    size_t GetTopMarker();
    size_t GetBottomMarker();

    void FreeTopMarker(size_t marker);
    void FreeBottomMarker(size_t marker);

    void ClearTop();
    void ClearBottom();

    std::uint8_t*   Memory          = nullptr;
    size_t          TotalSize       = 0;
    size_t          Top             = 0;
    size_t          Bottom          = 0;

}; // struct DoubleStackAllocator

//
// Allocator that can only be reset.
//
struct LinearAllocator : public Allocator {
    ~LinearAllocator();

    void Initialize(size_t size);
    void Shutdown();

    void* Allocate(size_t size, size_t alignment) override;
    void* Allocate(size_t size, size_t alignment, const char* file, int line) override;

    bool Deallocate(void* pointer) override;

    void Clear();

    std::uint8_t*   Memory          = nullptr;
    size_t          TotalSize       = 0;
    size_t          AllocatedSize   = 0;
}; // struct LinearAllocator

//
// DANGER: this should be used for NON runtime processes, like compilation of resources.
struct MallocAllocator : public Allocator {
    void* Allocate(size_t size, size_t alignment) override;
    void* Allocate(size_t size, size_t alignment, const char* file, int line) override;

    bool Deallocate(void* pointer) override;
};

// Memory Service /////////////////////////////////////////////////////
// 
// 
struct MemoryServiceConfiguration {
    size_t MaximumDynamicSize = 32 * 1024 * 1024; // Defaults to max 32MB of dynamic memory.

}; // struct MemoryServiceConfiguration

//
//
struct MemoryService : public Service {
    RAPTOR_DECLARE_SERVICE(MemoryService);

    bool Initialize(void* configuration) override;
    void Shutdown() override;

    // Frame allocator
    LinearAllocator ScratchAllocator;
    HeapAllocator   SystemAllocator;

    //
    // Test allocators.
    void Test();

    static constexpr const char* Name = "raptor_memory_service";
}; // struct MemoryService

// Macro helpers //////////////////////////////////////////////////////
#define ralloca(size, allocator)    ((allocator)->Allocate( size, 1, __FILE__, __LINE__ ))
#define rallocam(size, allocator)   (reinterpret_cast<std::uint8_t*>(allocator)->Allocate( size, 1, __FILE__, __LINE__ ))
#define rallocat(type, allocator)   (reinterpret_cast<type*>(allocator)->Allocate( sizeof(type), 1, __FILE__, __LINE__ ))

#define rallocaa(size, allocator, alignment) ((allocator)->Allocate( size, alignment, __FILE__, __LINE__ ))

#define rfree(pointer, allocator) (allocator)->Deallocate(pointer)

#define rkilo(size) (size * 1024)
#define rmega(size) (size * 1024 * 1024)
#define rgiga(size) (size * 1024 * 1024 * 1024)