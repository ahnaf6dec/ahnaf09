#pragma once
#include <bits/stdc++.h>
using namespace std;

namespace __dbg {

// ============================================================================
// 1. Compile-Time Filename Extractor
// ============================================================================
consteval const char* file_name(const char* path) {
  const char* file = path;
  while (*path) {
        if (*path == '/' || *path == '\') file = path + 1;
        ++path;
  }
  return file;
}

// ============================================================================
// 2. C++20 Concepts for Automatic Type Dispatch
// ============================================================================
template <typename T>
concept StringLike = is_convertible_v<T, string_view>;

template <typename T>
concept Iterable = ranges::range<T> && !StringLike<T>;

template <typename T>
concept TupleLike =
    requires { tuple_size<remove_cvref_t<T>>::value; } && !Iterable<T>;

template <typename T>
concept CustomDebug = requires(const T& t) { t._debug(); };

template <typename T>
concept Arithmetic = is_arithmetic_v<T> && !same_as<remove_cvref_t<T>, bool> &&
                     !same_as<remove_cvref_t<T>, char>;

// ============================================================================
// 3. Core Type Printers (Forward Declarations)
// ============================================================================
void print(bool x);
void print(char x);
void print(const StringLike auto& x);
void print(const Arithmetic auto& x);
void print(__int128 x);
void print(unsigned __int128 x);
void print(nullptr_t);
template <typename T>
void print(T* ptr);
template <size_t N>
void print(const bitset<N>& x);
template <typename T>
void print(const optional<T>& x);
template <typename... Ts>
void print(const variant<Ts...>& x);
void print(const TupleLike auto& t);
template <typename T, typename C>
void print(stack<T, C> s);
template <typename T, typename C>
void print(queue<T, C> q);
template <typename T, typename C, typename Comp>
void print(priority_queue<T, C, Comp> pq);
void print(const Iterable auto& c);
void print(const CustomDebug auto& x);

// ============================================================================
// 4. Core Type Printer Definitions
// ============================================================================
inline void print(bool x) { cerr << (x ? "true" : "false"); }
inline void print(char x) { cerr << ''' << x << '''; }
void print(const StringLike auto& x) { cerr << '"' << x << '"'; }
void print(const Arithmetic auto& x) { cerr << x; }
inline void print(nullptr_t) { cerr << "nullptr"; }

template <typename T>
void print(T* ptr) {
  if (!ptr)
    cerr << "null";
  else
    cerr << ptr;
}

inline void print(__int128 x) {
  if (x == 0) {
    cerr << 0;
    return;
  }
  if (x < 0) {
    cerr << '-';
    x = -x;
  }
  string s;
  while (x > 0) {
    s += char('0' + (x % 10));
    x /= 10;
  }
  reverse(s.begin(), s.end());
  cerr << s;
}

inline void print(unsigned __int128 x) {
  if (x == 0) {
    cerr << 0;
    return;
  }
  string s;
  while (x > 0) {
    s += char('0' + (x % 10));
    x /= 10;
  }
  reverse(s.begin(), s.end());
  cerr << s;
}

template <size_t N>
void print(const bitset<N>& x) {
  cerr << x;
}

template <typename T>
void print(const optional<T>& x) {
  if (x) {
    cerr << "Some(";
    print(*x);
    cerr << ')';
  } else
    cerr << "None";
}

template <typename... Ts>
void print(const variant<Ts...>& x) {
  visit([](const auto& val) { print(val); }, x);
}

void print(const TupleLike auto& t) {
  cerr << '(';
  apply(
      [](const auto&... args) {
        size_t i = 0;
        ((cerr << (i++ ? ", " : ""), print(args)), ...);
      },
      t);
  cerr << ')';
}

template <typename T, typename C>
void print(stack<T, C> s) {
  vector<T> v;
  v.reserve(s.size());
  while (!s.empty()) {
    v.push_back(move(s.top()));
    s.pop();
  }
  reverse(v.begin(), v.end());
  print(v);
}

template <typename T, typename C>
void print(queue<T, C> q) {
  vector<T> v;
  v.reserve(q.size());
  while (!q.empty()) {
    v.push_back(move(q.front()));
    q.pop();
  }
  print(v);
}

template <typename T, typename C, typename Comp>
void print(priority_queue<T, C, Comp> pq) {
  vector<T> v;
  v.reserve(pq.size());
  while (!pq.empty()) {
    v.push_back(move(pq.top()));
    pq.pop();
  }
  print(v);
}

void print(const Iterable auto& c) {
  cerr << '[';
  bool first = true;
  for (const auto& item : c) {
    if (!first) cerr << ", ";
    first = false;
    print(item);
  }
  cerr << ']';
}

void print(const CustomDebug auto& x) { x._debug(); }

// ============================================================================
// 5. Variadic Argument Parser & Formatter
// ============================================================================
inline void format_args(string_view) {
  cerr << '
'; }

      template <typename T, typename... Rest>
      void format_args(string_view names, const T& first, const Rest&... rest) {
    int depth = 0;
    size_t split = 0;
    bool in_quote = false;
    char quote_char = 0;

    while (split < names.size()) {
      char c = names[split];
      if (in_quote) {
            if (c == quote_char && (split == 0 || names[split - 1] != '\')) in_quote = false;
      } else {
            if (c == '"' || c == ''') { in_quote = true; quote_char = c; }
            else if (c == '(' || c == '[' || c == '{' || c == '<') depth++;
            else if (c == ')' || c == ']' || c == '}' || c == '>') depth--;
            else if (c == ',' && depth == 0) break;
      }
      split++;
    }

    string_view var_name = names.substr(0, split);
    while (!var_name.empty() && var_name.front() == ' ')
      var_name.remove_prefix(1);
    while (!var_name.empty() && var_name.back() == ' ')
      var_name.remove_suffix(1);

    cerr << var_name << " = ";
    print(first);

    if constexpr (sizeof...(rest) > 0) {
      cerr << " | ";
      format_args(names.substr(split + 1), rest...);
    } else {
      cerr << '
';
    }
  }

  // ============================================================================
  // 6. Specialized Competitive Programming Helpers (2D Grids & Graphs)
  // ============================================================================
  template <Iterable Grid>
  void print_grid(const char* file, int line, string_view name, const Grid& g) {
    cerr << "[" << file << ":" << line << "] " << name
         << " (2D Grid):
            ";
        size_t r = 0;
    for (const auto& row : g) {
      cerr << "  row " << r++ << ": ";
      print(row);
      cerr << '
';
    }
  }

  template <Iterable Graph>
  void print_graph(const char* file, int line, string_view name,
                   const Graph& adj, int start_node = 0) {
    cerr << "[" << file << ":" << line << "] " << name
         << " (Adjacency List):
            ";
        for (size_t i = start_node; i < adj.size(); ++i) {
      cerr << "  " << i << " -> ";
      print(adj[i]);
      cerr << '
';
    }
  }

  // ============================================================================
  // 7. Scoped Execution Timer
  // ============================================================================
  struct Timer {
    const char* label;
    chrono::high_resolution_clock::time_point start;
    Timer(const char* lbl = "Total")
        : label(lbl), start(chrono::high_resolution_clock::now()) {}
    ~Timer() {
      auto end = chrono::high_resolution_clock::now();
      double ms = chrono::duration<double, milli>(end - start).count();
      cerr << "[Timer | " << label << ": " << fixed << setprecision(3) << ms
           << " ms]
              ";
    }
  };

}  // namespace __dbg

// ============================================================================
// 8. Public Macros
// ============================================================================
#define dbg(...)                                                          \
  do {                                                                    \
    cerr << "[" << __dbg::file_name(__FILE__) << ":" << __LINE__ << "] "; \
    __dbg::format_args(#__VA_ARGS__, __VA_ARGS__);                        \
  } while (0)

#define dbg_arr(arr, n)                                                  \
  do {                                                                   \
    cerr << "[" << __dbg::file_name(__FILE__) << ":" << __LINE__ << "] " \
         << #arr << "[0.." << (n) << ") = ";                             \
    __dbg::print(span(arr, n));                                          \
  cerr << '
'; } while (0)

#define dbg_grid(g) \
  __dbg::print_grid(__dbg::file_name(__FILE__), __LINE__, #g, g)
#define dbg_graph(...)                                                   \
  __dbg::print_graph(__dbg::file_name(__FILE__), __LINE__, #__VA_ARGS__, \
                     __VA_ARGS__)
#define dbg_time(...) __dbg::Timer __dbg_timer_##__LINE__(__VA_ARGS__)
