#include <deque>
#include <forward_list>
#include <list>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <version>
static_assert(__cpp_lib_containers_ranges == 202202L);

int main() {
  int const s[] = {1, 2, 3};
  std::pair<int const, int> const p[] = {{1, 2}, {3, 4}};
  std::vector<int> v(std::from_range, s);
  v.assign_range(s);
  v.append_range(s);
  v.insert_range(v.begin(), s);
  std::vector<bool> b(std::from_range, s);
  std::deque<int> d(std::from_range, s);
  d.prepend_range(s);
  d.append_range(s);
  std::list<int> l(std::from_range, s);
  l.prepend_range(s);
  l.append_range(s);
  std::forward_list<int> f(std::from_range, s);
  f.prepend_range(s);
  f.insert_range_after(f.before_begin(), s);
  std::string t(std::from_range, std::string("ab"));
  t.append_range(std::string("cd"));
  t.replace_with_range(t.begin(), t.begin() + 1, std::string("xy"));
  std::set<int> e(std::from_range, s);
  e.insert_range(s);
  std::multiset<int> me(std::from_range, s);
  me.insert_range(s);
  std::map<int, int> m(std::from_range, p);
  m.insert_range(p);
  std::multimap<int, int> mm(std::from_range, p);
  mm.insert_range(p);
  std::unordered_set<int> u(std::from_range, s);
  u.insert_range(s);
  std::unordered_multiset<int> mu(std::from_range, s);
  std::unordered_map<int, int> um(std::from_range, p);
  um.insert_range(p);
  std::unordered_multimap<int, int> mum(std::from_range, p);
  std::queue<int> q(std::from_range, s);
  q.push_range(s);
  std::stack<int> k(std::from_range, s);
  k.push_range(s);
  std::priority_queue<int> pq(std::from_range, s);
  pq.push_range(s);
  return v.size() == 9 && b.size() == 3 && d.size() == 9 && l.size() == 9 && t == "xybcd" && e.size() == 3 && me.size() == 6
      && m.size() == 2 && mm.size() == 4 && u.size() == 3 && mu.size() == 3 && um.size() == 2 && mum.size() == 2
      && q.size() == 6 && k.size() == 6 && pq.size() == 6 && f.front() == 1 ? 0 : 1;
}
