template<class T> struct id { using type = T; };
template<class T> int f(T x) {
  (void)typename id<T[]>::type{x};
  (void)typename id<T[1]>::type{x};
  return typename id<T[]>::type{x, T(7)}[1];
}
template<class To, class From> concept no_narrowing = requires(From x) { typename id<To[]>::type{x}; };
static_assert(no_narrowing<int, int>);
static_assert(!no_narrowing<int, double>);
int main() { return f(1) == 7 ? 0 : 1; }
