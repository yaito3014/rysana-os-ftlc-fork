#include <deque>
#include <list>
#include <map>
#include <memory>
#include <optional>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>
using U = std::unique_ptr<int>;
struct N {
  N() = default;
  N(N const&) = delete;
  N& operator=(N const&) = delete;
};
template<class X> concept assignable = requires(X& a, X const& c) { a = c; };
template<class X> concept copyable = requires(X const& c) { X(c); };
template<class X> concept pushable = requires(X& a, typename X::value_type const& t) { a.push_back(t); };
template<class X> concept fillable = requires(typename X::value_type const& t) { X(3, t); };
template<class X> constexpr bool sequence = assignable<X> && copyable<X> && pushable<X> && fillable<X>;
static_assert(sequence<std::vector<U>> && sequence<std::vector<N>>);
static_assert(sequence<std::vector<std::vector<U>>> && sequence<std::vector<std::pair<int, U>>>);
static_assert(sequence<std::list<U>> && sequence<std::deque<U>>);
static_assert(assignable<std::map<int, U>> && copyable<std::map<int, U>>);
static_assert(std::is_copy_assignable_v<std::vector<U>> && std::is_copy_constructible_v<std::vector<U>>);
static_assert(assignable<std::pair<int, std::vector<U>>> && assignable<std::optional<std::vector<U>>>);
static_assert(!assignable<std::pair<int, U>> && !assignable<std::optional<U>> && !assignable<std::variant<int, U>>);
static_assert(!noexcept(std::declval<std::vector<U>&>().push_back(std::declval<U const&>())));
static_assert(!assignable<U> && !copyable<U>);

int main() {
  std::vector<U> a, b;
  a.push_back(std::make_unique<int>(3));
  b = std::move(a);
  return b.size() == 1 && *b[0] == 3 ? 0 : 1;
}
