#include "Arx/stats.hpp"
#include<algorithm>
#include<ostream>

namespace Arx{
    void ArenaStats::record_allocation(std::size_t requested,std::size_t consumed)noexcept
    {
        requested_bytes+=requested;
        used_bytes+=consumed;
        //alignment padding
        padding_bytes+=consumed-requested;
        ++allocation_count;
        //updating the most memory usage
        most_used_bytes=std::max(most_used_bytes,used_bytes);
    }
    //new chunk comes
    void ArenaStats::record_chunk_allocation(std::size_t capacity)noexcept{
        reserved_bytes+=capacity;
        ++chunk_count;
        ++chunk_allocation;
    }
    //updating the current number of chunks
    void ArenaStats::set_chunk_count(std::size_t count)noexcept{
        chunk_count=count;
    }
    //updating the reserved memory
    void ArenaStats::set_reserved_bytes(std::size_t bytes)noexcept{
        reserved_bytes=bytes;
    }
    void ArenaStats::reset_usage()noexcept{
        requested_bytes=0;
        used_bytes=0;
        padding_bytes=0;
        allocation_count=0;
    }
    //calculating the unused reserved memory
    std::size_t ArenaStats::free_bytes() const noexcept{
        if(reserved_bytes<used_bytes)
            return 0;
        return reserved_bytes-used_bytes;
    }
    double ArenaStats::padding_ratio() const noexcept {

        if (used_bytes == 0)
            return 0.0;

        return static_cast<double>(padding_bytes) /
               static_cast<double>(used_bytes);
    }
    //calculating the memory utilization
    double ArenaStats::utilization() const noexcept {

        if (reserved_bytes == 0)
            return 0.0;

        return static_cast<double>(used_bytes) /
               static_cast<double>(reserved_bytes);
    }

    void ArenaStats::print(std::ostream& out) const {

        out << "\n Arx Statistics \n";

        out << "Requested memory: "
            << requested_bytes << " bytes\n";

        out << "Used memory: "
            << used_bytes << " bytes\n";

        out << "Reserved memory: "
            << reserved_bytes << " bytes\n";

        out << "Free memory: "
            << free_bytes() << " bytes\n";

        out << "Alignment padding: "
            << padding_bytes << " bytes\n";

        out << "Most usage: "
            << most_used_bytes << " bytes\n";

        out << "Allocation count: "
            << allocation_count << '\n';

        out << "Active chunks: "
            << chunk_count << '\n';

        out << "Total chunk allocations: "
            << chunk_allocations << '\n';

        out << "Memory utilization: "
            << utilization() * 100.0 << "%\n";

        out << "Padding ratio: "
            << padding_ratio() * 100.0 << "%\n";
    }
}
