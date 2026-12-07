#include <iostream>
#include <fstream>
#include <stdexcept>
#include <cstdlib>
#include <cmath>
#include <iomanip>

namespace mishchenko {

constexpr size_t MAX_STATIC_SIZE = 10000;

size_t parse_mode(const char* str)
{
  if (!str || *str == '\0') {
    throw std::invalid_argument("Empty mode argument");
  }
  char* end = nullptr;
  long val = std::strtol(str, &end, 10);
  if (*end != '\0' || (val != 1 && val != 2)) {
    throw std::invalid_argument("Mode must be 1 or 2");
  }
  return static_cast<size_t>(val);
}

void read_matrix(std::istream& in, int* data, size_t rows, size_t cols)
{
  size_t total = rows * cols;
  for (size_t i = 0; i < total; ++i) {
    if (!(in >> data[i])) {
      throw std::runtime_error("Failed to read matrix elements");
    }
  }
}

void transform_spiral_left_bot_clk(const int* src, int* dst, size_t rows, size_t cols)
{
  size_t total = rows * cols;
  for (size_t i = 0; i < total; ++i) {
    dst[i] = src[i];
  }
  if (total == 0) {
    return;
  }

  size_t top = 0;
  size_t bottom = rows - 1;
  size_t left = 0;
  size_t right = cols - 1;
  int step = 1;

  while (top <= bottom && left <= right) {
    for (size_t r = bottom + 1; r > top; --r) {
      dst[(r - 1) * cols + left] -= step++;
    }
    ++left;
    if (left > right) {
      break;
    }

    for (size_t c = left; c <= right; ++c) {
      dst[top * cols + c] -= step++;
    }
    ++top;
    if (top > bottom) {
      break;
    }

    for (size_t r = top; r <= bottom; ++r) {
      dst[r * cols + right] -= step++;
    }
    if (right == 0) {
      break;
    }
    --right;
    if (left > right) {
      break;
    }

    for (size_t c = right + 1; c > left; --c) {
      dst[bottom * cols + (c - 1)] -= step++;
    }
    if (bottom == 0) {
      break;
    }
    --bottom;
  }
}

void build_smoothed_matrix(const int* src, double* dst, size_t rows, size_t cols)
{
  if (rows == 0 || cols == 0) {
    return;
  }

  for (size_t r = 0; r < rows; ++r) {
    for (size_t c = 0; c < cols; ++c) {
      long long sum = 0;
      size_t count = 0;

      size_t r_min = (r > 0) ? r - 1 : 0;
      size_t r_max = (r + 1 < rows) ? r + 1 : rows - 1;
      size_t c_min = (c > 0) ? c - 1 : 0;
      size_t c_max = (c + 1 < cols) ? c + 1 : cols - 1;

      for (size_t nr = r_min; nr <= r_max; ++nr) {
        for (size_t nc = c_min; nc <= c_max; ++nc) {
          if (nr == r && nc == c) {
            continue;
          }
          sum += src[nr * cols + nc];
          ++count;
        }
      }

      dst[r * cols + c] = (count > 0) ? (static_cast<double>(sum) / count) : 0.0;
    }
  }
}

void write_int_matrix(std::ostream& out, const int* data, size_t rows, size_t cols)
{
  out << rows << ' ' << cols;
  size_t total = rows * cols;
  for (size_t i = 0; i < total; ++i) {
    out << ' ' << data[i];
  }
  out << '\n';
}

void write_smoothed_matrix(std::ostream& out, const double* data, size_t rows, size_t cols)
{
  out << rows << ' ' << cols;
  size_t total = rows * cols;
  for (size_t i = 0; i < total; ++i) {
    double rounded = std::round(data[i] * 10.0) / 10.0;
    if (std::abs(rounded) < 1e-9) {
      rounded = 0.0;
    }
    out << ' ' << std::defaultfloat << rounded;
  }
  out << '\n';
}

void process_matrices(const int* src, size_t rows, size_t cols, std::ostream& out)
{
  size_t total = rows * cols;
  int* spiral_res = nullptr;
  double* smooth_res = nullptr;

  try {
    spiral_res = (total > 0) ? new int[total] : nullptr;
    smooth_res = (total > 0) ? new double[total] : nullptr;

    transform_spiral_left_bot_clk(src, spiral_res, rows, cols);
    build_smoothed_matrix(src, smooth_res, rows, cols);

    write_int_matrix(out, spiral_res, rows, cols);
    write_smoothed_matrix(out, smooth_res, rows, cols);
  } catch (...) {
    delete[] spiral_res;
    delete[] smooth_res;
    throw;
  }

  delete[] spiral_res;
  delete[] smooth_res;
}

} // namespace mishchenko

int main(int argc, char* argv[])
{
  if (argc != 4) {
    std::cerr << "Invalid number of arguments\n";
    return 1;
  }

  size_t mode = 0;
  try {
    mode = mishchenko::parse_mode(argv[1]);
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
  }

  std::ifstream in(argv[2]);
  if (!in.is_open()) {
    std::cerr << "Cannot open input file\n";
    return 2;
  }

  size_t rows = 0;
  size_t cols = 0;
  if (!(in >> rows >> cols)) {
    std::cerr << "Invalid matrix dimensions\n";
    return 2;
  }

  if ((rows == 0 && cols != 0) || (rows != 0 && cols == 0)) {
    std::cerr << "Invalid zero dimension\n";
    return 2;
  }

  size_t total = rows * cols;
  int* dynamic_arr = nullptr;

  try {
    if (mode == 1) {
      if (total > mishchenko::MAX_STATIC_SIZE) {
        std::cerr << "Matrix exceeds static array limit\n";
        return 2;
      }
      int static_arr[mishchenko::MAX_STATIC_SIZE]{};
      mishchenko::read_matrix(in, static_arr, rows, cols);

      std::ofstream out(argv[3]);
      if (!out.is_open()) {
        std::cerr << "Cannot open output file\n";
        return 2;
      }
      mishchenko::process_matrices(static_arr, rows, cols, out);
    } else {
      dynamic_arr = (total > 0) ? new int[total] : nullptr;
      mishchenko::read_matrix(in, dynamic_arr, rows, cols);

      std::ofstream out(argv[3]);
      if (!out.is_open()) {
        std::cerr << "Cannot open output file\n";
        delete[] dynamic_arr;
        return 2;
      }
      mishchenko::process_matrices(dynamic_arr, rows, cols, out);
      delete[] dynamic_arr;
      dynamic_arr = nullptr;
    }
  } catch (const std::exception& e) {
    delete[] dynamic_arr;
    std::cerr << e.what() << '\n';
    return 2;
  }

  return 0;
}
