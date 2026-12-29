namespace n {
enum class E { a };
int calls = 0;
int sqrt(E) { return ++calls; }
int printf(E) { return ++calls; }
}
int main() {
  sqrt(n::E::a);
  printf(n::E::a);
  return n::calls == 2 ? 0 : 1;
}
