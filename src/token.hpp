#pragma once
#include "symdef.hpp"
#include "base/numeric.hpp"
#include "base/utility.hpp"
#include <cstddef>
#include <cstring>

namespace iuty {
	enum symbol_e: uint8_t {
		symbol_UNDEFINED,
		#define X(_0, entry, _1, _2, _3) symbol_##entry,
		SYMBOL_DEF
		#undef X
	};
	struct symbol_t {
		
		static constexpr uint8_t rassoc_pack = 0b10000000;
		static constexpr uint8_t priority_pack = 0b01111111;
		static constexpr uint8_t pack(uint8_t priority, bool rassoc) {
    	return (rassoc ? rassoc_pack : 0) | (priority & priority_pack);
		}
		
		const char* input;
		symbol_e value;
		uint8_t payload_bp;
		
		bool is_rassoc() const {
			return static_cast<bool>(payload_bp & rassoc_pack);
		}
		uint8_t priority() const {
			return payload_bp & priority_pack;
		}
	};
	
	constexpr symbol_t symbols[] = {
		{ nullptr, symbol_UNDEFINED, 0 },
		#define X(input, entry, type, rassoc, priority) { input, symbol_##entry, symbol_t::pack(priority, rassoc) },
		SYMBOL_DEF
		#undef X
	};
	constexpr std::size_t symbols_length = iuty::length_of(symbols);
	
	symbol_e symbol_find(const char* input) {
		if (input == nullptr) return symbol_UNDEFINED;
		for (std::size_t i = 1; i < symbols_length; i++) {
			const symbol_t& symbol = symbols[i];
			if (std::strcmp(input, symbol.input) == 0) return symbol.value;
		}
		return symbol_UNDEFINED;
	}
	const symbol_t& symbol_lookup(symbol_e symbol) {
		const std::size_t index = static_cast<std::size_t>(symbol);
		if (index < symbols_length) return symbols[index];
		return symbols[symbol_UNDEFINED];
	}

	enum token_e: uint8_t {
		token_symbol,
		token_string,
		token_number,
		token_identifier
	};
	struct token_t {
		static constexpr uint64_t pack(token_e kind, std::size_t from, std::size_t value) {
			return ((static_cast<uint64_t>(kind) & 0xF) << 60) |
      			 ((static_cast<uint64_t>(from) & 0x3FFFFFFF) << 30) |
             ( static_cast<uint64_t>(value) & 0x3FFFFFFF);
		}

		uint64_t packed;

		token_t(token_e kind, std::size_t from, std::size_t value) {
			packed = pack(kind, from, value);
		}
		token_e kind() {
			return static_cast<token_e>((packed >> 60) & 0xF);
		}
		std::size_t from() {
			return static_cast<std::size_t>((packed >> 30) & 0x3FFFFFFF);
		}
		std::size_t value() {
			return static_cast<std::size_t>(packed & 0x3FFFFFFF);
		}
	};
}