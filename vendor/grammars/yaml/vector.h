// Stands in for std::vector in scanner.cc: a stack no deeper than YAML nesting can be saved.
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
template <typename T> struct vector {
  T at[2048];
  int n;
  typedef T *iterator;
  struct reverse_iterator {
    T *p;
    T &operator*() const { return p[-1]; }
    reverse_iterator &operator++() { --p; return *this; }
    reverse_iterator operator++(int) { reverse_iterator old = *this; --p; return old; }
    bool operator!=(const reverse_iterator &o) const { return p != o.p; }
    bool operator==(const reverse_iterator &o) const { return p == o.p; }
  };
  iterator begin() { return at; }
  iterator end() { return at + n; }
  reverse_iterator rbegin() { return reverse_iterator{at + n}; }
  reverse_iterator rend() { return reverse_iterator{at}; }
  size_t size() const { return (size_t)n; }
  T &back() { return at[n - 1]; }
  void clear() { n = 0; }
  void push_back(T x) { if (n < 2048) at[n++] = x; }
  void pop_back() { if (n > 0) n--; }
};
