#pragma once
#include <cstddef>
#include <cstdint>

#define TOKENS \
X(EOF) \
X(Symbol) \
X(Identifier) \
X(Number) \
X(String)

namespace iutyi {
	enum class TokenKind: std::uint8_t {
		#define X(k) k,
		TOKENS
		#undef X
	};
	struct Token {
		std::size_t start;
		std::size_t payload;
		TokenKind kind;
	};

	const char* tokenKindString(TokenKind input) {
		switch (input) {
			#define X(k) case TokenKind::k: return #k;
			TOKENS
			#undef X
		}
		return "NONE";
	}
	
} // namespace iutyi

#undef TOKENS