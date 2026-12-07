#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

namespace mishchenko {

struct EmptySequenceError : std::runtime_error {
  EmptySequenceError() : std::runtime_error("Sequence is empty") {}
};

std::pair<size_t, size_t> count_local_extrema(std::istream& in)
{
  int first = 0;
  if (!(in >> first)) {
    throw std::runtime_error("Invalid input");
  }
  if (first == 0) {
    throw EmptySequenceError();
  }

  int second = 0;
  if (!(in >> second)) {
    throw std::runtime_error("Invalid input");
  }
  if (second == 0) {
    return {0, 0};
  }

  size_t min_count = 0;
  size_t max_count = 0;
  constexpr size_t max_size = std::numeric_limits<size_t>::max();
  int third = 0;

  while (true) {
    if (!(in >> third)) {
      throw std::runtime_error("Invalid input");
    }
    if (third == 0) {
      break;
    }

    if (second < first && second < third) {
      if (min_count == max_size) {
        throw std::overflow_error("Local min count overflow");
      }
      ++min_count;
    }

    if (second > first && second > third) {
      if (max_count == max_size) {
        throw std::overflow_error("Local max count overflow");
      }
      ++max_count;
    }

    first = second;
    second = third;
  }

  return {min_count, max_count};
}

} // namespace mishchenko

int main()
{
  try {
    auto [min_res, max_res] = mishchenko::count_local_extrema(std::cin);
    std::cout << min_res << '\n';
    std::cout << max_res << '\n';
  } catch (const mishchenko::EmptySequenceError& e) {
    std::cerr << e.what() << '\n';
    return 2;
  } catch (const std::overflow_error& e) {
    std::cerr << e.what() << '\n';
    return 2;
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
  return 0;
}
