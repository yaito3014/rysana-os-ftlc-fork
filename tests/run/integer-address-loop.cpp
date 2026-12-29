#include <cstdint>
int a[4], b[4];
[[gnu::noinline]] int up(std::uintptr_t d, int n) {
  a[0] = 1;
  auto u = reinterpret_cast<std::uintptr_t>(b);
  for (int i = 0; i < n; ++i) u += d;
  *reinterpret_cast<int*>(u) = 2;
  return a[0];
}
[[gnu::noinline]] int down(std::uintptr_t d, int n) {
  a[0] = 1;
  auto u = reinterpret_cast<std::uintptr_t>(b);
  for (int i = 0; i < n; ++i) u -= d;
  *reinterpret_cast<int*>(u) = 2;
  return a[0];
}
int main() {
  auto d = reinterpret_cast<std::uintptr_t>(a) - reinterpret_cast<std::uintptr_t>(b);
  return up(d, 1) == 2 && down(-d, 1) == 2 ? 0 : 1;
}
