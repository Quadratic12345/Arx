

#pragma once

#include <cstddef>
#include <cstdint>

namespace Arx {

    class Arena;

    struct ArenaMark {

        const Arena* owner = nullptr;

        std::size_t chunk_index = 0;
        std::size_t offset = 0;

        // Restore requested allocation count.
        std::size_t total_used = 0;

        // Restore destructor tracking position.
        std::size_t destructor_count = 0;

        std::uint64_t generation = 0;
        std::uint64_t id = 0;
    };

}
