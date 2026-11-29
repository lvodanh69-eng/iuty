
#pragma once
#include <cstring>
#include <cstddef>
#include <utility>

namespace iutyb {
	struct StringView {
		private:
			const char* data;
			std::size_t length;

			void view(const char* input) {
				if (input == nullptr || input[0] == '\0') {
					data = nullptr;
					length = 0;
					return;
				}

				data = input;
				length = std::strlen(input);
			}

		public:
			StringView() noexcept:
				data(nullptr), length(0) {}

			StringView(const char* string):
				data(nullptr), length(0) {
				view(string);
			}

			StringView(const char* string, std::size_t count) noexcept:
				data(string), length(count) {
				if (data == nullptr) length = 0;
			}

			StringView(const StringView& other) noexcept:
				data(other.data), length(other.length) {}

			StringView(StringView&& other) noexcept:
				data(other.data), length(other.length) {
				other.data = nullptr;
				other.length = 0;
			}

			StringView& operator=(const char* string) {
				if (data == string) return *this;
				view(string);
				return *this;
			}

			StringView& operator=(const StringView& other) noexcept {
				if (this == &other) return *this;
				data = other.data;
				length = other.length;
				return *this;
			}

			StringView& operator=(StringView&& other) noexcept {
				if (this == &other) return *this;

				data = other.data;
				length = other.length;
				other.data = nullptr;
				other.length = 0;

				return *this;
			}

			bool operator==(const char* string) const {
				if (string == nullptr) string = "";

				std::size_t otherLength = std::strlen(string);
				if (length != otherLength) return false;

				return length == 0 ||
					std::memcmp(data, string, length) == 0;
			}

			bool operator==(const StringView& other) const {
				if (length != other.length) return false;

				return length == 0 ||
					std::memcmp(data, other.data, length) == 0;
			}

			bool operator==(const char byte) const {
				return length == 1 && data[0] == byte;
			}

			~StringView() = default;

			const char& operator[](const std::size_t index) const {
				return valueOf()[index];
			}

			const char* valueOf() const {
				return data == nullptr ? "" : data;
			}

			bool isEmpty() const { return length == 0; }
			std::size_t getLength() const { return length; }

			const char* begin() const { return valueOf(); }
			const char* end() const { return valueOf() + length; }

			StringView slice(std::size_t start, std::size_t end) const {
				if (start > end) {
					std::size_t temp = start;
					start = end;
					end = temp;
				}

				return StringView(data + start, end - start);
			}

			void clear() {
				data = nullptr;
				length = 0;
			}
	};

	struct StringOwned {
		private:
			char* data;
			std::size_t length;

			void copy(const char* input) {
				if (input == nullptr) {
					data = nullptr;
					length = 0;
					return;
				}

				std::size_t inputLength = std::strlen(input);
				data = new char[inputLength + 1];
				std::memcpy(data, input, inputLength + 1);
				length = inputLength;
			}

		public:
			StringOwned() noexcept:
				data(nullptr),
				length(0) {}

			StringOwned(const char* string):
				data(nullptr),
				length(0) {
				copy(string);
			}

			StringOwned(const StringOwned& other):
				data(nullptr),
				length(0) {
				copy(other.data);
			}

			StringOwned(StringOwned&& other) noexcept:
				data(other.data),
				length(other.length) {
				other.data = nullptr;
				other.length = 0;
			}

			StringOwned& operator=(const char* string) {
				if (data == string) return *this;

				StringOwned temp(string);
				*this = std::move(temp);

				return *this;
			}

			StringOwned& operator=(const StringOwned& other) {
				if (this == &other) return *this;

				StringOwned temp(other);
				*this = std::move(temp);

				return *this;
			}

			StringOwned& operator=(StringOwned&& other) noexcept {
				if (this == &other) return *this;

				free();
				length = other.length;
				data = other.data;
				other.length = 0;
				other.data = nullptr;

				return *this;
			}

			bool operator==(const char* string) const {
				if (string == nullptr) string = "";
				return std::strcmp(valueOf(), string) == 0;
			}

			bool operator==(const StringOwned& other) const {
				return *this == other.valueOf();
			}

			bool operator==(const char byte) const {
				return length == 1 && data[0] == byte;
			}

			~StringOwned() {
				delete[] data;
			}

			const char& operator[](const std::size_t index) const {
				return valueOf()[index];
			}

			const char* valueOf() const {
				return data == nullptr ? "" : data;
			}

			bool isEmpty() const {
				return data == nullptr || length == 0;
			}

			std::size_t getLength() const {
				return length;
			}

			const char* begin() const {
				return valueOf();
			}

			const char* end() const {
				return valueOf() + length;
			}

			void free() {
				if (data) delete[] data;

				data = nullptr;
				length = 0;
			}

			StringView slice(std::size_t start, std::size_t end) const {
				if (start > end) {
					std::size_t temp = start;
					start = end;
					end = temp;
				}

				return StringView(data + start, end - start);
			}
	};
}