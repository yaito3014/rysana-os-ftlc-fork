// error: deleted function 'swap'
#include <utility>
struct B {};
void swap(B&, B&) {}
struct D : B {
  D() = default;
  D(D&&) = delete;
};
void swap(D&, D&) = delete;
int main() {
  D a, b;
  using std::swap;
  swap(a, b);
}
