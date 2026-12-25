#include "Renderer/VK/pch.h"
#include "Renderer/VK/Memory.hpp"

// Define this and add StackWalker to heavy memory profile
//#define RAPTOR_MEMORY_STACK

//
#define HEAP_ALLOCATOR_STATS

//#define RAPTOR_MEMORY_DEBUG
#if defined (RAPTOR_MEMORY_DEBUG)
    #define hy_mem_assert(cond) hy_assert(cond)
#else
    #define hy_mem_assert(cond)
#endif // RAPTOR_MEMORY_DEBUG




// Walker 함수들
static void ExitWalker(void* ptr, size_t size, int used, void* user) {
    MemoryStatistics* stats = reinterpret_cast<MemoryStatistics*>(user);
    stats->Add(used ? size : 0);

    if (used)
        Logln("Found active allocation {}, {}", ptr, size);
}

void MemoryCopy(void* destination, void* source, size_t size) {
    std::memcpy(destination, source, size);
}

size_t MemoryAlign(size_t size, size_t alignment) {
    return (size + alignment - 1) & ~(alignment - 1);
}




//===========================================================================================================
// MemoryStatistics
//===========================================================================================================
void MemoryStatistics::Add(size_t a) {
    if (a) {
        AllocatedBytes += a;
        ++AllocationCount;
    }
}
//-----------------------------------------------------------------------------------------------------------




//===========================================================================================================
// HeapAllocator
//===========================================================================================================
HeapAllocator::~HeapAllocator() {}

bool HeapAllocator::Initialize(size_t size) {
    Memory = malloc(size);
    MaxSize = size;
    AllocatedSize = 0;

    TlsfHandle = tlsf_create_with_pool(Memory, size);

    Logln("HeapAllocator of size {} created", size);

    return true;
}

void HeapAllocator::Shutdown() {
    // Check memory at the application exit.
    MemoryStatistics stats{ 0, MaxSize };
    pool_t pool = tlsf_get_pool(TlsfHandle);
    tlsf_walk_pool(pool, ExitWalker, (void*)&stats);

    if (stats.AllocatedBytes) {
        Logln(
            "HeapAllocator Shutdown.\n===============\nFAILURE! Allocated memory detected. allocated {}, total {}\n===============\n\n", 
            stats.AllocatedBytes, stats.TotalBytes);
    }
    else {
        Logln("HeapAllocator Shutdown - all memory free!");
    }

    assert(stats.AllocatedBytes == 0 && "Allocations still present. Check your code!");

    tlsf_destroy(TlsfHandle);

    free(Memory);
}

void* HeapAllocator::Allocate(size_t size, size_t alignment) {
#if defined (HEAP_ALLOCATOR_STATS)
    void* allocated_memory = alignment == 1 ? tlsf_malloc(TlsfHandle, size) : tlsf_memalign(TlsfHandle, alignment, size);
    size_t actualSize = tlsf_block_size(allocated_memory);
    AllocatedSize += actualSize;

    /*if ( size == 52224 ) {
        return allocated_memory;
    }*/
    return allocated_memory;
#else
    return tlsf_malloc(TlsfHandle, size);
#endif // HEAP_ALLOCATOR_STATS
}

void* HeapAllocator::Allocate(size_t size, size_t alignment, const char* file, int line) {
    return Allocate(size, alignment);
}

bool HeapAllocator::Deallocate(void* pointer) {
#if defined (HEAP_ALLOCATOR_STATS)
    size_t actualSize = tlsf_block_size(pointer);
    AllocatedSize -= actualSize;

    tlsf_free(TlsfHandle, pointer);

    return true;
#else
    tlsf_free(TlsfHandle, pointer);

    return true;
#endif
}
//-----------------------------------------------------------------------------------------------------------




//===========================================================================================================
// StackAllocator
//===========================================================================================================
bool StackAllocator::Initialize(size_t size) {
    Memory = reinterpret_cast<std::uint8_t*>(malloc(size));
    AllocatedSize = 0;
    TotalSize = size;

    return true;
}

void StackAllocator::Shutdown() {
	free(Memory);
}

void* StackAllocator::Allocate(size_t size, size_t alignment) {
    assert(size > 0);

    const size_t NewStart = MemoryAlign(AllocatedSize, alignment);
    assert(NewStart < TotalSize);

    const size_t NewAllocatedSize = NewStart + size;
    if (NewAllocatedSize > TotalSize) {
        hy_mem_assert(false && "Overflow");

        return nullptr;
    }

    AllocatedSize = NewAllocatedSize;

    return Memory + NewStart;
}

void* StackAllocator::Allocate(size_t size, size_t alignment, const char* file, int line) {
    return Allocate(size, alignment);
}

bool StackAllocator::Deallocate(void* pointer) {
    // 다른 버퍼의 포인터가 전달될 수 있으므로 주소를 정수로 변환한 뒤 차이를 계산합니다.
    const auto Address = reinterpret_cast<std::uintptr_t>(pointer);
    const auto Start = reinterpret_cast<std::uintptr_t>(Memory);
    if (Address < Start)
        ReturnFalse("Stack allocator free at {} is {} bytes before buffer {} (size {}, allocated {})",
            pointer, Start - Address, static_cast<void*>(Memory), TotalSize, AllocatedSize);

    const size_t SizeAtPointer = Address - Start;
    if (SizeAtPointer >= TotalSize)
        ReturnFalse("Stack allocator free at {} is outside buffer {} (offset {}, size {}, allocated {})",
            pointer, static_cast<void*>(Memory), SizeAtPointer, TotalSize, AllocatedSize);

    if (SizeAtPointer >= AllocatedSize)
        ReturnFalse("Stack allocator free at {} is beyond allocated bytes in buffer {} (offset {}, size {}, allocated {})",
            pointer, static_cast<void*>(Memory), SizeAtPointer, TotalSize, AllocatedSize);

    AllocatedSize = SizeAtPointer;

    return true;
}

size_t StackAllocator::GetMarker() {
    return AllocatedSize;
}

void StackAllocator::FreeMarker(size_t marker) {
    const size_t Difference = marker - AllocatedSize;
    if (Difference > 0) AllocatedSize = marker;
}

void StackAllocator::Clear() {
    AllocatedSize = 0;
}
//-----------------------------------------------------------------------------------------------------------




//===========================================================================================================
// DoubleStackAllocator
//===========================================================================================================
bool DoubleStackAllocator::Initialize(size_t size) {
    return false;
}

void DoubleStackAllocator::Shutdown() {
    
}

void* DoubleStackAllocator::Allocate(size_t size, size_t alignment) {
    return nullptr;
}

void* DoubleStackAllocator::Allocate(size_t size, size_t alignment, const char* file, int line) {
    return nullptr;
}

bool DoubleStackAllocator::Deallocate(void* pointer) {
    return true;
}

void* DoubleStackAllocator::AllocateTop(size_t size, size_t alignment) {
    return nullptr;
}

void* DoubleStackAllocator::AllocateBottom(size_t size, size_t alignment) {
    return nullptr;
}

bool DoubleStackAllocator::DeallocateTop(size_t size) {
    return false;
}

bool DoubleStackAllocator::DeallocateBottom(size_t size) {
    return false;
}

size_t DoubleStackAllocator::GetTopMarker() {
    return 0;
}

size_t DoubleStackAllocator::GetBottomMarker() {
	return 0;
}

void DoubleStackAllocator::FreeTopMarker(size_t marker) {

}

void DoubleStackAllocator::FreeBottomMarker(size_t marker) {

}

void DoubleStackAllocator::ClearTop() {

}

void DoubleStackAllocator::ClearBottom() {

}
//-----------------------------------------------------------------------------------------------------------
