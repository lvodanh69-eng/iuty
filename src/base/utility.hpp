#pragma once
#include "numeric.hpp"
#include <cstddef>

namespace iuty {
	template<typename T, std::size_t N>
	constexpr std::size_t length_of(const T(&)[N]) noexcept {
		return N;
	}
	
	template<typename T>
	struct typeref {
		using type = T;
	};
	template<typename T>
	struct typeref<T&> {
		using type = T;
	};
	template<typename T>
	struct typeref<T&&> {
		using type = T;
	};

	template<typename T>
	constexpr typename typeref<T>::type&& move(T&& type) {
		return static_cast<typename typeref<T&&>::type&&>(type);
	}
	
	uint64_t bit_ceil(uint64_t n) {
		if (n <= 1) return 1;
		--n;
		n |= n >> 1;
		n |= n >> 2;
		n |= n >> 4;
		n |= n >> 8;
		n |= n >> 16;
		n |= n >> 32;
		return n + 1;
	}
	
}