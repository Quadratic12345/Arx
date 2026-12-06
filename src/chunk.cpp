



#include "chunk.hpp"

#include <cstdint>
#include <limits>
#include <stdexcept>
#include <cstddef>
#include <memory>

namespace Arx {

    // Constructor: Allocate memory for the chunk.
    Chunk::Chunk(std::size_t capacity)
        : memory_(std::make_unique<std::byte[]>(capacity)),
          capacity_(capacity) {

        if (capacity == 0) {
            throw std::invalid_argument(
                "Chunk capacity cannot be zero"
            );
        }
    }

    // Allocate memory with the requested alignment.
    void* Chunk::allocate(
        std::size_t size,
        std::size_t alignment
    ) {

        if (size == 0) {
            return nullptr;
        }

        // Alignment must be a non-zero power of two.
        if (alignment == 0 ||
            (alignment & (alignment - 1)) != 0) {

            throw std::invalid_argument("Invalid alignment");
        }

        const auto base =
            reinterpret_cast<std::uintptr_t>(memory_.get());

        if (offset_ > capacity_) {
            return nullptr;
        }

        // Prevent address overflow.
        if (base >
            std::numeric_limits<std::uintptr_t>::max() - offset_) {

            return nullptr;
        }

        // Current allocation address.
        const auto current = base + offset_;

        // Calculate alignment padding.
        const auto remainder = current & (alignment - 1);

        const auto padding =
            remainder == 0 ? 0 : alignment - remainder;

        // Check whether padding fits.
        if (padding > capacity_ - offset_) {
            return nullptr;
        }

        // Calculate aligned memory offset.
        const auto aligned_offset = offset_ + padding;

        // Check whether requested size fits.
        if (size > capacity_ - aligned_offset) {
            return nullptr;
        }

        // Return the aligned memory address.
        void* result = memory_.get() + aligned_offset;

        // Update current allocation position.
        offset_ = aligned_offset + size;

        return result;
    }

    // Reset the chunk completely.
    void Chunk::reset() noexcept {
        offset_ = 0;
    }

    // Restore an earlier allocation position.
    bool Chunk::rewind(std::size_t offset) noexcept {

        // Rewinding cannot move the offset forward.
        if (offset > offset_) {
            return false;
        }

        offset_ = offset;

        return true;
    }

    // Return currently consumed bytes, including padding.
    std::size_t Chunk::used() const noexcept {
        return offset_;
    }

    // Return total chunk capacity.
    std::size_t Chunk::capacity() const noexcept {
        return capacity_;
    }

    // Return remaining available bytes.
    std::size_t Chunk::remaining() const noexcept {
        return capacity_ - offset_;
    }

}
