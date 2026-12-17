// =================================================================================================
// Автор: Котова Екатерина Антоновна
// Группа: 6105-010302D
// Дата: 28.03.2026
// Вариант: 20
// Описание: Программа реализует пирамидальную сортировку (Heap),
//           сортировку вставками (Insertion) для двусвязного нециклического списка.
// =================================================================================================
#include <iostream>
#include <fstream>
using namespace std;

// Структура: list
// Описание: Узел двусвязного нециклического списка
struct list {
    double value;      // Значение, хранимое в узле
    list* prev;        // Указатель на предыдущий узел
    list* next;        // Указатель на следующий узел
};

// =================================================================================================
// Функция: push_element
// Цель: Добавить новый элемент в конец двусвязного списка
// Параметры: 
//          - head(list*&): ссылка на указатель на первый элемент списка
//          - tail(list*&): ссылка на указатель на последний элемент списка
//          - val(double): значение, которое нужно добавить в список
// Возвращает: ничего (void)
// =================================================================================================
void push_element(list*& head, list*& tail, double val)
{
    list* new_node = new list; // Выделение памяти под новый узел
    // Инициализация полей нового узла
    new_node->value = val; 
    new_node->next = nullptr;
    new_node->prev = tail;
    // Связывание нового узла с существующим списком
    if (tail) tail->next = new_node; // Связываем старый хвост с новым узлом, если список не пуст
    else head = new_node; // Если список пустой, то новый узел становится головой

    tail = new_node; // Обновление указателя на хвост списка
}

// =================================================================================================
// Функция: clear_list
// Цель: Освободить память, занятую всеми элементами двусвязного списка
// Параметры: 
//          - head(list*&): ссылка на указатель на первый элемент списка
//          - tail(list*&): ссылка на указатель на последний элемент списка
// Возвращает: ничего (void)
// =================================================================================================
void clear_list(list*& head, list*& tail)
{
    while (head) {
        list* temp = head; // Сохранение указателя на текущий узел
        head = head->next; // Переход к следующему узлу
        delete temp;       // Освобождение памяти для текущего узла
    }
    tail = nullptr;        // Обнуление указателя на хвост
}

// =================================================================================================
// Функция: get_node
// Цель: Получить указатель на узел списка по его индексу
// Параметры: 
//          - head(list*): указатель на первый элемент списка
//          - idx(int): индекс искомого элемента
// Возвращает: указатель на узел с заданным индексом (list*) 
//          или nullptr, если индекс выходит за границы 
// =================================================================================================
list* get_node(list* head, int idx)
{
    list* current = head;
    for (int i = 0; i < idx && current; i++) {
        current = current->next;
    }
    return current;
}

// =================================================================================================
// Функция: swap_nodes
// Цель: Поменять местами два узла в двусвязном списке путём перенаправления указателей
// Параметры: 
//          - head(list*&): ссылка на указатель на первый элемент списка
//          - tail(list*&): ссылка на указатель на последний элемент списка
//          - list1(list*): указатель на первый узел 
//          - list2(list*): указатель на второй узел
// Возвращает: ничего (void)
// =================================================================================================
void swap_nodes(list*& head, list*& tail, list* list1, list* list2)
{
    if (list1 == list2) return;
    
    // Проверка, что list1 находится раньше list2 в списке
    list* temp = head;
    // Поиск узла, который встретится первым
    while (temp != list1 && temp != list2) temp = temp->next;
    if (temp == list2) {        // Если list2 встретился раньше,
        list* swap = list1;     // меняем list2 и list1 местами
        list1 = list2;
        list2 = swap;
    }
    // Теперь list1 гарантированно находится раньше list2 в списке

    // Сохранение указателей на соседей обоих узлов
    list* prev1 = list1->prev;
    list* next1 = list1->next;
    list* prev2 = list2->prev;
    list* next2 = list2->next;

    // Если узлы являются соседними: list1 -> list2
    if (next1 == list2) {
        list1->prev = list2;    // list1 теперь после list2
        list1->next = next2;    // list1 указывает на бывшего соседа list2 справа
        list2->prev = prev1;    // list2 теперь перед list1
        list2->next = list1;    // list2 указывает на list1

        // Обновление указателей левого соседа
        if (prev1) prev1->next = list2; 
        else head = list2;
        // Обновление указателей правого соседа
        if (next2) next2->prev = list1;
        else tail = list1;
    }
    // Узлы не являются соседними
    else {
        // Перенаправление указателей list1
        list1->prev = prev2;
        list1->next = next2;
        // Перенаправление указателей list2
        list2->prev = prev1;
        list2->next = next1;

        // Обновление указателей соседей list1
        if (prev1) prev1->next = list2;
        else head = list2;

        if (next1) next1->prev = list2; // Если у list1 был правый сосед

        // Обновление указателей соседей list2
        if (prev2) prev2->next = list1;
        else head = list1;

        if (next2) next2->prev = list1; // Если у list2 был правый сосед
        else tail = list1;
    }
}

// =================================================================================================
// Функция: heapify
// Цель: Просеить элементы вниз, чтобы каждый родитель был больше потомков
// Параметры: 
//          - head(list*&): ссылка на указатель на первый элемент списка
//          - tail(list*&): ссылка на указатель на последний элемент списка
//          - size(int): количество элементов, участвующих в сортировке
//          - idx(int): индекс элемента, с которого начинается просеивание
// Возвращает: ничего (void)
// =================================================================================================
void heapify(list*& head, list*& tail, int size, int idx)
{
    int largest = idx;          // Предположение, что родитель - наибольший
    int left = 2 * idx + 1;     // Индекс левого потомка
    int right = 2 * idx + 2;    // Индекс правого потомка

    // Получение указателей на узлы по индексам
    list* node = get_node(head, idx);
    list* node_left = get_node(head, left);
    list* node_right = get_node(head, right);
    list* node_largest = node;  // Указатель на наибольший узел

    // Сравнение с левым потомком
    if (left < size && node_left->value > node_largest->value) {
        largest = left;
        node_largest = node_left;
    }
    // Сравнение с правым потомком
    if (right < size && node_right->value > node_largest->value) {
        largest = right;
        node_largest = node_right;
    }
    // Если родитель не является наибольшим, меняем узлы местами и продолжаем просеивание вниз
    if (largest != idx) {
        swap_nodes(head, tail, node, node_largest);
        heapify(head, tail, size, largest);
    }
}

// =================================================================================================
// Функция: HeapSort
// Цель: Отсортировать двусвязный список по возрастанию методом пирамидальной сортировки
// Параметры: 
//          - head(list*&): ссылка на указатель на первый элемент списка
//          - tail(list*&): ссылка на указатель на последний элемент списка
//          - size(int): количество элементов, участвующих в сортировке
// Возвращает: ничего (void)
// =================================================================================================
void HeapSort(list*& head, list*& tail, int size)
{
    // Построение кучи
    for (int i = size / 2 - 1; i >= 0; i--) {
        heapify(head, tail, size, i);
    } // После цикла head указывает на максимальный элемент

    for (int i = size - 1; i > 0; i--) {
        list* first = head;
        list* last = get_node(head, i);
        // Меняем максимум с последним элементом
        // Теперь максимум находится на позиции i 
        swap_nodes(head, tail, first, last);
        // Восстановление свойства кучи для оставшихся i элементов, новый корень просеивается вниз
        heapify(head, tail, i, 0);
    }
}

// =================================================================================================
// Функция: InsertionSort
// Цель: Отсортировать двусвязный список по возрастанию методом вставок
// Параметры: 
//          - head(list*&): ссылка на указатель на первый элемент списка
//          - tail(list*&): ссылка на указатель на последний элемент списка
// Возвращает: ничего (void)
// =================================================================================================
void InsertionSort(list*& head, list*& tail)
// Алгоритм перебирает элементы слева направо, каждый элемент отцепляется
// и вставляется на своё место в уже отсортированной части списка
{
    if (head == nullptr || head->next == nullptr) return;

    list* current = head->next;
    // Проход по всем элементам неотсортированной части
    while (current) {
        // Сохранение указателя на следующий элемент до возможного перемещения current
        list* next_node = current->next;
        // Поиск позиции для вставки
        // Проход влево, пока встречаются элементы больше current
        list* position = current->prev;

        while (position && position->value > current->value) {
            position = position->prev;
        } // position указывает на элемент, после которого нужно вставить current
        // Если position == nullptr, то current нужно вставить в самое начало

        // Если position == current->prev, элемент уже на своём месте
        if (position != current->prev) {
            // Связывание левого соседа current с правым соседом
            if (current->prev) current->prev->next = current->next;
            else head = current->next;

            // Связывание правого соседа current с левым соседом
            if (current->next) current->next->prev = current->prev;
            else tail = current->prev;

            current->prev = nullptr;
            current->next = nullptr;

            if (!position) {
                // Вставка в начало списка
                current->next = head;
                current->prev = nullptr;
                head->prev = current;
                head = current;
            }
            else {
                // Вставка после position
                current->next = position->next;
                current->prev = position;

                // Обновление указателей соседей
                if (position->next) position->next->prev = current; // Правый сосед ссылается на current
                else tail = current;
                
                position->next = current;  // position указывает на current справа
            }
        }
        // Переход к следующему элементу неотсортированной части
        current = next_node;
    }
}

// =================================================================================================
// Функция: write_result
// Цель: Записать отсортированный список в выходной файл
// Параметры: 
//          - fout(ofstream&): ссылка на поток вывода в файл
//          - head(list*): указатель на первый элемент списка
//          - size(int): количество элементов, участвующих в сортировке
// Возвращает: ничего (void)
// =================================================================================================
void write_result(ofstream& fout, list* head, int size)
{
    fout << size;
    for (list* p = head; p; p = p->next) {
        fout << " " << p->value;
    }
}

int main()
{
    ifstream fin("input.txt");    
    if (!fin.is_open()) {
        cerr << "Error in opening input.txt";
        return 1;
    }

    // Чтение типа сортировки (первая цифра в исходном файле)
    int type_of_sort;
    fin >> type_of_sort;
    if (type_of_sort != 0 && type_of_sort != 1) {
        cerr << "Invalid data in input.txt. Try again.";
        return 1;
    }

    list* head = nullptr;   // Указатель на голову списка 
    list* tail = nullptr;   // Указатель на хвост списка
    int size = 0;           // Счётчик количества элементов

    double val;
    // Чтение всех чисел из файла и построение списка
    while(fin >> val) {
        push_element(head, tail, val);
        size++;
    }
    fin.close();       

    switch (type_of_sort) {
    case 0: 
        // Пирамидальная сортировка
        HeapSort(head, tail, size);
        break;
    case 1:
        // Сортировка вставками
        InsertionSort(head, tail);
        break;
    }

    // Запись результата
    ofstream fout("output.txt");
    if (!fout.is_open()) {
        cerr << "Error in opening/creating output.txt";
        clear_list(head, tail);
        return 1;
    }

    write_result(fout, head, size);
    fout.close();

    clear_list(head, tail); // Освобождение памяти, удаление всех узлов списка
    return 0;
}

