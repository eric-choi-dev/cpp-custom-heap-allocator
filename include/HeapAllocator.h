#ifndef HEAP_ALLOCATOR_H
#define HEAP_ALLOCATOR_H

#include <cstddef>
#include <mutex>
#include <iostream>
#include <vector>

// 8-byte alignment for modern architectures
constexpr size_t ALIGNMENT = 8;

struct BlockHeader {
    size_t size;           // Size of the data part (excluding header)
    bool is_free;          // Allocation status
    BlockHeader* next;     // Pointer to the next block in the list

    // Helper to get the memory address after the header
    void* get_data() {
        return reinterpret_cast<void*>(this + 1);
    }
};

class HeapAllocator {
public:
    HeapAllocator(size_t total_size);
    ~HeapAllocator();

    void* alloc(size_t size);
    void free(void* ptr);
    
    // Debugging utility to print heap status
    void debug_heap_info();

private:
    void* heap_start;      // Pointer to the start of the managed memory
    BlockHeader* free_list;// Head of the block list
    std::mutex mtx;        // Mutex for thread safety

    // Internal helpers
    void split_block(BlockHeader* block, size_t size);
    void coalesce();
    size_t align(size_t n);
};

#endif // HEAP_ALLOCATOR_H
