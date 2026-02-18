#include "HeapAllocator.h"
#include <cstdlib>
#include <cstring>
#include <iostream>

HeapAllocator::HeapAllocator(size_t total_size) {
    // Simulate heap memory by allocating a large chunk from the OS
    heap_start = std::malloc(total_size);
    if (!heap_start) {
        throw std::bad_alloc();
    }

    // Initialize the first block to cover the entire heap
    free_list = static_cast<BlockHeader*>(heap_start);
    free_list->size = total_size - sizeof(BlockHeader);
    free_list->is_free = true;
    free_list->next = nullptr;
}

HeapAllocator::~HeapAllocator() {
    if (heap_start) {
        std::free(heap_start);
    }
}

size_t HeapAllocator::align(size_t n) {
    return (n + ALIGNMENT - 1) & ~(ALIGNMENT - 1);
}

void* HeapAllocator::alloc(size_t size) {
    std::lock_guard<std::mutex> lock(mtx);

    if (size == 0) return nullptr;

    const size_t aligned_size = align(size);
    BlockHeader* curr = free_list;

    // First-Fit Approach: Find the first block that fits
    while (curr) {
        if (curr->is_free && curr->size >= aligned_size) {
            // Check if we can split this block
            if (curr->size >= aligned_size + sizeof(BlockHeader) + ALIGNMENT) {
                split_block(curr, aligned_size);
            }
            
            curr->is_free = false;
            return curr->get_data();
        }
        curr = curr->next;
    }

    // Out of memory
    return nullptr;
}

void HeapAllocator::free(void* ptr) {
    if (!ptr) return;

    std::lock_guard<std::mutex> lock(mtx);

    // Get the header of the block
    BlockHeader* header = static_cast<BlockHeader*>(ptr) - 1;
    header->is_free = true;

    // Merge adjacent free blocks to prevent fragmentation
    coalesce();
}

void HeapAllocator::split_block(BlockHeader* block, size_t size) {
    // Calculate the address for the new free block header
    // Current block address + header size + requested size
    uintptr_t new_block_addr = reinterpret_cast<uintptr_t>(block) + sizeof(BlockHeader) + size;
    BlockHeader* new_block = reinterpret_cast<BlockHeader*>(new_block_addr);

    // Initialize the new block
    new_block->size = block->size - size - sizeof(BlockHeader);
    new_block->is_free = true;
    new_block->next = block->next;

    // Update the current block
    block->size = size;
    block->next = new_block;
}

void HeapAllocator::coalesce() {
    BlockHeader* curr = free_list;

    while (curr && curr->next) {
        if (curr->is_free && curr->next->is_free) {
            // Merge current block with the next block
            curr->size += sizeof(BlockHeader) + curr->next->size;
            curr->next = curr->next->next;
            // distinct from next iteration, we verify the new merged block against its new neighbor
            // so we don't advance 'curr' here
        } else {
            curr = curr->next;
        }
    }
}

void HeapAllocator::debug_heap_info() {
    std::lock_guard<std::mutex> lock(mtx);
    BlockHeader* curr = free_list;
    std::cout << "--- Heap Status ---\n";
    size_t offset = 0;
    while (curr) {
        std::cout << "Block at offset " << offset 
                  << " | Size: " << curr->size 
                  << " | " << (curr->is_free ? "FREE" : "ALLOCATED") 
                  << "\n";
        
        offset += sizeof(BlockHeader) + curr->size;
        curr = curr->next;
    }
    std::cout << "-------------------\n";
}
