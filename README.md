# ARX C++20 Arena Allocator

ARX is a custom memory allocator written in **C++20** that implements arena-based memory management using a bump-pointer allocation strategy.

Instead of repeatedly requesting and releasing small memory blocks from the heap, ARX reserves larger memory chunks and allocates objects from them. Memory can then be reclaimed efficiently through a bulk reset operation.

## Features

- **Bump-pointer allocation:** Fast allocation by advancing a memory offset.
- **Memory alignment:** Supports aligned allocations with power-of-two alignment validation.
- **Multi-chunk allocation:** Automatically allocates additional chunks when the current chunk runs out of space.
- **Bulk reset:** Reclaims all arena allocations without individually freeing each allocation.
- **Checkpoint and rewind:** Save an allocation state and return to it later.
- **Nested checkpoints:** Supports multiple active checkpoints and invalidates newer checkpoints when rewinding.
- **Typed allocation:** Construct objects directly inside the arena using `make<T>()`.
- **Destructor tracking:** Automatically invokes non-trivial object destructors in reverse construction order.
- **Memory statistics:** Tracks used memory and reserved memory.
- **Automated tests:** Uses GoogleTest to validate allocator functionality.
- **Benchmarks:** Provides a benchmark executable for measuring allocation performance.

## Project Structure

```text
ARX/
├── include/
│   ├── chunk.hpp
│   ├── arena.hpp
│   └── checkpoint.hpp
│
├── src/
│   ├── chunk.cpp
│   └── arena.cpp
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
├── examples/
│   └── basic_allocation.cpp
│
├── CMakeLists.txt
└── README.md
```

## Architecture

### 1. Chunk

The `Chunk` class manages an individual memory block.

Responsibilities:
- Owns the allocated memory.
- Tracks the current allocation offset.
- Calculates alignment padding.
- Performs allocation within the available capacity.
- Supports reset and rewind operations.

### 2. Arena

The `Arena` class manages multiple chunks.

Responsibilities:
- Coordinates allocations across chunks.
- Creates additional chunks when necessary.
- Provides typed allocation through `make<T>()`.
- Tracks memory usage.
- Manages checkpoints and object destructors.

### 3. Checkpoint

The `ArenaMark` structure stores the allocator state at a particular point.

It records:
- Owning arena.
- Chunk index.
- Allocation offset.
- Memory usage.
- Destructor count.
- Generation and checkpoint ID.

This allows the allocator to rewind to a previous allocation state.

### 4. Destructor Tracking

Objects created using `make<T>()` are constructed inside arena-managed memory.

For non-trivially destructible types, ARX stores a destructor callback. During reset, rewind, or arena destruction, these callbacks are invoked in reverse construction order.

This ensures that objects such as `std::string` have their destructors executed even though their memory is managed by the arena.

## Requirements

- C++20 compatible compiler
- CMake 3.16 or newer
- Git
- GoogleTest (automatically fetched through CMake when tests are enabled)

## Building ARX

Clone the repository:

```bash
git clone https://github.com/YOUR_USERNAME/Arx.git
cd Arx
```

Configure the Release build:

```bash
cmake -S . -B build-release \
  -DCMAKE_BUILD_TYPE=Release \
  -DARX_BUILD_TESTS=ON \
  -DARX_BUILD_BENCHMARKS=ON \
  -DARX_BUILD_EXAMPLES=ON
```

Compile the project:

```bash
cmake --build build-release -j$(nproc)
```

This builds the allocator library, example program, benchmark executable, and test executable.

## Running the Example

Run the demonstration program:

```bash
./build-release/arx_demo
```

The example demonstrates:
- Creating an arena with an initial capacity of 1024 bytes.
- Allocating an integer.
- Allocating a double.
- Allocating a `std::string`.
- Tracking memory usage.
- Resetting the arena.

### Example Output

```text
ARX MEMORY ALLOCATOR

[1] Creating arena
Initial reserved memory: 1024 bytes

[2] Allocating integer
Value: 100
Memory used: 4 bytes

[3] Allocating double
Value: 25.5
Memory used: 12 bytes

[4] Allocating string
Value: Hello from ARX!
Memory used: 44 bytes

[5] Resetting arena
Memory used after reset: 0 bytes
Reserved memory: 1024 bytes
```

The example shows that memory usage increases as allocations are made.

After calling `reset()`, used memory returns to zero, while the reserved 1024-byte chunk remains available for subsequent allocations.

## Running Benchmarks

ARX includes a benchmark executable:

```bash
./build-release/arx_benchmark
```

The benchmark measures allocation performance for the workloads implemented in `benchmarks/benchmark.cpp`.

For meaningful comparisons:
- Use equivalent allocation sizes and iteration counts.
- Run the benchmark in Release mode.
- Repeat measurements to reduce timing noise.
- Compare allocation and deallocation costs under equivalent workloads.

The benchmark should be interpreted according to the implementations actually included in the benchmark source. A heap comparison using `std::make_unique` is not equivalent to a complete comparison against `malloc/free`, `new/delete`, and `std::pmr::monotonic_buffer_resource`.

## Running Tests

Run the complete test suite:

```bash
ctest --test-dir build-release --output-on-failure
```

Alternatively, run the GoogleTest executable directly:

```bash
./build-release/arx_tests
```

The test suite covers:
- Basic arena allocation.
- Memory alignment.
- Checkpoint and rewind operations.
- Stress and multi-chunk allocation.
- Destructor invocation.
- Reverse-order destruction.
- Reset and arena destruction.

## Useful Development Commands

Configure and rebuild after modifying source code:

```bash
cmake -S . -B build-release \
  -DCMAKE_BUILD_TYPE=Release \
  -DARX_BUILD_TESTS=ON \
  -DARX_BUILD_BENCHMARKS=ON \
  -DARX_BUILD_EXAMPLES=ON

cmake --build build-release -j$(nproc)
```

Run the example:

```bash
./build-release/arx_demo
```

Run benchmarks:

```bash
./build-release/arx_benchmark
```

Run tests:

```bash
ctest --test-dir build-release --output-on-failure
```
