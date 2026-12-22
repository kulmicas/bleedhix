#include <vector>
#define TWICE(x) ((x) * 2)
namespace app {
template <typename T, int N = 3>
class Box : public Base<T> {
 public:
  explicit Box(T v) noexcept : v_{std::move(v)} {}
  auto get() const -> const T& { return v_; }
  bool operator==(const Box& o) const = default;
 private:
  T v_;
};
constexpr auto raw = R"x(a "raw" )" text)x";
}
int main() {
  std::vector<app::Box<int>> xs;
  for (auto& x : xs) { if (auto n = x.get(); n > 0) return TWICE(n); }
  auto f = [&, n = 1](auto a) mutable { return a + ++n; };
  return f(1'000);
}
