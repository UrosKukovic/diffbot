#ifndef DIFFBOT_CORE__RING_BUFFER_HPP_
#define DIFFBOT_CORE__RING_BUFFER_HPP_

#include <cassert>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace diffbot_core {

template <typename T>
class RingBuffer {
public:
    explicit RingBuffer(std::size_t capacity);
    void push(const T& value);
    std::size_t capacity() const;
    std::size_t size() const;
    bool empty() const;
    const T& operator[](std::size_t index) const;
private:
    std::vector<T> storage_;
    std::size_t head_{}; // next slot to write, always in [0, capacity)
    std::size_t size_{};
};

template <typename T>
RingBuffer<T>::RingBuffer(std::size_t capacity)
    : storage_(capacity)
{
    if (capacity == 0) throw std::invalid_argument("Capacity must be greater than zero");
}

template <typename T>
void RingBuffer<T>::push(const T& value) {
    storage_[head_] = value;
    head_ = (head_ + 1) % capacity();

    if (size_ < capacity())
        ++size_;
}

template <typename T>
std::size_t RingBuffer<T>::capacity() const {
    return storage_.size();
}

template <typename T>
std::size_t RingBuffer<T>::size() const {
    return size_;
}

template <typename T>
bool RingBuffer<T>::empty() const {
    return size_ == 0;
}

template <typename T>
const T& RingBuffer<T>::operator[](std::size_t index) const {
    assert(index < size_ && "Index out of range");
    const std::size_t oldest = (head_ + capacity() - size_) % capacity();
    return storage_[(index + oldest) % capacity()];
}

} // namespace diffbot_core

#endif // DIFFBOT_CORE__RING_BUFFER_HPP_
