#include <cstdio>

namespace mishchenko {

void print_name() {
  std::puts("mishchenko.artem");
}

} // namespace mishchenko

int main() {
  mishchenko::print_name();
  return 0;
}
