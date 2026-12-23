#pragma once

#include <cstddef>
#include <utility>

template<typename T>
class SharedPtr {
    struct ControlBlock {
        std::size_t count = 1;
        T* ptr;

        explicit ControlBlock(T* p) : ptr(p) {}

        ~ControlBlock() {
            delete ptr;
        }
    };

    ControlBlock* block_ = nullptr;

public:
    SharedPtr() = default;

    explicit SharedPtr(T* ptr) {
        if (ptr) {
            try {
                block_ = new ControlBlock(ptr);
            } catch (...) {
                delete ptr;
                throw;
            }
        }
    }

    SharedPtr(const SharedPtr& other) noexcept : block_(other.block_) {
        if (block_)
            ++block_->count;
    }

    SharedPtr& operator=(const SharedPtr& other) noexcept {
        if (this != &other) {
            SharedPtr temp(other);
            swap(temp);
        }
        return *this;
    }

    SharedPtr(SharedPtr&& other) noexcept : block_(other.block_) {
        other.block_ = nullptr;
    }

    SharedPtr& operator=(SharedPtr&& other) noexcept {
        if (this != &other) {
            reset();
            block_ = other.block_;
            other.block_ = nullptr;
        }
        return *this;
    }

    ~SharedPtr() {
        reset();
    }

    T* get() const noexcept {
        return block_ ? block_->ptr : nullptr;
    }

    std::size_t use_count() const noexcept {
        return block_ ? block_->count : 0;
    }

    void reset() noexcept {
        if (block_) {
            if (--block_->count == 0)
                delete block_;
            block_ = nullptr;
        }
    }

    void swap(SharedPtr& other) noexcept {
        std::swap(block_, other.block_);
    }

    T& operator*() const {
        return *get();
    }

    T* operator->() const noexcept {
        return get();
    }

    explicit operator bool() const noexcept {
        return get() != nullptr;
    }
};
