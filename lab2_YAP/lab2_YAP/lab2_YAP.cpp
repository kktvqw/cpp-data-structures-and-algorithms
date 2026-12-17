// ====================================================================================================
// Автор: Котова Екатерина Антоновна
// Группа: 6105-010302D
// Дата: 16.03.2026
// Описание: Программа реализует матричное умножение матрицы самой на себя
// ====================================================================================================
#include <iostream>
#include <fstream>
using namespace std;

// ====================================================================================================
// Функция: multiplication
// Цель: Умножить матрицу на саму себя
// Параметры: 
//          - matrix(double**): указатель на массив указателей на строки матрицы
//          - n(int): количество строк и столбцов матрицы
// Возвращает: (double**) указатель на получившуюся матрицу (массив указателей на строки)
// ====================================================================================================

double** multiplication(double** matrix, int n)
{
    // Выделение памяти на массив из n указателей
    double** result = new double* [n];
    
    for (double** result_row = result, **matrix_i = matrix; matrix_i < matrix + n; ++result_row, ++matrix_i) {
        // result_row — указатель на текущую строку результата (result[i])
        // matrix_i — указатель на i-ю строку исходной матрицы (matrix[i])
        *result_row = new double[n]();    

        for (double* matrix_i_k = *matrix_i; matrix_i_k < *matrix_i + n; ++matrix_i_k) {
            // Сохраняем значение matrix[i][k] в переменную для избежания повторного чтения из памяти
            double value_i_k = *matrix_i_k;  
            // Указатель на начало k-й строки матрицы (matrix[k][0])
            double* matrix_k_j = matrix[matrix_i_k - *matrix_i]; 
            // Указатель на текущий элемент строки результата result[i][j]
            double* result_i_j = *result_row; 

            while (result_i_j < *result_row + n) {  
                *result_i_j++ += value_i_k * *matrix_k_j++;  
                // После операции умножения сдвигаем оба указателя на следующий элемент
                // result[i][j] += matrix[i][k] * matrix[k][j], затем j++
            }
        }
    }

    return result;
}

// ====================================================================================================
// Функция: delete_matrix
// Цель: Освободить память, выделенную под двумерный динамический массив
// Параметры: 
//          - arr(double**): указатель на массив указателей на строки массива
//          - n(int): количество строк и столбцов матрицы
// Возвращает: (void) ничего не возвращает
// ====================================================================================================

void delete_matrix(double** arr, int n)
{
    for (double** arr_row = arr; arr_row < arr + n; ++arr_row) {
        delete[] * arr_row;
    }
    delete[] arr;
}

// ====================================================================================================
// Функция: read_matrix
// Цель: Прочитать двумерный массив из файла
// Параметры: 
//          - fin(ifstream&): ссылка на поток ввода файла
//          - n(int): количество строк и столбцов матрицы
// Возвращает: (double**) указатель на прочитанную матрицу (массив указателей на строки)
// ====================================================================================================

double** read_matrix(ifstream& fin, int n)
{
    double** matrix = new double* [n];

    for (double** matrix_row = matrix; matrix_row < matrix + n; ++matrix_row) {
        // matrix_row — указатель на текущую строку
        *matrix_row = new double[n];

        for (double* matrix_el = *matrix_row; matrix_el < *matrix_row + n; ++matrix_el) {
            // matrix_el — указатель на текущий элемент строки
            fin >> *matrix_el;
            if (fin.fail() || (fin.peek() != ' ' && fin.peek() != EOF)) {       
                delete_matrix(matrix, matrix_row - matrix);
                return nullptr;
            }
        }
    }

    return matrix;
}

// ====================================================================================================
// Функция: write_matrix
// Цель: Вывести через одиночный пробел элементы двумерного массив в файл
// Параметры: 
//          - fout(ofstream&): ссылка на поток вывода в файл
//          - result(double**): указатель на массив указателей на строки итогового массива
//          - n(int): количество строк и столбцов матрицы        
// Возвращает: (void) ничего не возвращает
// ====================================================================================================

void write_matrix(ofstream& fout, double** result, int n)
{
    for (double** result_row = result; result_row < result + n; ++result_row) {
        // result_row - указатель на текущую строку в получившейся матрице
        for (double* result_el = *result_row; result_el < *result_row + n; ++result_el) {
            // result_el - указатель на текущий элемент в строке
            fout << *result_el << " ";
        }
    }
}

int main()
{
    ifstream fin("input.txt");
    if (!fin.is_open()) {
        cerr << "Error in opening input.txt";
        return 1;
    }

    int rows, columns;
    fin >> rows >> columns;
    if (rows != columns) {
        // Умножение матрицы на саму себя возможно только для квадратных матриц, поэтому rows = columns
        cerr << "The matrix can't be multiplied by itself.";
        return 1;
    }
    if (rows <= 0 || columns <= 0) {
        cerr << "Invalid matrix dimensions. Try again.";
        return 1;
    }

    double** matrix = read_matrix(fin, rows);
    fin.close();

    if (!matrix) {
        cerr << "Error in reading matrix elements: invalid data. Try again.";        
        return 1;
    }

    ofstream fout("output.txt");
    if (!fout.is_open()) {
        cerr << "Error in opening/creating output.txt";
        delete_matrix(matrix, rows);
        return 1;
    }

    double** result = multiplication(matrix, rows); // Итоговая матрица, полученная умножением на саму себя
    write_matrix(fout, result, rows);    
    fout.close();

    delete_matrix(matrix, rows);
    delete_matrix(result, rows);
    return 0;    
}
