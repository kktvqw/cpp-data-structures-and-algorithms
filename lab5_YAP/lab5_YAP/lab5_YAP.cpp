// Автор: Котова Екатерина Антоновна
// Группа: 6105-010302D
// Вариант 9. Многочлен.

#include <iostream>
#include <fstream>
#include <cstring>
#include <cmath>
using namespace std;

// Очень маленькая константа для абсолютного сравнения двух чисел типа double
const double epsilon = 1e-9; 

class Polynomial {
private:
    double* coeffs;  // Коэффициенты
    int degree;      // Степень многочлена
    // coeffs[i] — коэффициент при x^i
    // coeffs[0] — свободный член, coeffs[degree] — старший коэффициент
    // Нулевой многочлен: degree = -1, coeffs = nullptr

    // Конструктор используется внутри класса для подготовки результата арифметических операций
    // explicit запрещает неявное преобразование 
    explicit Polynomial(int deg);

    // Метод для удаления нулевых старших коэффициентов
    Polynomial& compact();

public:
    Polynomial();                    // Конструктор по умолчанию
    Polynomial(int deg, double* c);  // Конструктор инициализации
    Polynomial(const Polynomial&);   // Конструктор копирования 
    ~Polynomial();                   // Деструктор

    // Операторы сравнения
    Polynomial& operator=(const Polynomial&);
    bool operator!=(const Polynomial&) const;
    bool operator==(const Polynomial&) const;
    bool operator<(const Polynomial&) const;
    bool operator<=(const Polynomial&) const;
    bool operator>(const Polynomial&) const;
    bool operator>=(const Polynomial&) const;

    // Арифметические операторы
    Polynomial operator+(const Polynomial&) const;     
    Polynomial operator*(double) const;
    Polynomial operator*(const Polynomial&) const;
    // Метод проверяет, является ли число корнем
    const char* isRoot(double x) const;
    // Метод добавляет коэффициент к указанной позиции
    Polynomial addCoef(double coef, int pos) const;

    // Перегрузка операторов ввода и вывода в поток
    friend istream& operator>>(istream&, Polynomial&);
    friend ostream& operator<<(ostream&, const Polynomial&);
};

// Конструктор по умолчанию, создает нулевой многочлен
Polynomial::Polynomial() : coeffs(nullptr), degree(-1) {}

// Конструктор инициализации
Polynomial::Polynomial(int deg, double* c) : Polynomial() {
    if (deg < 0 || !c) return;
    degree = deg;
    coeffs = new double[degree + 1];
    memcpy(coeffs, c, (degree + 1) * sizeof(double));
}

// Конструктор копирования, создаёт независимую копию другого многочлена
Polynomial::Polynomial(const Polynomial& other) : Polynomial() {
    if (other.degree < 0 || !other.coeffs) return;
    degree = other.degree;
    coeffs = new double[degree + 1];
    memcpy(coeffs, other.coeffs, (degree + 1) * sizeof(double));
}

// Конструктор инициализирует все коэффициенты нулями
Polynomial::Polynomial(int deg) : Polynomial() {
    if (deg < 0) return;

    degree = deg;
    coeffs = new double[degree + 1];
    for (int i = 0; i <= degree; ++i) coeffs[i] = 0.0;
}

// Деструктор
Polynomial::~Polynomial() { delete[] coeffs; }

// Метод удаляет нулевые старшие коэффициенты после арифметических операций/чтения
Polynomial& Polynomial::compact() {
    while (degree >= 0 && abs(coeffs[degree]) < epsilon) --degree;
    // Если многочлен оказался полностью нулевым, освобождаем память
    if (degree < 0) {
        delete[] coeffs;
        coeffs = nullptr;
    }

    return *this;
}

// Оператор присваивания
Polynomial& Polynomial::operator=(const Polynomial& p) {
    if (this != &p) {
        Polynomial temp(p);
        swap(coeffs, temp.coeffs); // Меняем указатели на массивы коэффициентов
        swap(degree, temp.degree); // Меняем степени
    }

    return *this;
}

bool Polynomial::operator!=(const Polynomial& other) const {
    if (degree != other.degree) return true;

    for (int i = 0; i <= degree; ++i) {
        if (abs(coeffs[i] - other.coeffs[i]) >= epsilon) return true;
    }

    return false;
}

// Оператор ==
bool Polynomial::operator==(const Polynomial& other) const { return !(*this != other); }

// Оператор <
bool Polynomial::operator<(const Polynomial& other) const {
    if (degree != other.degree) return degree < other.degree;

    for (int i = degree; i >= 0; --i) {
        if (abs(coeffs[i] - other.coeffs[i]) >= epsilon) return coeffs[i] < other.coeffs[i];
    }

    return false;
}

// Оператор >
bool Polynomial::operator>(const Polynomial& other) const { return other < *this; }

// Оператор <=
bool Polynomial::operator<=(const Polynomial& other) const { return !(other < *this); }

// Оператор >=
bool Polynomial::operator>=(const Polynomial& other) const { return !(*this < other); }

// Сложение двух многочленов
Polynomial Polynomial::operator+(const Polynomial& other) const {
    // Суммируем коэффициенты при одинаковых степенях
    if (degree < 0 || !coeffs) return other;
    if (other.degree < 0 || !other.coeffs) return *this;

    int result_deg = (degree > other.degree) ? degree : other.degree;
    Polynomial result(result_deg);

    // Добавляем коэффициенты первого многочлена
    for (int i = 0; i <= degree; ++i) result.coeffs[i] += coeffs[i];
    // Добавляем коэффициенты второго многочлена
    for (int i = 0; i <= other.degree; ++i) result.coeffs[i] += other.coeffs[i];

    return result.compact();
}

// Умножение многочлена на число
Polynomial Polynomial::operator*(double k) const {
    if (degree < 0 || !coeffs) return *this;

    Polynomial result(degree); 
    for (int i = 0; i <= degree; ++i) result.coeffs[i] = coeffs[i] * k;
    
    return result.compact();
}

// Умножение двух многочленов
Polynomial Polynomial::operator*(const Polynomial& other) const {
    if (degree < 0 || !coeffs) return Polynomial();
    if (other.degree < 0 || !other.coeffs) return Polynomial();

    Polynomial result(degree + other.degree); // Степень произведения = сумма степеней
    for (int i = 0; i <= degree; ++i) {
        for (int j = 0; j <= other.degree; ++j) {
            result.coeffs[i + j] += coeffs[i] * other.coeffs[j];
        }
    }

    return result;
}

// Проверка, является ли число x корнем многочлена
const char* Polynomial::isRoot(double x) const {
    if (degree < 0 || !coeffs) return "is not a root.";
    double result = coeffs[degree];  

    // Используем схему Горнера
    for (int i = degree - 1; i >= 0; --i) {
        // На каждом шаге умножаем на x и добавляем следующий коэффициент
        result = result * x + coeffs[i];
    }

    return (abs(result) < epsilon) ? "is a root." : "is not a root.";
}

// Добавление коэффициента c к степени x^pos
Polynomial Polynomial::addCoef(double c, int pos) const {
    if (pos < 0) return *this;

    if (degree < 0 || !coeffs) { // Текущий многочлен пустой
        Polynomial result(pos);
        result.coeffs[pos] = c;
        return result.compact();
    }

    if (pos <= degree) { // Указанная позиция существует в многчлене
        Polynomial result(*this);   
        result.coeffs[pos] += c;
        return result.compact();
    }
     
    // Позиция больше текущей степени, значит нужно расширить многочлен
    Polynomial result(pos);
    memcpy(result.coeffs, coeffs, (degree + 1) * sizeof(double));

    result.coeffs[pos] += c;    
    return result.compact();
}

// Ввод многочлена из потока
istream& operator>>(istream& in, Polynomial& p) {
    // Вид входного файла:
    // 1 строка: ключ
    // 2 строка: параметры для данного метода
    // 3 строка: коэффициенты многочлена 1 от старшего к младшему
    // 4 строка (опционально): коэффициенты многочлена 2 от старшего к младшему (в методах 3, 5)

    // Очищаем текущее состояние объекта перед чтением
    delete[] p.coeffs;
    p.coeffs = nullptr;
    p.degree = -1;

    // Пропускаем разделители
    int c;
    while ((c = in.peek()) != EOF && (c == ' ' || c == '\t' || c == '\n' || c == '\r')) in.get();
    if (c == EOF) return in;

    streampos start = in.tellg(); // Запоминаем позицию начала строки
    int cnt = 0;
    // Запоминаем предыдущий прочитанный символ.
    // Начальное значение — пробел, чтобы первое число в строке тоже
    // посчиталось как переход "разделитель -> неразделитель".
    int prev = ' ';
    while ((c = in.peek()) != EOF && c != '\n' && c != '\r') {
        // Если предыдущий символ был разделителем, а текущий — нет,
        // значит мы только что прочитали новое число
        if ((prev == ' ' || prev == '\t') && c != ' ' && c != '\t') ++cnt;
        prev = c;
        in.get();
    }
    
    // В строке не встретилось чисел, оставляем объект пустым
    if (!cnt) return in;

    // Метод сбрасывает все флаги ошибок потока, 
    // возвращая его в работоспособное состояние после неудачной операции ввода
    in.clear();
    // Метод перемещает указатель чтения в объекте fin на позицию 0 байт от начала файла,
    // то есть возвращает его в самое начало для повторного чтения содержимого
    in.seekg(start);

    p.degree = cnt - 1; // Степень = количество коэффициентов - 1
    p.coeffs = new double[cnt];

    // В файле коэффициенты записаны от старшего к младшему,
    // первое прочитанное число попадает в coeffs[cnt - 1]
    for (int i = 0; i < cnt; ++i) in >> p.coeffs[cnt - 1 - i];

    p.compact(); // Удаляем нулевые старшие коэффициенты
    // Пример: было введено 0 0 2 -> 2, то есть введен только свободный член

    return in;
}

// Вывод многочлена в поток
ostream& operator<<(ostream& out, const Polynomial& p) {
    if (p.degree < 0 || !p.coeffs) return out;

    for (int i = p.degree; i >= 0; --i) {
        if (i < p.degree) out << " ";
        out << p.coeffs[i];
    }

    return out;
}

int main() {
    ifstream fin("input.txt");
    if (!fin.is_open()) {
        cerr << "Error in opening input.txt. Try again." << endl;
        return 1;
    }

    int key;
    if (!(fin >> key)) {
        cerr << "Error in reading the key." << endl;
        return 1;
    }

    ofstream fout("output.txt");
    if (!fout.is_open()) {
        cerr << "Error in opening/creating output.txt. Try again." << endl;
        return 1;
    }

    switch (key) { 
        case 1: {
            // Проверка, является ли число корнем многочлена
            double x;
            if (!(fin >> x)) {
                fout << "Error in reading the input file. Try again." << endl;
                break;
            }

            Polynomial p;
            if (!(fin >> p)) {
                fout << "Error in reading polynomial." << endl;
                break;
            }

            fout << x << " " << p.isRoot(x);
            break;
        }

        case 2: {
            // Добавление коэффициента
            double coef;
            int pos;
            if (!(fin >> coef >> pos)) {
                fout << "Error in reading coefficient and position." << endl;
                break;
            }

            Polynomial p;
            if (!(fin >> p)) {
                fout << "Error in reading polynomial." << endl;
                break;
            }

            Polynomial result = p.addCoef(coef, pos);
            fout << result;
            break;
        }

        case 3: {
            // Сложение многочленов
            Polynomial p1, p2;
            if (!(fin >> p1 >> p2)) {
                fout << "Error in reading polynomials." << endl;
                break;
            }

            Polynomial result = p1 + p2;
            fout << result;
            break;
        }

        case 4: {
            // Умножение на константу
            double k;
            if (!(fin >> k)) {
                fout << "Error in reading the constant." << endl;
                break;
            }

            Polynomial p;
            if (!(fin >> p)) {
                fout << "Error in reading polynomial." << endl;
                break;
            }

            Polynomial result = p * k;
            fout << result;
            break;
        }

        case 5: {
            // Перемножение двух многочленов
            Polynomial p1, p2;
            if (!(fin >> p1 >> p2)) {
                fout << "Error in reading polynomials." << endl;
                break;
            }

            Polynomial result = p1 * p2;
            fout << result;
            break;
        }

        case 6: {
            // Демонстрация работы всех операторов сравнения
            Polynomial p1, p2;
            if (!(fin >> p1 >> p2)) {
                fout << "Error in reading polynomials." << endl;
                break;
            }

            fout << "p1 == p2: " << ((p1 == p2) ? "true" : "false") << endl;
            fout << "p1 != p2: " << ((p1 != p2) ? "true" : "false") << endl;
            fout << "p1 < p2: " << ((p1 < p2) ? "true" : "false") << endl;
            fout << "p1 <= p2: " << ((p1 <= p2) ? "true" : "false") << endl;
            fout << "p1 > p2: " << ((p1 > p2) ? "true" : "false") << endl;
            fout << "p1 >= p2: " << ((p1 >= p2) ? "true" : "false") << endl;
            break;
        }

        default:
            // Ключ не соответствует ни одному из опредленных методов
            fout << "Not found key." << endl;
            break;
    }
     
    fin.close();
    fout.close();
    return 0;
}

