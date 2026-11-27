#pragma once
#include "base/numeric.hpp"
#include "base/typed_area.hpp"
#include <cstddef>
#include <cstring>

namespace iuty {
	struct lexer_t {
		const char* _input;
		std::size_t _current;
		std::size_t _length;
		iuty::typed_area<std::size_t> _newlines(64);

		lexer_t(const char* input) {
			if (input == nullptr) input = "";
			_input = input;
			_current = 0;
			_length = std::strlen(input);
		}

		bool is_end() {
			return _input == nullptr || _current >= _length;
		}
		char current() {
			return is_end() ? '\0' : _input[_current];
		}
		void advance(std::size_t index = 1) {
			while (!is_end() && index--) {
				if (current() == '\n') _newlines.append(_current);
				++_current;
			}
		}
		char peek(std::size_t index = 1) {
			return _current + index >= _length ? '\0' : _input[_current];
		}
	};
}