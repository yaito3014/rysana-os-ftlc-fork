#include <concepts>
#include <initializer_list>
#include <type_traits>
#include <string>
#include <utility>
template<class T> struct s { static int f(T) { return 0; } };
template<class C> struct J {
  int which = 0;
  J(int) {}
  template<std::floating_point X> J(X x) : J(s<X>::f(x)) { which = 3; }
  J(std::initializer_list<J>) {}
  J(std::initializer_list<std::pair<std::string, J>>) {}
  void operator=(std::initializer_list<J>) { which = 1; }
  void operator=(std::initializer_list<std::pair<std::string, J>>) { which = 2; }
};
static_assert(!std::is_convertible_v<std::pair<char const*, int>, J<char>>);
static_assert(std::is_convertible_v<double, J<char>>);
int main() {
  J<char> a(0);
  a = {std::pair{"foo", 42}};
  return a.which == 2 && J<char>(1.5).which == 3 ? 0 : 1;
}
