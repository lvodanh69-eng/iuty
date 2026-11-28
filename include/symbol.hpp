#pragma once
#include <cstdint>
#include <cstring>

#define SYMBOLS \
X("as"      , As            , Bin    , 64, Right) \
X("move"    , Move          , Bin    , 64, Right) \
X("copy"    , Copy          , Bin    , 64, Right) \
X("**"      , Pow           , Bin    , 60, Right) \
X("*"       , Mul           , Bin    , 56, Left) \
X("/"       , Div           , Bin    , 56, Left) \
X("%"       , Mod           , Bin    , 56, Left) \
X("+"       , Plus          , Bin_pre, 52, Left) \
X("-"       , Minus         , Bin_pre, 52, Left) \
X(">>"      , Rshift        , Bin    , 48, Left) \
X("<<"      , Lshift        , Bin    , 48, Left) \
X("&"       , Band          , Bin    , 44, Left) \
X("|"       , Bor           , Bin    , 44, Left) \
X("^"       , Bxor          , Bin    , 44, Left) \
X(">"       , Larger        , Bin    , 40, Left) \
X("<"       , Smaller       , Bin    , 40, Left) \
X(">="      , Larger_equal  , Bin    , 40, Left) \
X("<="      , Smaller_equal , Bin    , 40, Left) \
X("in"      , Contain       , Bin    , 40, Left) \
X("=="      , Equal         , Bin    , 36, Left) \
X("!="      , Not_equal     , Bin    , 36, Left) \
X("||"      , Or            , Bin    , 32, Left) \
X("&&"      , And           , Bin    , 30, Left) \
X("while"   , While         , Deli   , 0 , NONE) \
X("continue", Continue      , Deli   , 0 , NONE) \
X("break"   , Break         , Deli   , 0 , NONE) \
X("if"      , If            , Deli   , 0 , NONE) \
X("else"    , Else          , Deli   , 0 , NONE) \
X("mut"     , Mut           , Deli   , 0 , NONE) \
X("const"   , Const         , Deli   , 0 , NONE) \
X("true"    , True          , Deli   , 0 , NONE) \
X("false"   , False         , Deli   , 0 , NONE) \
X("global"  , Global        , Deli   , 0 , NONE) \
X("("       , Lparen        , Deli   , 0 , NONE) \
X(")"       , Rparen        , Deli   , 0 , NONE) \
X(","       , Comma         , Deli   , 0 , NONE) \
X("."       , Dot           , Deli   , 0 , NONE) \
X(":"       , Colon         , Deli   , 0 , NONE) \
X("::"      , Scope         , Deli   , 0 , NONE) \
X("?"       , Question      , Deli   , 0 , NONE)

namespace iutyi {
	const char* symbolNONE = "NONE";
	
	using SymbolPriority = std::uint8_t;
	enum class SymbolName: std::uint8_t {
		NONE,
		#define X(s, n, t, p, a) n,
		SYMBOLS
		#undef X
	};
	enum class SymbolType: std::uint8_t {
		NONE,
		Bin,
		Pre,
		Pos,
		Una,
		Bin_pre,
		Bin_pos,
		Bin_una,
		Deli,
	};
	enum class SymbolAssoc: std::uint8_t {
		NONE,
		Left,
		Right,
	};
	
	SymbolName symbolFind(const char* input) {
		if (input == nullptr) return SymbolName::NONE;

		#define X(s, n, t, p, a) if (std::strcmp(input, s) == 0) return SymbolName::n;
		SYMBOLS
		#undef X
		
		return SymbolName::NONE;
	}
	SymbolPriority symbolPriority(SymbolName input) {
		switch (input) {
			case SymbolName::NONE: return 0;
			#define X(s, n, t, p, a) case SymbolName::n: return p;
			SYMBOLS
			#undef X
		}
		return 0;
	}
	SymbolType symbolType(SymbolName input) {
		switch (input) {
			case SymbolName::NONE: return SymbolType::NONE;
			#define X(s, n, t, p, a) case SymbolName::n: return SymbolType::t;
			SYMBOLS
			#undef X
		}
		return SymbolType::NONE;
	}
	SymbolAssoc symbolAssoc(SymbolName input) {
		switch (input) {
			case SymbolName::NONE: return SymbolAssoc::NONE;
			#define X(s, n, t, p, a) case SymbolName::n: return SymbolAssoc::a;
			SYMBOLS
			#undef X
		}
		return SymbolAssoc::NONE;
	}
	

	const char* symbolNameString(SymbolName input) {
		switch (input) {
			case SymbolName::NONE: return symbolNONE;
			#define X(s, n, t, p, a) case SymbolName::n: return #n;
			SYMBOLS
			#undef X
		}
		return symbolNONE;
	}
	const char* symbolTypeString(SymbolName input) {
		switch (input) {
			case SymbolName::NONE: return symbolNONE;
			#define X(s, n, t, p, a) case SymbolName::n: return #t;
			SYMBOLS
			#undef X
		}
		return symbolNONE;
	}
	const char* symbolAssocString(SymbolName input) {
		switch (input) {
			case SymbolName::NONE: return symbolNONE;
			#define X(s, n, t, p, a) case SymbolName::n: return #a;
			SYMBOLS
			#undef X
		}
		return symbolNONE;
	}
} // namespace iutyi