#ifndef DIFFBOT_CORE__RING_BUFFER_HPP_
#define DIFFBOT_CORE__RING_BUFFER_HPP_

#include <cassert>
#include <cstddef>
#include <vector>

namespace diffbot_core {

template <typename T>
class RingBuffer {
public:
    explicit RingBuffer(std::size_t capacity);

    void push(const T& value);
private:
    std::vector<T> storage_;
    std::size_t head_{};
    std::size_t size_{};
};

template <typename T>
RingBuffer<T>::RingBuffer(std::size_t capacity)
    : storage_{capacity}
{
    assert(capacity > 0 && "Capacity must be greater than zero");
}

} // namespace diffbot_core

#endif // DIFFBOT_CORE__RING_BUFFER_HPP_
