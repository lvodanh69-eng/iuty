
#pragma once
#include <cstddef>
#include <cstdint>

namespace iutyi {
	enum class TokenKind : std::uint8_t {
		#define X(k) k,
		#include "token.def"
		#undef X
	};

	struct Token {
		TokenKind kind;
		std::size_t start;
		std::size_t value;
	};

	inline const char* tokenKindString(TokenKind input) {
		switch (input) {
			#define X(k) \
				case TokenKind::k: return #k;
			#include "token.def"
			#undef X
		}

		return "NONE";
	}
}
