#include "utility.hpp"
#include <cstddef>
  
namespace iuty {
  template <typename T, std::size_t N> struct chunk {
  private:
    T *_data;
    chunk *_next;
    std::size_t _count;
  
  public:
    static void collect(chunk *head) {
      chunk *current = head;
      while (current != nullptr) {
        chunk *temp = current->_next;
        delete current;
        current = temp;
      }
    }
  
    chunk() : _data(new T[N]), _next(nullptr), _count(0) {}
    chunk(const chunk &) = delete;
    chunk(chunk &&other) noexcept
        : _data(other._data), _next(other._next), _count(other._count) {
      other._data = nullptr;
      other._next = nullptr;
      other._count = 0;
    }
    chunk &operator=(const chunk &other) = delete;
    ~chunk() { delete[] _data; }
  
    const T &operator[](std::size_t index) const { return _data[index]; }
    T *begin() { return _data; }
    T *end() { return _data + _count; }
    std::size_t size() const { return _count; }
    std::size_t capacity() const { return N; }
    bool is_full() const { return _count >= N; }
    bool is_empty() const { return _count == 0; }
    bool push(const T &value) {
      if (is_full())
        return false;
      _data[_count++] = value;
      return true;
    }
    bool push(T &&value) {
      if (is_full())
        return false;
      _data[_count++] = move(value);
      return true;
    }
    chunk *linked() {
      _next = new chunk();
      return _next;
    }
    chunk *next() { return _next; }
  };
  
  template <typename T, std::size_t N> struct area {
  private:
    chunk<T, N> *_head;
    chunk<T, N> *_last;
    std::size_t _count;
    mutable chunk<T, N> *_cache_chunk = nullptr;
    mutable std::size_t _cache_base = 0;
  
    void _grow() { _last = _last->linked(); }
    chunk<T, N> *_locate(std::size_t input) const {
      if (_cache_chunk == nullptr) {
        _cache_chunk = _head;
        _cache_base = 0;
      }
  
      if (input >= _cache_base && input < _cache_base + N) {
        return _cache_chunk;
      }
  
      if (input == _cache_base + N && _cache_chunk->next() != nullptr) {
        _cache_chunk = _cache_chunk->next();
        _cache_base += N;
        return _cache_chunk;
      }
  
      chunk<T, N> *c = _head;
      std::size_t base = 0;
  
      if (input > _cache_base) {
        c = _cache_chunk;
        base = _cache_base;
      }
  
      while (input >= base + N && c != nullptr) {
        c = c->next();
        base += N;
      }
  
      _cache_chunk = c;
      _cache_base = base;
      return c;
    }
  
  public:
    area() : _head(new chunk<T, N>()), _last(_head), _count(0) {
      _cache_chunk = _head;
      _cache_base = 0;
    }
    area(const area &) = delete;
    area(area &&other) noexcept
        : _head(other._head), _last(other._last), _count(other._count),
          _cache_chunk(other._cache_chunk), _cache_base(other._cache_base) {
      other._head = nullptr;
      other._last = nullptr;
      other._count = 0;
      other._cache_chunk = nullptr;
      other._cache_base = 0;
    }
    area &operator=(const area &) = delete;
    ~area() {
      chunk<T, N>::collect(_head);
      _head = nullptr;
      _last = nullptr;
      _cache_chunk = nullptr;
    }
  
    const T &operator[](std::size_t input) const {
      chunk<T, N> *c = _locate(input);
      return (*c)[input - _cache_base];
    }
    void push(const T &value) {
      if (_last->is_full()) _grow();
      _last->push(value);
      ++_count;
    }
    void push(T &&value) {
      if (_last->is_full()) _grow();
      _last->push(move(value));
      ++_count;
    }
  
    std::size_t size() const { return _count; }
    std::size_t capacity_per_chunks() const { return N; }
  };
}