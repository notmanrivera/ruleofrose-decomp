// As much of a std::vector as is needed here, of plain numbers that are not cleared before they are written.
// A vector with an allocator of ours for that copies them one at a time: it asks the allocator for each.
#ifndef ROR_RAW_H
#define ROR_RAW_H

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <new>
#include <type_traits>
#include <utility>

namespace ror {

template <class T> class Raw {
    static_assert(std::is_trivially_copyable<T>::value, "they are moved as they lie");

public:
    Raw() {}
    Raw(Raw &&o) noexcept { swap(o); }
    Raw &operator=(Raw &&o) noexcept
    {
        Raw(std::move(o)).swap(*this);
        return *this;
    }
    ~Raw() { free(m_data); }
    void swap(Raw &o)
    {
        std::swap(m_data, o.m_data);
        std::swap(m_size, o.m_size);
        std::swap(m_room, o.m_room);
    }
    T *data() { return m_data; }
    const T *data() const { return m_data; }
    T &operator[](size_t k) { return m_data[k]; }
    const T &operator[](size_t k) const { return m_data[k]; }
    const T *begin() const { return m_data; }
    const T *end() const { return m_data + m_size; }
    size_t size() const { return m_size; }
    size_t capacity() const { return m_room; }
    bool empty() const { return !m_size; }
    void clear() { m_size = 0; }
    void resize(size_t n)
    {
        if (n > m_room)
            grow(n);
        m_size = n;
    }
    // Not one of its own, nor any of them.
    void push_back(const T &one)
    {
        resize(m_size + 1);
        m_data[m_size - 1] = one;
    }
    void append(const void *from, size_t many)
    {
        const size_t at = m_size;
        resize(at + many);
        if (many)
            memcpy(m_data + at, from, sizeof(T) * many);
    }
    void assign(const void *from, size_t many)
    {
        clear();
        append(from, many);
    }

private:
    void grow(size_t n)
    {
        n = std::max(n, 2 * m_room);
        if (!m_size) {                      // nothing to take along
            free(m_data);
            m_data = nullptr;
            m_room = 0;
        }
        void *const more = realloc(m_data, sizeof(T) * n);
        if (!more)
            throw std::bad_alloc();
        m_data = (T *)more;
        m_room = n;
    }
    T *m_data = nullptr;
    size_t m_size = 0, m_room = 0;
};

}  // namespace ror

#endif
