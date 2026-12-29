#include <cstddef>
#include <memory>
#include <type_traits>
#include <vector>
using V = std::vector<int>;
using A = std::allocator<int>;
struct Z {};
template<class... T> constexpr bool ok = std::is_constructible_v<V, T...>;
static_assert(!ok<std::size_t, int const&, int*> && !ok<int*, int*, int*> && !ok<std::size_t, int, Z, int>);
static_assert(!ok<int, int, A, A>);
static_assert(ok<std::size_t> && ok<std::size_t, int> && ok<std::size_t, A> && ok<std::size_t, int, A> && ok<int*, int*, A>);
int main() {
  V v(3, 1, A{});
  return v.size() == 3 && v[2] == 1 ? 0 : 1;
}
