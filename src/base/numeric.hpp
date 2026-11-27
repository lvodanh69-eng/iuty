#pragma once
#include "numdef.hpp"

namespace iuty {
	#define X(alias, underlying, _0) \
		using alias = underlying;
	
	NUMERIC_DEF
	#undef X
	
	#define X(_0, underlying, size) \
		static_assert(sizeof(underlying) == size, "sizeof " #underlying " must be " #size " byte (or bytes)");
	NUMERIC_DEF
	#undef X
}

