// error: deleted function 'swap'
#include <utility>
namespace n {
enum class E { a };
void swap(E&, E&) = delete;
}
int main() {
  n::E a{}, b{};
  using std::swap;
  swap(a, b);
}
