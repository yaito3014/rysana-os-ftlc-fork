#include <type_traits>
template<bool B> struct Ctor {
  int k;
  Ctor(int const&) : k(1) {}
  Ctor(int&) requires B = delete;
  Ctor(int, int const&) : k(2) {}
  Ctor(int, int&) requires B = delete;
};
template<bool B> struct Member {
  int f(int const&) { return 1; }
  int f(int&) requires B = delete;
  int g() { return 1; }
  int g() requires B = delete;
};
template<bool B> struct Assign {
  int k = 0;
  Assign& operator=(int const&) { k = 1; return *this; }
  Assign& operator=(int&) requires B = delete;
  bool operator==(int const&) const { return true; }
  bool operator==(int&) const requires B = delete;
};
template<bool B> struct Convert {
  operator int() const { return 1; }
  operator int() requires B = delete;
  operator long() requires B = delete;
};
template<bool B> struct Deferred {
  int f(int const&) { return 1; }
  int f(int&) requires (B || sizeof(Deferred*) == 0) = delete;
  int g() { return 1; }
};
template<class T> concept constructible = std::is_constructible_v<T, int&> && std::is_constructible_v<T, int, int&>;
template<class T> concept callable = requires(T t, int& i) { t.f(i); t.g(); };
template<class T> concept assignable = requires(T t, int& i) { t = i; };
template<class T> concept comparable = requires(T const& t, int& i) { t == i; };
static_assert(constructible<Ctor<false>> && !std::is_constructible_v<Ctor<true>, int&>);
static_assert(!std::is_constructible_v<Ctor<true>, int, int&>);
static_assert(callable<Member<false>> && !callable<Member<true>>);
static_assert(assignable<Assign<false>> && !assignable<Assign<true>>);
static_assert(comparable<Assign<false>> && !comparable<Assign<true>>);
static_assert(std::is_convertible_v<Convert<false>&, int> && !std::is_convertible_v<Convert<true>&, int>);
static_assert(callable<Deferred<false>> && !callable<Deferred<true>>);

int main() {
  int i = 0;
  Ctor<false> a(i), b(i, i);
  Member<false> m;
  Assign<false> c;
  c = i;
  Convert<false> v;
  int const n = v;
  return a.k == 1 && b.k == 2 && m.f(i) == 1 && m.g() == 1 && c.k == 1 && c == i && n == 1 ? 0 : 1;
}
