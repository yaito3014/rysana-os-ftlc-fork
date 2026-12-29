#include <algorithm>
#include <array>
#include <optional>
#include <tuple>
#include <utility>
namespace n {
struct S {};
enum class E { a, b };
int calls = 0;
template<class T> void exchange(T& x, T& y) { ++calls; T t = x; x = y; y = t; }
void swap(S*& x, S*& y) { exchange(x, y); }
void swap(E& x, E& y) { exchange(x, y); }
}

template<class T> int check(T const x, T const y, bool ranges_finds) {
  auto calls = [](auto f) { n::calls = 0; f(); return n::calls; };
  T a[2]{x, y}, b[2]{y, x};
  if (calls([&] { std::swap(a, b); }) != 2 || a[0] != y || b[0] != x) return 1;
  if (calls([&] { std::swap_ranges(a, a + 2, b); }) != 2 || a[0] != x) return 2;
  if (calls([&] { std::reverse(a, a + 2); }) != 1 || a[0] != y) return 3;
  if (calls([&] { std::ranges::swap(a[0], a[1]); }) != ranges_finds || a[0] != x) return 4;
  if (calls([&] { std::ranges::swap(a, b); }) != 2 * ranges_finds || a[0] != y) return 5;
  std::pair<T, int> p{x, 1}, q{y, 2};
  if (calls([&] { std::swap(p, q); }) != 1 || p.first != y || p.second != 2) return 6;
  std::array<T, 2> c{x, y}, d{y, x};
  if (calls([&] { std::swap(c, d); }) != 2 || c[0] != y) return 7;
  std::tuple<T, T> t{x, y}, u{y, x};
  if (calls([&] { std::swap(t, u); }) != 2 || std::get<0>(t) != y) return 8;
  std::optional<T> o{x}, r{y};
  if (calls([&] { std::swap(o, r); }) != 1 || *o != y) return 9;
  return 0;
}

int main() {
  n::S s[2];
  int const pointers = check(&s[0], &s[1], false);
  return pointers ? pointers : check(n::E::a, n::E::b, true);
}
