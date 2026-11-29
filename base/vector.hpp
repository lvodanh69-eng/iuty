
#pragma once
#include <cstddef>
#include <utility>
#include <array>

namespace iutyb {
	template<typename T>
	struct Vector { // push-only Vector
		private:
			T* data;
			std::size_t length;
			std::size_t capacity;

			void grow() {
				std::size_t newCapacity =
					capacity == 0 ? 4 : capacity * 2;
				T* newData = new T[newCapacity];

				for (std::size_t i = 0; i < length; i++) {
					newData[i] = std::move(data[i]);
				}

				delete[] data;
				data = newData;
				capacity = newCapacity;
			}
			void mayGrow() {
				if (length >= capacity) grow();
			}

		public:
			Vector(): data(new T[4]), length(0), capacity(4) {}
			Vector(const Vector&) = delete;
			Vector(Vector&& other) noexcept: 
        data(other.data),
				length(other.length),
				capacity(other.capacity) {
				other.data = nullptr;
				other.length = 0;
				other.capacity = 0;
			}

			Vector& operator=(const Vector&) = delete;
			Vector& operator=(Vector&& other) noexcept {
				if (this == &other) return *this;

				delete[] data;
				data = other.data;
				length = other.length;
				capacity = other.capacity;

				other.data = nullptr;
				other.length = 0;
				other.capacity = 0;

				return *this;
			}

			~Vector() {
				delete[] data;
			}

			const T& operator[](const std::size_t index) const {
				return data[index];
			}

			void push(const T& value) {
				mayGrow();
				data[length++] = value;
			}
			void push(T&& value) {
				mayGrow();
				data[length++] = std::move(value);
			}

			std::size_t getLength() const {
				return length;
			}
			std::size_t getCapacity() const {
				return capacity;
			}

			bool isEmpty() const {
				return length == 0;
			}
			bool isFull() const {
				return length >= capacity;
			}

			void clear() {
				length = 0;
			}
	};
}
