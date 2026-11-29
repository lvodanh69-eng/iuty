
#pragma once
#include "vector.hpp"
#include "map.hpp"
#include <cstddef>
#include <utility>

namespace iutyb {
  template<typename T>
  struct Pool {
    private:
      Vector<T> data;
      Map<T, std::size_t> indices;

    public:
      Pool() = default;

      Pool(const Pool&) = delete;
      Pool& operator=(const Pool&) = delete;

      Pool(Pool&&) noexcept = default;
      Pool& operator=(Pool&&) noexcept = default;

      std::size_t intern(const T& value) {
        if (indices.contains(value)) {
          return indices.at(value);
        }

        std::size_t idx = data.getSize();

        data.push(value);
        indices.insert(value, idx);

        return idx;
      }

      std::size_t intern(T&& value) {
        if (indices.contains(value)) {
          return indices.at(value);
        }

        std::size_t idx = data.getSize();

        indices.insert(value, idx);
        data.push(std::move(value));

        return idx;
      }

      const T& operator[](std::size_t idx) const {
        return data[idx];
      }

      const T& at(std::size_t idx) const {
        if (idx >= data.getSize()) throw 1;
        return data[idx];
      }

      std::size_t size() const {
        return data.getSize();
      }

      bool empty() const {
        return data.isEmpty();
      }

      void clear() {
        data.clear();
        indices.clear();
      }
  };
}
