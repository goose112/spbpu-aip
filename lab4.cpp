#include <cmath>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>
#include <new>
namespace mishenko
{
 constexpr int success = 0;
 constexpr int invalidArgumentsError = 1;
 constexpr int invalidMatrixError = 2;
 constexpr int expectedArgc = 4;
 constexpr std::size_t maxFixedSize = 10000;
 constexpr char nullChar = '\0';
 constexpr char fixedMemory = '1';
 constexpr char dynamicMemory = '2';
 bool readSize(std::istream& input, std::size_t& rows, std::size_t& cols)
 {
 long long int rows_value = 0;
 long long int cols_value = 0;
 if (!(input >> rows_value >> cols_value))
 {
 return false;
 }
 if ((rows_value < 0) || (cols_value < 0))
 {
 return false;
 }
 rows = static_cast< std::size_t >(rows_value);
 cols = static_cast< std::size_t >(cols_value);
 if ((cols != 0) && (rows > (std::numeric_limits< std::size_t >::max() / cols)))
 {
 return false;
 }
 return true;
 }
 bool readElements(std::istream& input, int* matrix, std::size_t matrix_size)
 {
 for (std::size_t i = 0; i < matrix_size; i++)
 {
 if (!(input >> matrix[i]))
 {
 return false;
 }
 }
 return true;
 }
 void lftBotClk(int* matrix, std::size_t rows, std::size_t cols)
 {
 if ((rows == 0) || (cols == 0))
 {
 return;
 }
 std::size_t top = 0;
 std::size_t bottom = rows - 1;
 std::size_t left = 0;
 std::size_t right = cols - 1;
 int step = 1;
 while ((top <= bottom) && (left <= right))
 {
 for (std::size_t i = bottom + 1; i > top; i--, step++)
 {
 matrix[(i - 1) * cols + left] -= step;
 }
 if (left < right)
 {
 for (std::size_t j = left + 1; j <= right; j++, step++)
 {
 matrix[top * cols + j] -= step;
 }
 }
 if ((top < bottom) && (left < right))
 {
 for (std::size_t i = top + 1; i <= bottom; i++, step++)
 {
 matrix[i * cols + right] -= step;
 }
 }
 if ((top < bottom) && (left + 1 < right))
 {
 for (std::size_t j = right; j > left + 1; j--, step++)
 {
 matrix[bottom * cols + j - 1] -= step;
 }
 }
 if ((bottom == 0) || (right == 0))
 {
 break;
 }
 top++;
 left++;
 bottom--;
 right--;
 }
 }
 void bldSmtMtr(const int* matrix, double* smoothed, std::size_t rows, std::size_t cols)
 {
 if ((rows == 0) || (cols == 0))
 {
 return;
 }
 for (std::size_t i = 0; i < rows; i++)
 {
 for (std::size_t j = 0; j < cols; j++)
 {
 double sum = 0.0;
 std::size_t count = 0;
 std::size_t r_start = (i > 0) ? (i - 1) : 0;
 std::size_t r_end = (i + 1 < rows) ? (i + 1) : (rows - 1);
 std::size_t c_start = (j > 0) ? (j - 1) : 0;
 std::size_t c_end = (j + 1 < cols) ? (j + 1) : (cols - 1);
 for (std::size_t r = r_start; r <= r_end; r++)
 {
 for (std::size_t c = c_start; c <= c_end; c++)
 {
 if ((r == i) && (c == j))
 {
 continue;
 }
 sum += static_cast< double >(matrix[r * cols + c]);
 count++;
 }
 }
 if (count > 0)
 {
 double avg = sum / static_cast< double >(count);
 smoothed[i * cols + j] = std::round(avg * 10.0) / 10.0;
 }
 else
 {
 smoothed[i * cols + j] = 0.0;
 }
 }
 }
 }
 void printIntMatrix(std::ostream& output, const int* matrix, std::size_t rows, std::size_t cols)
 {
 output << rows << ' ' << cols;
 for (std::size_t i = 0; i < rows * cols; i++)
 {
 output << ' ' << matrix[i];
 }
 }
 void printDoubleMatrix(std::ostream& output, const double* matrix, std::size_t rows, std::size_t cols)
 {
 output << rows << ' ' << cols;
 for (std::size_t i = 0; i < rows * cols; i++)
 {
 output << ' ' << matrix[i];
 }
 }
 int processVariants(std::istream& input, std::ostream& output, int* matrix, double* smoothed, std::size_t
rows, std::size_t cols)
 {
 if (!readElements(input, matrix, rows * cols))
 {
 std::cerr << "Error: invalid matrix data\n";
 return invalidMatrixError;
 }
 char extra = nullChar;
 if (input >> extra)
 {
 std::cerr << "Error: extra data after matrix\n";
 return invalidMatrixError;
 }
 bldSmtMtr(matrix, smoothed, rows, cols);
 lftBotClk(matrix, rows, cols);
 printIntMatrix(output, matrix, rows, cols);
 output << '\n';
 printDoubleMatrix(output, smoothed, rows, cols);
 output << '\n';
 if (!output)
 {
 std::cerr << "Error: cannot write in output file\n";
 return invalidMatrixError;
 }
 return success;
 }
 int lab(int argc, char** argv)
 {
 if (argc != expectedArgc)
 {
 std::cerr << "Error: wrong number of arguments\n";
 return invalidArgumentsError;
 }
 const char* const mode = argv[1];
 const char* const inputPath = argv[2];
 const char* const outputPath = argv[3];
 if (((mode[0] != fixedMemory) && (mode[0] != dynamicMemory)) || (mode[1] != nullChar))
 {
 std::cerr << "Error: first parameter must be " << fixedMemory << " or " << dynamicMemory << "\n";
 return invalidArgumentsError;
 }
 std::ifstream input{inputPath};
 if (!input)
 {
 std::cerr << "Error: cannot open input file\n";
 return invalidArgumentsError;
 }
 std::ofstream output{outputPath};
 if (!output)
 {
 std::cerr << "Error: cannot open output file\n";
 return invalidArgumentsError;
 }
 std::size_t rows = 0;
 std::size_t cols = 0;
 if (!readSize(input, rows, cols))
 {
 std::cerr << "Error: invalid matrix size\n";
 return invalidMatrixError;
 }
 const std::size_t matrix_size = rows * cols;
 if (mode[0] == fixedMemory)
 {
 if (matrix_size > maxFixedSize)
 {
 std::cerr << "Error: matrix size is bigger than " << maxFixedSize << "\n";
 return invalidMatrixError;
 }
 int matrix[maxFixedSize] = {};
 double smoothed[maxFixedSize] = {};
 return processVariants(input, output, matrix, smoothed, rows, cols);
 }
 int* matrix = nullptr;
 double* smoothed = nullptr;
 try
 {
 matrix = new int[matrix_size];
 smoothed = new double[matrix_size];
 }
 catch (const std::bad_alloc&)
 {
 delete[] matrix;
 delete[] smoothed;
 std::cerr << "Error: not enough memory\n";
 return invalidMatrixError;
 }
 const int result = processVariants(input, output, matrix, smoothed, rows, cols);
 delete[] matrix;
 delete[] smoothed;
 return result;
 }
}
int main(int argc, char** argv)
{
 return mishenko::lab(argc, argv);
}