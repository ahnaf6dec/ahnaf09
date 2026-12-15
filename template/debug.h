
#ifndef DEBUG_H
#define DEBUG_H

#include <bits/stdc++.h>
using namespace std;

#ifdef OFFLINE

// ==========================================
// 1. Filename Helper
// ==========================================

#define FILE_NAME_ONLY \
  (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__)

// ==========================================
// 2. Primitive Data Types
// ==========================================

void __print(int x) { cerr << x; }
void __print(long x) { cerr << x; }
void __print(long long x) { cerr << x; }

void __print(unsigned x) { cerr << x; }
void __print(unsigned long x) { cerr << x; }
void __print(unsigned long long x) { cerr << x; }

void __print(float x) { cerr << x; }
void __print(double x) { cerr << x; }
void __print(long double x) { cerr << x; }

void __print(char x) { cerr << '\'' << x << '\''; }
void __print(const char* x) { cerr << '"' << x << '"'; }
void __print(const string& x) { cerr << '"' << x << '"'; }

void __print(bool x) { cerr << (x ? "true" : "false"); }

// ==========================================
// 3. Pair
// ==========================================

template <typename T, typename U>
void __print(const pair<T, U>& p) {
  cerr << "{ ";
  __print(p.first);
  cerr << ", ";
  __print(p.second);
  cerr << " }";
}

// ==========================================
// 4. Tuple
// ==========================================

template <typename Tuple, size_t... I>
void __print_tuple(const Tuple& t, index_sequence<I...>) {
  cerr << "{ ";

  size_t n = 0;

  ((cerr << (n++ ? ", " : ""), __print(get<I>(t))), ...);

  cerr << " }";
}

template <typename... T>
void __print(const tuple<T...>& t) {
  __print_tuple(t, index_sequence_for<T...>{});
}

// ==========================================
// 5. STL Containers
// ==========================================

template <typename T>
void __print(const T& x)
  requires requires {
    x.begin();
    x.end();
  }
{
  cerr << "{ ";

  bool first = true;

  for (const auto& v : x) {
    if (!first) cerr << ", ";

    first = false;
    __print(v);
  }

  cerr << " }";
}

// ==========================================
// 6. Stack
// ==========================================

template <typename T, typename Container>
void __print(stack<T, Container> s) {
  cerr << "{ ";

  bool first = true;

  while (!s.empty()) {
    if (!first) cerr << ", ";

    first = false;
    __print(s.top());

    s.pop();
  }

  cerr << " }";
}

// ==========================================
// 7. Queue
// ==========================================

template <typename T, typename Container>
void __print(queue<T, Container> q) {
  cerr << "{ ";

  bool first = true;

  while (!q.empty()) {
    if (!first) cerr << ", ";

    first = false;
    __print(q.front());

    q.pop();
  }

  cerr << " }";
}

// ==========================================
// 8. Priority Queue
// ==========================================

template <typename T, typename Container, typename Compare>
void __print(priority_queue<T, Container, Compare> q) {
  cerr << "{ ";

  bool first = true;

  while (!q.empty()) {
    if (!first) cerr << ", ";

    first = false;
    __print(q.top());

    q.pop();
  }

  cerr << " }";
}

// ==========================================
// 9. Bitset
// ==========================================

template <size_t N>
void __print(const bitset<N>& b) {
  cerr << b;
}

// ==========================================
// 10. Multiple Variables
// ==========================================

void _print() { cerr << '\n'; }

template <typename T, typename... V>
void _print(const T& t, const V&... v) {
  __print(t);

  if constexpr (sizeof...(v)) {
    cerr << ", ";
  }

  _print(v...);
}

// ==========================================
// 11. Debug Macro
// ==========================================

#define debug(...)                                                           \
  do {                                                                       \
    cerr << "[" << FILE_NAME_ONLY << ":" << __LINE__ << "] " << #__VA_ARGS__ \
         << " = ";                                                           \
    _print(__VA_ARGS__);                                                     \
  } while (0)

#else

#define debug(...)

#endif

#endif
