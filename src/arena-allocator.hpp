#pragma once

#include <cstddef>
#include <cstdlib>
#include <memory>
#include <utility>


class ArenaAllocator {
public:
    explicit ArenaAllocator(size_t bytes)
        : m_size { bytes }
    {
        m_buffer = static_cast<std::byte*>(std::malloc(m_size));
        m_offset = m_buffer;

    }

    template <typename T> 
    T* allocate() {
        void* offset = m_offset;
        m_offset += sizeof(T);
        return static_cast<T*>(offset);

    }

    template <typename T, typename... Args>
    [[nodiscard]] T* emplace(Args&&... args)
    {
        const auto allocated_memory = allocate<T>();
        return new (allocated_memory) T { std::forward<Args>(args)... };
    }

    ~ArenaAllocator()
    {
        std::free(m_buffer);
    }
private:
    size_t m_size;
    std::byte* m_buffer;
    std::byte* m_offset;
};