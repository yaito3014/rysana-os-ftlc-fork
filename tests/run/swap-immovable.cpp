#include <type_traits>
#include <utility>
struct B { int id; };
int calls = 0;
void swap(B& a, B& b) { ++calls; int t = a.id; a.id = b.id; b.id = t; }
struct D : B {
  explicit D(int i) : B{i} {}
  D(D&&) = delete;
};
namespace n {
template<class T> struct Box {
  T v;
  explicit Box(T t) : v(t) {}
  Box(Box&&) = delete;
};
template<class T> void swap(Box<T>& a, Box<T>& b) { ++calls; std::swap(a.v, b.v); }
struct Any {
  Any() = default;
  Any(Any&&) = delete;
};
template<class T> void swap(T&, T&) { calls += 10; }
}
struct M : B { int extra; };
namespace trait {
using std::swap;
template<class T> auto test(int) -> decltype(swap(std::declval<T&>(), std::declval<T&>()), std::true_type{});
template<class T> std::false_type test(...);
}
struct X { X(X&&) = delete; };
static_assert(decltype(trait::test<D>(0))::value && std::is_swappable_v<D>);
static_assert(!decltype(trait::test<X>(0))::value);
int main() {
  D a(1), b(2);
  using std::swap;
  swap(a, b);
  if (a.id != 2 || calls != 1) return 1;
  n::Box<int> x(1), y(2);
  swap(x, y);
  if (x.v != 2 || calls != 2) return 3;
  n::Any p, q;
  swap(p, q);
  if (calls != 12) return 4;
  M m{{1}, 10}, k{{2}, 20};
  swap(m, k);
  return m.id == 2 && m.extra == 20 && calls == 12 ? 0 : 2;
}
