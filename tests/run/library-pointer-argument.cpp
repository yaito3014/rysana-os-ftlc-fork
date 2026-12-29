#include <array>
#include <map>
#include <memory>
#include <optional>
#include <tuple>
#include <utility>
#include <variant>
#include <vector>

template<class T> struct base {};
template<class E> struct incomplete : base<typename E::operations> {};
struct Foo {};
using P = incomplete<Foo> const*;

template<class... Ts> struct outer {
  struct inner {
    void f() {}
    int count = 0;
    std::tuple<incomplete<Ts> const*...> pointers{};
  };
};
template<class T> concept has_f = requires(typename T::inner x) { x.f(); };
static_assert(has_f<outer<Foo>>);

struct Value;
template<class T> struct derived : T {};
std::optional<derived<Value>*> before;
struct Value { int n = 3; };

int main() {
  std::tuple<P, int> t{nullptr, 1};
  std::pair<P, int> p{nullptr, 2};
  std::vector<P> v;
  std::array<P, 2> a{};
  std::optional<P> o;
  std::variant<int, P> w;
  std::map<int, P> m;
  std::unique_ptr<P> u;
  outer<Foo>::inner i;
  derived<Value> d;
  before = &d;
  return std::get<1>(t) == 1 && p.second == 2 && v.size() == 0 && a.size() == 2 && !o.has_value() && w.index() == 0
          && m.empty() && u.get() == nullptr && i.count == 0 && (*before)->n == 3
      ? 0
      : 1;
}
