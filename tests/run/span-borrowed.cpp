#include <ranges>
#include <span>
#include <type_traits>
struct R {
  int* p;
  int n;
  int* begin() const { return p; }
  int* end() const { return p + n; }
};
struct O : R {};
template<> inline constexpr bool std::ranges::enable_borrowed_range<R> = true;
static_assert(std::ranges::borrowed_range<R> && !std::ranges::borrowed_range<O>);
static_assert(std::is_constructible_v<std::span<int>, R> && std::is_constructible_v<std::span<int>, O&>);
static_assert(!std::is_constructible_v<std::span<int>, O> && std::is_constructible_v<std::span<int const>, O>);
static_assert(std::ranges::borrowed_range<std::span<int>> && std::is_constructible_v<std::span<int>, std::ranges::subrange<int*>>);
int main() {
  int a[3]{};
  std::span<int> s = R{a, 3};
  return s.size() == 3 && s.data() == a ? 0 : 1;
}
