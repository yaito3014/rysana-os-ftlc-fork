#include <type_traits>
#include <typeinfo>
#include <utility>
struct S {
  int d;
  int f() { return 1; }
  int g(int i) const { return i; }
};
using F = int (S::*)();
template<class P> concept bare = requires(P p, S& s) { s.*p; };
template<class P> concept paren = requires(P p, S& s) { (s.*p); };
template<class P> concept arrow = requires(P p, S* s) { s->*p; };
template<class P> concept discarded = requires(P p, S& s) { (void)(s.*p); };
template<class P> concept cast = requires(P p, S& s) { static_cast<void>(s.*p); };
template<class P> concept identified = requires(P p, S& s) { typeid(s.*p); };
template<class P> concept typed = requires(P p, S& s) { typename std::type_identity<decltype(s.*p)>::type; };
template<class P> concept sized = requires(P p, S& s) { sizeof(s.*p); };
template<class P> concept nothrow = requires(P p, S& s) { noexcept(s.*p); };
template<class P> concept called = requires(P p, S& s) { (s.*p)(); ((s.*p))(); (&s->*p)(); };
static_assert(!bare<F> && !paren<F> && !arrow<F> && !discarded<F> && !typed<F> && !sized<F> && !nothrow<F>);
static_assert(!cast<F> && !identified<F>);
static_assert(called<F>);
using D = int S::*;
static_assert(cast<D> && identified<D>);
static_assert(bare<D> && paren<D> && arrow<D> && discarded<D> && typed<D> && sized<D> && nothrow<D> && !called<D>);

template<class T, class C, class U>
auto call(T C::*p, U&& u) -> decltype(std::forward<U>(u).*p) { return std::forward<U>(u).*p; }
template<class P, class U, class = std::enable_if_t<std::is_member_function_pointer_v<P>>>
auto call(P p, U&& u) -> decltype((std::forward<U>(u).*p)()) { return (std::forward<U>(u).*p)(); }

int main() {
  S s{5};
  static_assert(std::is_same_v<decltype(call(&S::f, s)), int>);
  auto g = &S::g;
  F f = &S::f;
  S* p = &s;
  int const r = (s.*f)() + ((s.*g))(2) + (p->*g)((p->*g)(3)) + static_cast<int>(sizeof (s.*f)());
  return call(&S::f, s) == 1 && call(&S::d, s) == 5 && r == 6 + sizeof(int) ? 0 : 1;
}
