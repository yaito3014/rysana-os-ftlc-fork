#include <array>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>
int moves = 0;
struct A {
  A() = default;
  A(A const&) = delete;
  template<class T = int> A(A&&) { ++moves; }
};
struct B {
  A a;
  B() = default;
  B(B&&) = default;
};
struct C : A {
  A b[2];
  C() = default;
  C(C&&) = default;
};
struct Aggregate {
  B b[2];
  int i;
};
template<class T> int moves_of(T&& t) {
  int const before = moves;
  auto u = std::move(t);
  return moves - before;
}
int growth_moves() {
  std::vector<B> v(2);
  int const before = moves;
  v.reserve(v.capacity() + 1);
  return moves - before;
}
struct OwnAssign {
  A a[2];
  OwnAssign() = default;
  OwnAssign(OwnAssign&&) = default;
  OwnAssign& operator=(OwnAssign&&) { return *this; }
};
struct N {
  N() = default;
  N(N const&) = delete;
  template<class T> N(T&&) requires(sizeof(T) > 100) {}
};
struct NB {
  N n;
  NB() = default;
  NB(NB&&) = default;
};
static_assert(std::is_move_constructible_v<B> && std::is_move_constructible_v<C>);
static_assert(!std::is_copy_constructible_v<B>);
static_assert(!std::is_move_constructible_v<NB>);
int main() {
  B b;
  B c(std::move(b));
  C d;
  C e(std::move(d));
  if (moves != 4) return 1;
  if (moves_of(Aggregate{}) != 2 || moves_of(std::array<B, 9>{}) != 9) return 2;
  if (moves_of(std::optional<B>(std::in_place)) != 1 || growth_moves() != 2) return 3;
  if (moves_of(OwnAssign{}) != 2) return 5;
  return moves_of([b = std::move(c)] {}) == 1 ? 0 : 4;
}
