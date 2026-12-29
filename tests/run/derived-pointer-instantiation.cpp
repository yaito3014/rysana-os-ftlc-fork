#include <concepts>
#include <tuple>
#include <type_traits>

struct base {
  int n = 7;
};
template<class T> struct derived : base {};
template<int N> using D = derived<std::integral_constant<int, N>>;

// Each check names its own class, so that none has been instantiated before.
template<class T, class U> concept comparable = requires(T a, U b) { a == b; };
template<class T, class U> concept common = requires(T a, U b) { true ? a : b; };
template<class T> concept has_member = requires(T a, int base::* p) { a->*p; };
static_assert(comparable<D<0>*, base*> && comparable<base*, D<1>*>);
static_assert(common<D<2>*, base*>);
static_assert(has_member<D<3>*>);
static_assert(!comparable<D<4>*, int*> && !common<D<5>*, int*>);
static_assert(std::equality_comparable_with<D<6>*, base*>);
static_assert(std::is_invocable_v<int base::*, D<7>*>);
static_assert(std::is_same_v<std::common_type_t<D<8>*, base*>, base*>);
static_assert(std::is_constructible_v<std::tuple<base*>, std::tuple<D<9>*>>);

int main() {
  D<10> d;
  std::tuple<base*> t = std::tuple<D<10>*>(&d);
  return std::get<0>(t)->n == 7 ? 0 : 1;
}
