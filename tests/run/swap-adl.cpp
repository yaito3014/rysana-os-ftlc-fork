#include <algorithm>
#include <utility>

namespace n {
enum class E { a, b };
struct S { int v; };
template<class T> struct P { T v; };
int calls = 0;
template<class T> void exchange(T& x, T& y) { ++calls; T t = x; x = y; y = t; }
void swap(E& x, E& y) { exchange(x, y); }
void swap(S*& x, S*& y) { exchange(x, y); }
template<class T> void swap(P<T>*& x, P<T>*& y) { exchange(x, y); }
void swap(S (&x)[2], S (&y)[2]) { ++calls; std::swap(x[0].v, y[0].v); }
}

enum Plain { p0, p1 };

template<class T> bool swaps_once(T a, T b) {
  T const a0 = a, b0 = b;
  int const before = n::calls;
  using std::swap;
  swap(a, b);
  return n::calls == before + 1 && a == b0 && b == a0;
}

int main() {
  n::S s, t;
  n::P<int> p, q;
  if (!swaps_once(n::E::a, n::E::b) || !swaps_once(&s, &t) || !swaps_once(&p, &q)) return 1;

  n::E e = n::E::a, f = n::E::b;
  n::calls = 0;
  swap(e, f);
  if (n::calls != 1 || e != n::E::b) return 2;
  std::swap(e, f);
  if (n::calls != 1 || e != n::E::a) return 3;
  std::iter_swap(&e, &f);
  if (n::calls != 2 || e != n::E::b) return 4;

  n::S x[2]{{1}, {2}}, y[2]{{3}, {4}};
  using std::swap;
  swap(x, y);
  if (n::calls != 3 || x[0].v != 3 || x[1].v != 2) return 5;

  Plain a = p0, b = p1;
  swap(a, b);
  int i = 1, j = 2;
  swap(i, j);
  int *pi = &i, *pj = &j;
  swap(pi, pj);
  n::S const *cs = &s, *ct = &t;
  swap(cs, ct);
  return a == p1 && i == 2 && pi == &j && cs == &t && n::calls == 3 ? 0 : 6;
}
