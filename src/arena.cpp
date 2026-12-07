



#include "arena.hpp"

#include <algorithm>
#include <limits>
#include <new>
#include <stdexcept>

namespace Arx {

    // Constructor.
    Arena::Arena(std::size_t chunk_size)
        : chunk_size_(chunk_size) {

        if (chunk_size == 0) {

            throw std::invalid_argument(
                "The chunk size is invalid"
            );
        }

        add_chunk(chunk_size);
    }


    // Destructor.
    Arena::~Arena() noexcept {

        destroy_to(0);
    }


    // Add a new chunk.
    Chunk& Arena::add_chunk(std::size_t minimum_capacity) {

        const std::size_t capacity =
            std::max(chunk_size_, minimum_capacity);

        chunks_.push_back(
            std::make_unique<Chunk>(capacity)
        );

        return *chunks_.back();
    }


    // Allocate raw memory.
    void* Arena::allocate(
        std::size_t size,
        std::size_t alignment
    ) {

        if (size == 0) {

            return nullptr;
        }

        // Try the current chunk first.
        if (void* ptr =
            chunks_[current_chunk_]->allocate(size, alignment)) {

            total_used_ += size;

            peak_used_ = std::max(
                peak_used_,
                total_used_
            );

            return ptr;
        }


        // Search already allocated future chunks.
        for (
            std::size_t i = current_chunk_ + 1;
            i < chunks_.size();
            ++i
        ) {

            if (void* ptr = chunks_[i]->allocate(size, alignment)) {

                current_chunk_ = i;

                total_used_ += size;

                peak_used_ = std::max(
                    peak_used_,
                    total_used_
                );

                return ptr;
            }
        }


        // Allocate a new chunk if necessary.
        const std::size_t extra = alignment - 1;

        if (size > std::numeric_limits<std::size_t>::max() - extra) {

            throw std::bad_alloc();
        }

        Chunk& chunk = add_chunk(size + extra);

        current_chunk_ = chunks_.size() - 1;

        void* ptr = chunk.allocate(size, alignment);

        if (!ptr) {

            throw std::bad_alloc();
        }

        total_used_ += size;

        peak_used_ = std::max(
            peak_used_,
            total_used_
        );

        return ptr;
    }


    // Destroy objects in reverse construction order.
    void Arena::destroy_to(std::size_t count) noexcept {

        while (destructors_.size() > count) {

            DestructorRecord record = destructors_.back();

            destructors_.pop_back();

            record.destroy(record.object);
        }
    }


    // Reset the entire arena.
    void Arena::reset() noexcept {

        // Destroy all registered objects first.
        destroy_to(0);

        // Reset every chunk.
        for (auto& chunk : chunks_) {

            chunk->reset();
        }

        current_chunk_ = 0;

        total_used_ = 0;

        // Invalidate previous checkpoints.
        ++generation_;

        if (generation_ == 0) {

            ++generation_;
        }

        active_marks_.clear();
    }


    // Create a checkpoint.
    ArenaMark Arena::mark() {

        ArenaMark checkpoint;

        checkpoint.owner = this;

        checkpoint.chunk_index = current_chunk_;

        checkpoint.offset = chunks_[current_chunk_]->used();

        checkpoint.total_used = total_used_;

        checkpoint.destructor_count = destructors_.size();

        checkpoint.generation = generation_;

        checkpoint.id = next_mark_id_++;

        if (next_mark_id_ == 0) {

            ++next_mark_id_;
        }

        active_marks_.push_back(checkpoint.id);

        return checkpoint;
    }


    // Restore a checkpoint.
    bool Arena::rewind(
        const ArenaMark& checkpoint
    ) noexcept {

        // Check arena ownership.
        if (checkpoint.owner != this) {

            return false;
        }

        // Check generation.
        if (checkpoint.generation != generation_) {

            return false;
        }

        // Check chunk index.
        if (checkpoint.chunk_index >= chunks_.size()) {

            return false;
        }

        // Check destructor position.
        if (checkpoint.destructor_count > destructors_.size()) {

            return false;
        }

        // Check that the checkpoint is still active.
        auto it = std::find(
            active_marks_.begin(),
            active_marks_.end(),
            checkpoint.id
        );

        if (it == active_marks_.end()) {

            return false;
        }

        // Check saved offset.
        if (
            checkpoint.offset >
            chunks_[checkpoint.chunk_index]->used()
        ) {

            return false;
        }

        // Destroy objects created after the checkpoint.
        destroy_to(checkpoint.destructor_count);

        // Restore memory position.
        if (
            !chunks_[checkpoint.chunk_index]->rewind(
                checkpoint.offset
            )
        ) {

            return false;
        }

        // Reset all chunks after the checkpoint.
        for (
            std::size_t i = checkpoint.chunk_index + 1;
            i < chunks_.size();
            ++i
        ) {

            chunks_[i]->reset();
        }

        // Restore arena state.
        current_chunk_ = checkpoint.chunk_index;

        total_used_ = checkpoint.total_used;

        // Invalidate newer checkpoints.
        active_marks_.erase(
            it + 1,
            active_marks_.end()
        );

        return true;
    }


    // Return requested bytes currently allocated.
    std::size_t Arena::used() const noexcept {

        return total_used_;
    }


    std::size_t Arena::bytes_used() const noexcept {

        return total_used_;
    }


    // Return total memory reserved by all chunks.
    std::size_t Arena::bytes_reserved() const noexcept {

        std::size_t total = 0;

        for (const auto& chunk : chunks_) {

            total += chunk->capacity();
        }

        return total;
    }

}
