
#pragma once
#include <cstdint>
#include <cstring>

namespace iutyi {
	using SymbolPriority = std::uint8_t;

	enum class SymbolName: std::uint8_t {
		NONE,
		#define X(s, n, t, p, a) n,
		#include "symbol.def"
		#undef X
	};
	enum class SymbolType: std::uint8_t {
		NONE, Bin, Pre, Pos, Una,
		Bin_pre, Bin_pos, Bin_una, Deli,
	};
	enum class SymbolAssoc: std::uint8_t {
		NONE, Left, Right,
	};

	inline SymbolName symbolFind(const char* input) {
		if (input == nullptr)
			return SymbolName::NONE;

		#define X(s, n, t, p, a) \
			if (std::strcmp(input, s) == 0) \
				return SymbolName::n;
		#include "symbol.def"
		#undef X

		return SymbolName::NONE;
	}

	constexpr SymbolPriority symbolPriority(SymbolName input) {
		switch (input) {
			case SymbolName::NONE: return 0;
			#define X(s, n, t, p, a) \
				case SymbolName::n: return p;
			#include "symbol.def"
			#undef X
		}

		return 0;
	}
	constexpr SymbolType symbolType(SymbolName input) {
		switch (input) {
			case SymbolName::NONE: return SymbolType::NONE;
			#define X(s, n, t, p, a) \
				case SymbolName::n: return SymbolType::t;
			#include "symbol.def"
			#undef X
		}

		return SymbolType::NONE;
	}
	constexpr SymbolAssoc symbolAssoc(SymbolName input) {
		switch (input) {
			case SymbolName::NONE: return SymbolAssoc::NONE;

			#define X(s, n, t, p, a) \
				case SymbolName::n: return SymbolAssoc::a;
			#include "symbol.def"
			#undef X
		}

		return SymbolAssoc::NONE;
	}

	constexpr const char* symbolNameString(SymbolName input) {
		switch (input) {
			case SymbolName::NONE: return "NONE";

			#define X(s, n, t, p, a) \
				case SymbolName::n: return #n;
			#include "symbol.def"
			#undef X
		}

		return "NONE";
	}
	constexpr const char* symbolTypeString(SymbolName input) {
		switch (input) {
			case SymbolName::NONE: return "NONE";

			#define X(s, n, t, p, a) \
				case SymbolName::n: return #t;
			#include "symbol.def"
			#undef X
		}

		return "NONE";
	}
	constexpr const char* symbolAssocString(SymbolName input) {
		switch (input) {
			case SymbolName::NONE: return "NONE";

			#define X(s, n, t, p, a) \
				case SymbolName::n: return #a;
			#include "symbol.def"
			#undef X
		}

		return "NONE";
	}
}
