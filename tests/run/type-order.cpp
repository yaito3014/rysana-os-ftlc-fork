// std: c++26
#include <compare>
#include <type_traits>

#if __cpp_lib_type_order < 202506L
#error "__cpp_lib_type_order"
#endif

template<class T> struct box {};
template<auto V> struct value {};
template<class E> struct uninstantiable : box<typename E::type> {};
struct incomplete;
enum class color { red };
namespace a { struct S {}; }
namespace b { struct S {}; }
namespace { struct S {}; }

inline auto f() { struct L {}; return L{}; }
inline auto g() { struct L {}; return L{}; }
inline auto h(int) { struct L {}; return L{}; }
inline auto h(long) { struct L {}; return L{}; }
template<class T> auto k() { struct L {}; return L{}; }
auto const l1 = [] {};
auto const l2 = [] {};

template<class T, class U> constexpr bool consistent() {
  constexpr std::strong_ordering o = std::type_order_v<T, U>;
  using order = std::type_order<T, U>;
  return (o == 0) == std::is_same_v<T, U> && (o < 0) == (std::type_order_v<U, T> > 0) && order::value == o
      && std::strong_ordering(order{}) == o && order{}() == o;
}
template<class... Ts> struct list {
  template<class T> static constexpr bool with_all = (consistent<T, Ts>() && ...);
  template<class T> static constexpr int rank = (0 + ... + (std::type_order_v<Ts, T> < 0));
  static constexpr bool pairs = (with_all<Ts> && ...);
  // The ranks of n distinct types are 0 to n - 1 only if the order is transitive.
  static constexpr bool total = (0ull | ... | (1ull << rank<Ts>)) == (1ull << sizeof...(Ts)) - 1;
};
using all = list<
    void, bool, char, signed char, unsigned char, char8_t, wchar_t, int, long, long long, unsigned, float, double,
    long double, decltype(nullptr), int const, int volatile, int&, int const&, int&&, int*, int const*, int* const,
    int[], int[2], int[3],
    void(), void(int), void(int) const, void() noexcept,
    int incomplete::*, void (incomplete::*)(), void (incomplete::*)() const,
    incomplete, color, S, a::S, b::S,
    box<int>, box<long>, box<box<int>>, value<1>, value<2>, value<1u>, uninstantiable<int>,
    decltype(f()), decltype(g()), decltype(h(1)), decltype(h(1l)), decltype(k<int>()), decltype(k<long>()),
    decltype(l1), decltype(l2)>;
static_assert(all::pairs);
static_assert(all::total);
static_assert(std::is_same_v<std::type_order<int, long>::value_type, std::strong_ordering>);
static_assert(std::is_same_v<decltype(std::type_order_v<int, long>), std::strong_ordering const>);
static_assert(noexcept(std::type_order<int, long>{}()));

int main() {}
