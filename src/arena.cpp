

#include "arena.hpp"

#include <algorithm>
#include <stdexcept>
#include <new>

namespace Arx {

    Arena::Arena(std::size_t chunk_size)
        : chunk_size_(chunk_size) {

        if (chunk_size == 0) {
            throw std::invalid_argument("the chunk size is invalid");
        }

        add_chunk(chunk_size);
    }

    Chunk& Arena::add_chunk(std::size_t minimum_capacity) {

        const std::size_t capacity =
            std::max(chunk_size_, minimum_capacity);

        chunks_.push_back(std::make_unique<Chunk>(capacity));

        return *chunks_.back();
    }

    void* Arena::allocate(
        std::size_t size,
        std::size_t alignment
    ) {

        if (size == 0) {
            return nullptr;
        }

        if (void* ptr =
                chunks_[current_chunk_]->allocate(size, alignment)) {

            total_used_ += size;
            peak_used_ = std::max(peak_used_, total_used_);

            return ptr;
        }

        for (std::size_t i = current_chunk_ + 1;
             i < chunks_.size(); i++) {

            if (void* ptr = chunks_[i]->allocate(size, alignment)) {

                current_chunk_ = i;
                total_used_ += size;
                peak_used_ = std::max(peak_used_, total_used_);

                return ptr;
            }
        }

        if (size > static_cast<std::size_t>(-1) - alignment) {
            throw std::bad_alloc();
        }

        Chunk& chunk = add_chunk(size + alignment);

        current_chunk_ = chunks_.size() - 1;

        void* ptr = chunk.allocate(size, alignment);

        if (!ptr) {
            throw std::bad_alloc();
        }

        total_used_ += size;
        peak_used_ = std::max(peak_used_, total_used_);

        return ptr;
    }

    void Arena::reset() noexcept {

        for (auto& chunk : chunks_) {
            chunk->reset();
        }

        current_chunk_ = 0;
        total_used_ = 0;

        // Invalidate previous checkpoints.
        ++generation_;
        active_marks_.clear();
    }

    std::size_t Arena::bytes_used() const noexcept {
        return total_used_;
    }

    std::size_t Arena::bytes_reserved() const noexcept {

        std::size_t total = 0;

        for (const auto& chunk : chunks_) {
            total += chunk->capacity();
        }

        return total;
    }

    // Alias for bytes_used()
    std::size_t Arena::used() const noexcept {
        return total_used_;
    }

    // Save the current allocation position.
    ArenaMark Arena::mark() {

        ArenaMark checkpoint;

        checkpoint.owner = this;
        checkpoint.chunk_index = current_chunk_;
        checkpoint.offset = chunks_[current_chunk_]->used();
        checkpoint.total_used = total_used_;

        checkpoint.generation = generation_;

        if (next_mark_id_ == 0) {
            ++next_mark_id_;
        }

        checkpoint.id = next_mark_id_++;

        active_marks_.push_back(checkpoint.id);

        return checkpoint;
    }

    // Restore a previously saved allocation position.
    bool Arena::rewind(
        const ArenaMark& checkpoint
    ) noexcept {

        // Check whether this checkpoint belongs to this arena.
        if (checkpoint.owner != this) {
            return false;
        }

        // Check whether reset() invalidated it.
        if (checkpoint.generation != generation_) {
            return false;
        }

        // Check whether the checkpoint is still active.
        auto it = std::find(
            active_marks_.begin(),
            active_marks_.end(),
            checkpoint.id
        );

        if (it == active_marks_.end()) {
            return false;
        }

        // Validate the saved chunk position.
        if (checkpoint.chunk_index >= chunks_.size()) {
            return false;
        }

        if (checkpoint.offset > chunks_[checkpoint.chunk_index]->capacity()) {
            return false;
        }

        // Restore the saved chunk offset.
        if (!chunks_[checkpoint.chunk_index]->rewind(checkpoint.offset)) {
            return false;
        }

        // Release all chunks created/used after the checkpoint.
        for (std::size_t i = checkpoint.chunk_index + 1;
             i < chunks_.size(); i++) {

            chunks_[i]->reset();
        }

        current_chunk_ = checkpoint.chunk_index;

        total_used_ = checkpoint.total_used;

        // Invalidate checkpoints newer than this one.
        active_marks_.erase(it + 1, active_marks_.end());

        return true;
    }

}
