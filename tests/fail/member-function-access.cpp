// error: a pointer to member function can only be used in a call
struct S { int f(); };
int main() {
  S s;
  s.*&S::f;
}
