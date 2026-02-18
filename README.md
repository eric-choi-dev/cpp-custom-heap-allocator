# High-Performance Custom Heap Allocator (C++)

![Language](https://img.shields.io/badge/language-C%2B%2B17-blue.svg)
![Topic](https://img.shields.io/badge/topic-Memory%20Management-green.svg)

## 🚀 Overview
A thread-safe, custom memory allocator implemented in **C++17**. 
This project simulates a low-level heap manager (similar to `malloc`/`free`), designed to handle dynamic memory requests efficiently while minimizing **external fragmentation**. It is built to demonstrate core systems programming concepts required for OS kernel and embedded systems development.

## 🛠 Tech Stack
* **Language:** C++17
* **Core Mechanisms:** Raw Pointer Arithmetic, Linked Lists (Free List)
* **Allocation Strategy:** First-Fit Algorithm
* **Concurrency:** `std::mutex`, `std::lock_guard` for Thread Safety

## 💡 Key Features
* **First-Fit Allocation:** efficient search for the first available block that fits the requested size.
* **Block Coalescing:** Automatically merges adjacent free blocks upon deallocation to reduce external fragmentation.
* **Block Splitting:** Splits large free blocks into smaller chunks to optimize memory utilization.
* **Thread Safety:** Protects the heap structure with mutex locks to allow concurrent allocations from multiple threads (simulated in `main.cpp`).

## 🔍 Technical Deep Dive
### 1. Why Custom Allocators?
In embedded systems or real-time applications, standard `malloc` can be non-deterministic. A custom allocator allows for predictable performance and specialized memory management strategies (e.g., for specific object sizes).

### 2. Fragmentation Management
* **Coalescing:** When `free()` is called, the allocator checks the previous and next blocks. If they are free, they are merged into one larger block. This prevents the heap from becoming Swiss cheese (lots of tiny, unusable gaps).
* **Splitting:** If a requested size is `64 bytes` but the only available block is `1024 bytes`, the allocator splits it, returning `64 bytes` and keeping `960 bytes` as a new free block.

## 💻 How to Build & Run
```bash
mkdir build && cd build
cmake ..
# For Linux/Mac:
make
./heap_demo

# For Windows:
cmake --build .
.\Debug\heap_demo.exe