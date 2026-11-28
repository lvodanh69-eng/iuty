#pragma once
#include <cstddef>
#include <utility>
#include <array>

namespace iutyb {
  template<typename T>
  struct vector { // push-only vector
    private:
    T* data;
    std::size_t count;
    std::size_t capacity;

    void grow() {
      std::size_t newCapacity = capacity == 0 ? 4 : capacity * 2;
      T* newData = new T[newCapacity];
      for (std::size_t i = 0; i < count; i++) {
        newData[i] = std::move(data[i]);
      }
      delete[] data;
      data = newData;
      capacity = newCapacity;
    }
    void mayGrow() {
      if (count >= capacity) grow();
    }

    public:
    vector(): data(new T[4]), count(0), capacity(4) {}
    vector(const vector&) = delete;
    vector(vector&& temp) noexcept: data(temp.data), count(temp.count), capacity(temp.capacity) {
      temp.data = nullptr;
      temp.count = 0;
      temp.capacity = 0;
    }
    vector& operator=(const vector&) = delete;
    vector& operator=(vector&& temp) noexcept {
      if (this == &temp) return *this;
      delete[] data;
      data = temp.data;
      count = temp.count;
      capacity = temp.capacity;
      temp.data = nullptr;
      temp.count = 0;
      temp.capacity = 0;
      return *this;
    }
    ~vector() {
      delete[] data;
    }
    const T& operator[](const std::size_t index) const {
      return data[index];
    }

    void push(const T& value) {
      mayGrow();
      data[count++] = value;
    }
    void push(T&& value) {
      mayGrow();
      data[count++] = std::move(value);
    }

    std::size_t getCount() const {
      return count;
    }
    std::size_t getCapacity() const {
      return capacity;
    }
    bool is_empty() const {
      return count == 0;
    }
    bool is_full() const {
      return count >= capacity;
    }
    void clear() {
      count = 0;
    }
    void free() {
      delete[] data;
      data = nullptr;
      count = 0;
      capacity = 0;
    }
  };
}