// error: call to 'swap' is ambiguous
namespace a {
namespace b { struct base {}; }
struct w : b::base {};
void swap(w&, w&) {}
namespace b { void swap(w&, w&) {} }
}
int main() {
  a::w x, y;
  swap(x, y);
}
