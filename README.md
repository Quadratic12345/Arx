# ARX 

A C++20 Arena Allocator

**A lightweight, multi-chunk arena memory allocator built from scratch in C++20.**

ARX is a custom memory allocator designed for fast, predictable temporary memory allocation. It uses a bump-pointer allocation strategy, dynamically manages memory chunks, and supports checkpoint-based rollback and automatic destruction of arena-managed objects.

The goal of ARX is to explore low-level memory management, allocation strategies, object lifetimes, and performance optimization in modern C++.

---

## Features

- **Bump-pointer allocation:** Fast sequential memory allocation using an offset.
- **Memory alignment:** Supports power-of-two alignment requirements.
- **Dynamic chunk management:** Automatically allocates additional chunks when existing memory is exhausted.
- **Bulk reset:** Reclaims all allocated memory without individually freeing allocations.
- **Checkpoint and rewind:** Save allocation states and roll back to earlier positions.
- **Nested checkpoints:** Supports multiple active checkpoints with invalidation of newer checkpoints after rollback.
- **Typed object construction:** Construct objects directly inside arena memory using `make<T>()`.
- **Destructor tracking:** Automatically invokes non-trivial destructors during reset, rewind, and arena destruction.
- **Memory statistics:** Track requested bytes used and total memory reserved.
- **GoogleTest suite:** Tests allocation, alignment, checkpoints, stress cases, and object destruction.
- **Benchmark suite:** Compare ARX with `malloc`, `operator new`, and `std::pmr::monotonic_buffer_resource`.

## Architecture

ARX uses a multi-chunk architecture. Each chunk owns a contiguous block of memory and maintains an offset indicating the next available allocation position.

```text
                  ARX ARENA
                      |
          +-----------+-----------+
          |           |           |
       Chunk 1     Chunk 2     Chunk 3
          |           |           |
       Memory      Memory      Memory
          |           |           |
       Offset      Offset      Offset
```

### Chunk

The `Chunk` class is responsible for managing an individual memory block.

Responsibilities:

- Acquire and own memory.
- Allocate memory with the requested alignment.
- Track used and remaining capacity.
- Reset its allocation offset.
- Rewind to a previously saved offset.

### Arena

The `Arena` class manages multiple chunks.

When the current chunk cannot satisfy an allocation, ARX searches existing chunks and creates another chunk when necessary.

Responsibilities:

- Manage chunk allocation and reuse.
- Handle alignment-aware allocation.
- Track memory usage.
- Create and restore checkpoints.
- Track object destructors.
- Perform bulk memory reset.

### Checkpoint system

An `ArenaMark` stores the arena state at a particular point in time.

It records:

- Arena ownership.
- Chunk index.
- Allocation offset.
- Total requested memory used.
- Destructor registry position.
- Generation and checkpoint ID.

When rewinding, ARX destroys objects created after the checkpoint, restores the saved allocation position, and resets subsequent chunks.

### Destructor tracking

C++ objects constructed inside raw arena memory do not automatically have their destructors invoked when the memory is reset.

ARX addresses this through its typed construction API:

```cpp
arena.make<MyObject>(arguments);
```

For non-trivially destructible types, ARX registers a destructor callback and invokes registered destructors in reverse construction order.

This happens when:

- The arena is reset.
- The arena is rewound to an earlier checkpoint.
- The arena is destroyed.

---

## Project Structure

```text
Arx/
├── include/
│   ├── arena.hpp
│   ├── chunk.hpp
│   └── checkpoint.hpp
│
├── src/
│   ├── arena.cpp
│   └── chunk.cpp
│
├── tests/
│   ├── test_arena.cpp
│   ├── test_alignment.cpp
│   ├── test_checkpoint.cpp
│   ├── test_stress.cpp
│   └── test_destructor.cpp
│
├── benchmarks/
│   └── benchmark.cpp
│
├── CMakeLists.txt
└── README.md
```

## Requirements

- C++20 compatible compiler.
- CMake 3.16 or newer.
- GCC, Clang, or another compiler supporting the required C++20 features.
- Git.
- GoogleTest (automatically fetched through CMake FetchContent if configured).

## Building

Clone the repository:

```bash
git clone <YOUR_GITHUB_REPOSITORY_URL>
cd Arx
```

Configure a Debug build:

```bash
cmake -S . -B build \
  -DCMAKE_BUILD_TYPE=Debug \
  -DARX_BUILD_TESTS=ON \
  -DARX_BUILD_BENCHMARKS=OFF
```

Build:

```bash
cmake --build build -j$(nproc)
```

Run tests:

```bash
ctest --test-dir build --output-on-failure
```

## Usage

Include the arena header:

```cpp
#include "arena.hpp"
```

### 1. Basic allocation

```cpp
#include "arena.hpp"

#include <iostream>

int main() {

    Arx::Arena arena(64 * 1024);

    void* memory = arena.allocate(128);

    if (memory != nullptr) {
        std::cout << "Memory allocated successfully\n";
    }

    std::cout << "Bytes used: "
              << arena.bytes_used() << '\n';

    std::cout << "Bytes reserved: "
              << arena.bytes_reserved() << '\n';

    return 0;
}
```

### 2. Typed object construction

Use `make<T>()` to construct an object directly inside arena memory.

```cpp
#include "arena.hpp"

#include <iostream>
#include <string>

int main() {

    Arx::Arena arena;

    std::string* message =
        arena.make<std::string>("Hello from ARX!");

    std::cout << *message << '\n';

    arena.reset();

    return 0;
}
```

ARX tracks non-trivial destructors and invokes them when the arena is reset, rewound, or destroyed.

### 3. Checkpoints and rewind

Save the current allocation state and return to it later.

```cpp
#include "arena.hpp"

#include <iostream>

int main() {

    Arx::Arena arena;

    arena.allocate(100);

    auto checkpoint = arena.mark();

    arena.allocate(200);
    arena.allocate(300);

    std::cout << "Before rewind: "
              << arena.used() << '\n';

    arena.rewind(checkpoint);

    std::cout << "After rewind: "
              << arena.used() << '\n';

    return 0;
}
```

Memory allocated after the checkpoint becomes available for reuse.

### 4. Reset

Reset the entire arena:

```cpp
arena.reset();
```

All registered non-trivial objects are destroyed, all chunks are reset, and previous checkpoints are invalidated.

The underlying chunk memory remains reserved for reuse.

---

## Benchmarking

ARX includes a standalone benchmark executable for comparing allocation performance against standard allocation strategies.

### Compared allocators

| Allocator | Description |
|---|---|
| ARX | Multi-chunk arena allocator |
| `malloc/free` | C standard heap allocation |
| `new/delete` | C++ heap allocation |
| `std::pmr::monotonic_buffer_resource` | Standard C++ monotonic arena allocator |

### Benchmark workloads

The current benchmark includes:

- 16-byte allocations.
- 64-byte allocations.
- 256-byte allocations.
- 1024-byte allocations.
- 50,000 allocations per round.
- Five rounds per allocation size.
- Median execution time.

### Build benchmarks

```bash
cmake -S . -B build-release \
  -DCMAKE_BUILD_TYPE=Release \
  -DARX_BUILD_TESTS=ON \
  -DARX_BUILD_BENCHMARKS=ON
```

Compile:

```bash
cmake --build build-release -j$(nproc)
```

Run tests:

```bash
ctest --test-dir build-release --output-on-failure
```

Run benchmarks:

```bash
./build-release/arx_benchmarks
```

### Benchmark methodology

The benchmark measures allocation time separately from cleanup time.

- ARX reset is outside the timed allocation loop.
- `free()` and `operator delete()` are outside the timed allocation loop.
- PMR resource release is outside the timed allocation loop.
- Measurements use the median of five rounds.

Benchmark results depend on hardware, compiler, optimization settings, operating system, and workload. Run multiple times under similar system conditions before drawing conclusions.

**No performance advantage is assumed.** ARX should be evaluated against the standard allocators using actual measurements.

---

## Testing

ARX uses GoogleTest for automated testing.

The test suite covers:

| Test file | Purpose |
|---|---|
| `test_arena.cpp` | Basic arena allocation and memory management |
| `test_alignment.cpp` | Alignment requirements |
| `test_checkpoint.cpp` | Checkpoint creation, rewind, and validation |
| `test_stress.cpp` | Repeated and large allocation workloads |
| `test_destructor.cpp` | Object destruction and lifetime management |

Run the complete suite:

```bash
ctest --test-dir build --output-on-failure
```

---

## Design Considerations

### Why a bump-pointer allocator?

A bump-pointer allocator makes allocation straightforward: reserve memory at the current offset and advance the offset.

This avoids maintaining individual free lists or searching for suitable free blocks during ordinary allocations.

### Why multiple chunks?

A fixed-size arena can run out of memory. ARX addresses this by acquiring additional chunks as required.

This provides dynamic growth while preserving the simplicity of sequential allocation inside each chunk.

### Why checkpoints?

Bulk reset is useful when all allocated objects share the same lifetime.

Checkpoints provide more flexibility by allowing an application to discard temporary allocations without losing earlier allocations.

### Why destructor tracking?

C++ objects can own resources such as strings, vectors, file handles, or other RAII-managed objects.

Tracking non-trivial destructors helps ARX manage the lifetimes of objects constructed inside its memory.

---


**ARX Exploring memory management, one allocation at a time.**
