#include <algorithm>
#include <cmath>
#include <cstdio>

namespace n {
enum class E { a };
enum U { u };
struct S {};
int calls = 0;
#define F(name) int name(E) { return ++calls; } int name(S*) { return ++calls; }
F(sqrt) F(abs) F(fabs) F(labs) F(llabs) F(printf) F(scanf)
int fmax(E, E) { return ++calls; }
int fmin(E, E) { return ++calls; }
int stable_sort(E, E) { return ++calls; }
int fabs(U) { return ++calls; }
}

template<class T> void all(T x) {
  sqrt(x), abs(x), fabs(x), labs(x), llabs(x), printf(x), scanf(x);
}

int main() {
  all(n::E::a);
  n::S s;
  all(&s);
  fmax(n::E::a, n::E::a), fmin(n::E::a, n::E::a), stable_sort(n::E::a, n::E::a), fabs(n::u);
  if (n::calls != 18) return 1;
  int v[]{2, 1};
  std::stable_sort(v, v + 2);
  if (sqrt(4.0) != 2 || std::abs(-1) != 1 || fmax(1.0, 2.0) != 2 || v[0] != 1) return 2;
  return n::calls == 18 && sqrt(n::U(0)) == 0 ? 0 : 3;
}
