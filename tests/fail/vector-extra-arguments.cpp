// error: no matching constructor for initialization of 'std::vector<int>'
#include <vector>
int main() {
  int* p = nullptr;
  std::vector<int> v(3, 1, p);
}
