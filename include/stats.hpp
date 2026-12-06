#pragma once
#include <cstddef>
#include<cstdint>
namespace Arx{
    struct ArenaStats{
        //the memory size requested
        std::size_t requested_bytes=0;
        //memory consumed
        std::size_t used_bytes=0;
        //memory reserved
        std::size_t reserved_bytes=0;
        //memory consumed usign padding
        std::size_t padding_bytes=0;
        //highest memory used
        std::size_t most_used_bytes=0;
        //allocation requests
        std::size_t allocation_count=0;
        //chunks currently
        std::size_t chunk_allocations=0;
        //chunks
        std::size_t chunk_allocations=0;

        //the unused reserved memory
        std::size_t free_bytes() const noexcept{
        return reserved_bytes>=used_bytes ? reserved_bytes - used_bytes:0;
        }
        //alignment
        double padding_ratio() const noexcept{
            if(used_bytes==0)
                return 0.0;
            return static_cast<double>(padding_bytes)/static_cast<double>(used_bytes);
        }
        //reserved memory
        double utilization() const noexcept{
            if(reserved_bytes==0)
                return 0.0;
            return static_cast<double>(used_bytes)/static_cast<double>(reserved_bytes);
        }

    };
}
