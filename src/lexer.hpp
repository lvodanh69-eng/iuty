#pragma once
#include "../base/array.hpp"
#include "../base/string.hpp"
#include "symbol.hpp"
#include "token.hpp"
#include <cstddef>
#include <cstring>
#include <utility>

namespace iutyi {

struct Lexer {
private:
    iutyb::StringOwned source;
    std::size_t current;
    std::size_t length;
    iutyb::vector<iutyi::Token> tokens;

public:
    explicit Lexer(iutyb::StringOwned input): source(std::move(input)), current(0), length(source.getLength()) {}
    explicit Lexer(const char* input): Lexer(iutyb::StringOwned(input)) {}
    Lexer(const Lexer&) = delete;
    Lexer& operator=(const Lexer&) = delete;
    Lexer(Lexer&& other) noexcept: source(std::move(other.source)), current(other.current), length(other.length), tokens(std::move(other.tokens)) {
      other.current = 0;
      other.length = 0;
    }
    Lexer& operator=(Lexer&& other) noexcept {
      if (this != &other) {
        source = std::move(other.source);
        current = other.current;
        length = other.length;
        tokens = std::move(other.tokens);
        other.current = 0;
        other.length = 0;
      }
      return *this;
    }
  };
}