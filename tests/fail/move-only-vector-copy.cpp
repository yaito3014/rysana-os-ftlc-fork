// error: unique_ptr<int>
#include <memory>
#include <vector>
void f(std::vector<std::unique_ptr<int>>& a, std::vector<std::unique_ptr<int>> const& b) { a = b; }
int main() {
  std::vector<std::unique_ptr<int>> a, b;
  f(a, b);
}
