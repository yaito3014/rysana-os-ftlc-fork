#include <type_traits>
#include <utility>
namespace a {
namespace b { struct base {}; }
struct w : b::base {};
void swap(w&, w&) {}
namespace b { void swap(w&, w&) {} }
struct one { friend void swap(one&, one&); };
void swap(one&, one&);
int calls = 0;
void swap(one&, one&) { ++calls; }
template<class T> struct box { T v; };
template<class T> void swap(box<T>&, box<T>&) { calls += 100; }
void swap(box<int>&, box<int>&) { ++calls; }
}
template<class T> concept swappable = requires(T& x) { swap(x, x); };
static_assert(!swappable<a::w> && !std::is_swappable_v<a::w>);
static_assert(swappable<a::one> && std::is_swappable_v<a::one>);
int main() {
  a::one x, y;
  swap(x, y);
  a::box<int> i{}, j{};
  using std::swap;
  swap(i, j);
  return a::calls == 2 ? 0 : 1;
}
