


#pragma once

#include "chunk.hpp"
#include "checkpoint.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>
#include <vector>

namespace Arx {

    class Arena {

    public:

        explicit Arena(std::size_t chunk_size = 64 * 1024);

        ~Arena() noexcept;

        // Prevent copying.
        Arena(const Arena&) = delete;

        Arena& operator=(const Arena&) = delete;

        // Allocate raw memory.
        void* allocate(
            std::size_t size,
            std::size_t alignment = alignof(std::max_align_t)
        );

        // Construct an object inside arena memory.
        template <typename T, typename... Args>
        T* make(Args&&... args);

        // Reset all arena memory.
        void reset() noexcept;

        // Create a checkpoint.
        ArenaMark mark();

        // Restore a checkpoint.
        bool rewind(const ArenaMark& checkpoint) noexcept;

        // Memory statistics.
        std::size_t used() const noexcept;

        std::size_t bytes_used() const noexcept;

        std::size_t bytes_reserved() const noexcept;


    private:

        // Tracks objects that require destruction.
        struct DestructorRecord {

            void* object;

            void (*destroy)(void*) noexcept;
        };

        std::vector<std::unique_ptr<Chunk>> chunks_;

        std::size_t chunk_size_;

        std::size_t current_chunk_ = 0;

        std::size_t total_used_ = 0;

        std::size_t peak_used_ = 0;

        // Destructor tracking.
        std::vector<DestructorRecord> destructors_;

        // Checkpoint tracking.
        std::uint64_t generation_ = 1;

        std::uint64_t next_mark_id_ = 1;

        std::vector<std::uint64_t> active_marks_;

        Chunk& add_chunk(std::size_t minimum_capacity);

        // Destroy objects after a particular position.
        void destroy_to(std::size_t count) noexcept;

        // Type-specific destructor callback.
        template <typename T>
        static void destroy_object(void* ptr) noexcept {

            std::destroy_at(static_cast<T*>(ptr));
        }
    };


    // Template implementation must remain in the header.

    template <typename T, typename... Args>
    T* Arena::make(Args&&... args) {

        static_assert(
            std::is_nothrow_destructible_v<T>,
            "Arena-managed objects must have noexcept destructors"
        );

        // Step 1: Allocate correctly aligned memory.
        void* memory = allocate(sizeof(T), alignof(T));

        // Step 2: Construct object in allocated memory.
        T* object = std::construct_at(
            static_cast<T*>(memory),
            std::forward<Args>(args)...
        );

        // Step 3: Register destructor if needed.
        if constexpr (!std::is_trivially_destructible_v<T>) {

            try {

                destructors_.push_back({
                    object,
                    &Arena::destroy_object<T>
                });

            }
            catch (...) {

                // If registration fails, destroy the object.
                std::destroy_at(object);

                throw;
            }
        }

        return object;
    }

}
