#include "HeapAllocator.h"
#include <vector>
#include <thread>
#include <chrono>

struct GameObject {
    int id;
    double position[3];
    char name[32];
};

void thread_worker(HeapAllocator& allocator, int id) {
    // Simulate work: Alloc -> Sleep -> Free
    void* p = allocator.alloc(128); // allocate 128 bytes
    if (p) {
        std::cout << "Thread " << id << " allocated 128 bytes.\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        allocator.free(p);
        std::cout << "Thread " << id << " freed 128 bytes.\n";
    } else {
        std::cout << "Thread " << id << " allocation failed!\n";
    }
}

int main() {
    std::cout << "Initializing Custom Heap Allocator with 1024 bytes...\n";
    HeapAllocator heap(1024);
    
    heap.debug_heap_info();

    // 1. Basic Allocation Scenario
    std::cout << "\n[Test 1] Allocating integers and objects...\n";
    int* pInt = (int*)heap.alloc(sizeof(int));
    *pInt = 42;
    std::cout << "Allocated int: " << *pInt << "\n";

    GameObject* pObject = (GameObject*)heap.alloc(sizeof(GameObject));
    pObject->id = 1;
    std::cout << "Allocated GameObject (Size: " << sizeof(GameObject) << ")\n";

    heap.debug_heap_info();

    // 2. Coalescing Test
    std::cout << "\n[Test 2] Freeing pointers to test coalescing...\n";
    heap.free(pInt);
    std::cout << "Freed int.\n";
    heap.debug_heap_info(); // Should show a small free block and an allocated block

    heap.free(pObject);
    std::cout << "Freed GameObject.\n";
    heap.debug_heap_info(); // Should show one large free block (merged)

    // 3. Fragmentation / Splitting Test
    std::cout << "\n[Test 3] Allocating multiple blocks to test splitting...\n";
    void* p1 = heap.alloc(64);
    void* p2 = heap.alloc(64);
    void* p3 = heap.alloc(64);
    heap.debug_heap_info();
    
    std::cout << "Freeing middle block (p2)...\n";
    heap.free(p2);
    heap.debug_heap_info(); // Should show Allocated -> Free -> Allocated

    std::cout << "Freeing p1 and p3 to coalesce all...\n";
    heap.free(p1);
    heap.free(p3);
    heap.debug_heap_info(); // Back to one large free block

    // 4. Thread Safety Test (Simple)
    std::cout << "\n[Test 4] Thread Safety (Spawning 5 threads)...\n";
    std::vector<std::thread> threads;
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back(thread_worker, std::ref(heap), i);
    }

    for (auto& t : threads) {
        t.join();
    }
    
    heap.debug_heap_info(); // Should be fully free if all threads free their memory

    return 0;
}
