#pragma once
#include <cstring>
#include <cstddef>

namespace iutyb {
  struct StringOwned {
    private:
    char* data = nullptr;
    std::size_t length = 0;

    public:
    StringOwned() = default;
    StringOwned(const char* input) {
      if (!input) return;
      length = std::strlen(input);
      data = new char[length + 1];
      std::memcpy(data, input, length + 1);
    }
    ~StringOwned() {
      delete[] data;
      data = nullptr;
      length = 0;
    }
    StringOwned(const StringOwned&) = delete;
    StringOwned& operator=(const StringOwned&) = delete;
    StringOwned(StringOwned&& other) noexcept {
      data = other.data;
      length = other.length;
      other.data = nullptr;
      other.length = 0;
    }
    StringOwned& operator=(StringOwned&& other) noexcept {
      if (this != &other) {
        delete[] data;
        data = other.data;
        length = other.length;
        other.data = nullptr;
        other.length = 0;
      }
      return *this;
    }
    const char& operator[](std::size_t index) const {
      return data[index]; 
    }
    const char* valueOf() const {
      return data ? data : ""; 
    }
    bool isEmpty() const {
      return length == 0; 
    }
    bool getLength() const {
      return length;
    }
  };
}