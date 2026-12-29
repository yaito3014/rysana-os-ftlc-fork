#include <list>
#include <string_view>
#include <vector>
int const s[] = {1, 2};
std::list<int> const l{1, 2, 3};
std::string_view const sv = "abcd";
std::vector<int> const v(s, s + 2);
std::vector<int> const vl(l.begin(), l.end());
std::vector<char> const vs(sv.begin(), sv.end());
std::vector<int> const n(3, 1);
struct Holder {
  std::vector<int> const m;
  Holder() : m(s, s + 2) {}
};
Holder const h;
extern std::vector<int> const redeclared;
std::vector<int> const redeclared(s, s + 2);
thread_local std::vector<int> const local(s, s + 2);
struct Static {
  static std::vector<int> const m;
};
std::vector<int> const Static::m(s, s + 2);
template<class T> struct StaticOf {
  static std::vector<T> const m;
};
template<class T> std::vector<T> const StaticOf<T>::m(s, s + 2);
template<class V> concept growable = requires(V& x) { x.push_back(1); };
int main() {
  static_assert(growable<std::vector<int>> && !growable<decltype(v)>);
  static_assert(!growable<decltype(redeclared)> && !growable<decltype(Static::m)>);
  if (redeclared.size() != 2 || local.size() != 2 || Static::m.size() != 2 || StaticOf<int>::m[1] != 2) return 2;
  return v.size() == 2 && v[1] == 2 && vl.size() == 3 && vs.size() == 4 && vs[3] == 'd' && n.size() == 3
      && h.m.size() == 2 ? 0 : 1;
}
