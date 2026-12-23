#pragma once

#include <memory>
#include <utility>

template<typename T, typename Deleter = std::default_delete<T>>
class UniquePtr {
    Deleter deleter_{};
    T* ptr_ = nullptr;

public:
    UniquePtr() = default;

    explicit UniquePtr(T* ptr) : deleter_(), ptr_(ptr) {}

    UniquePtr(T* ptr, Deleter deleter)
        : deleter_(std::move(deleter)), ptr_(ptr) {}

    ~UniquePtr() {
        reset();
    }

    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;

    UniquePtr(UniquePtr&& other) noexcept
        : deleter_(std::move(other.deleter_)), ptr_(other.release()) {}

    UniquePtr& operator=(UniquePtr&& other) noexcept {
        if (this != &other) {
            reset();
            deleter_ = std::move(other.deleter_);
            ptr_ = other.release();
        }
        return *this;
    }

    T* get() const noexcept {
        return ptr_;
    }

    T* release() noexcept {
        T* old = ptr_;
        ptr_ = nullptr;
        return old;
    }

    void reset(T* ptr = nullptr) noexcept {
        if (ptr_ != ptr) {
            T* old = ptr_;
            ptr_ = ptr;
            if (old)
                deleter_(old);
        }
    }

    void swap(UniquePtr& other) noexcept {
        using std::swap;
        swap(deleter_, other.deleter_);
        swap(ptr_, other.ptr_);
    }

    T& operator*() const {
        return *ptr_;
    }

    T* operator->() const noexcept {
        return ptr_;
    }

    explicit operator bool() const noexcept {
        return ptr_ != nullptr;
    }
};
