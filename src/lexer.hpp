
#pragma once
#include "../base/vector.hpp"
#include "../base/pool.hpp"
#include "token.hpp"
#include <cstddef>
#include <cstring>
#include <utility>

namespace iutyi {
  struct Lexer {
    private:
      const char* source;
      std::size_t current;
      std::size_t length;
      Pool<std::size_t, const char*> pool;
      Vector<std::size_t> newlines;
      Vector<Token> tokens;
    
    public:
      Lexer() = delete;
      Lexer(const char* source) noexcept:
        source(source),
        current(0),
        length(std::strlen(source)) {}
      Lexer(const Lexer& other) noexcept:
        source(other.source),
        current(other.current),
        length(other.length) {}
      Lexer& operator=(const Lexer& other) = default;

      void advance(std::size_t index = 1) {
        while (!isEnd() && index) {
          if (peek(0) == '\n')
            newlines.push(current);
          ++current;
          --index;
        }
      }
      char peek(const std::size_t input = 0) const {
        const std::size_t index = current + input;
        if (index >= length) return '\0';
        return source[index];
      }
      void addToken(TokenKind kind, std::size_t start, std::size_t value) {
        Pool.intern({kind, start, value});
      }
  };
}