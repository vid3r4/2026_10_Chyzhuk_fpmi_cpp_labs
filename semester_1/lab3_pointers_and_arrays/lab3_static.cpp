
#include <iostream>
// solve task with usage of
// dymanic arrays
using std::cin;
using std::cout;
const size_t MAX = 100000;
void proverka(int size);
int uslovie(int size);
void vivod(int size);
int arr[MAX];

int main()
{

    int size;
    int chislo, element;

    cout << "Введите размер массива\n";
    cin >> size;

    proverka(size);

    int normchisla = uslovie(size);
    vivod(size);

    return 0;
}

void proverka(int size)
{

    if (!(size)) // Проверка на правильность ввода (тип данных)
    {
        cout << "Error\n";
        std::exit(-1);
    }
    if (size < 1) // Проверка на правильность ввода (размер массива больше 0)
    {
        cout << "Размер массива должен быть больше 0\n";
        std::exit(-1);
    }

    if (size == 1) // Если размер массива 1 то выводится (Введите элемент массива) иначе (Введите элементы массива)
    {
        cout << "Введите элемент массива\n";
    }
    else if (size > 1)
    {
        cout << "Введите элементы массива\n";
    }
    if (size > MAX)
    {
        cout << "Размер массива не должен превышать " << MAX << "\n";
        std::exit(-1);
    }
}

int uslovie(int size)
{
    int summa = 0;
    int normchisla = 0;
    int element, chislo;
    for (int i = 0; i < size; i += 1) // Цикл: ввод элементов,перевод в двоичную систему,проверка чисел по условию(количество единиц должно быть нечетным) и считаем количество чисел удовлетворяющих условию
    {

        //cin >> element; // Оригинальный элемент массива
        if (!(cin >> element))
        {
            cout << "Элементы массива должны быть числами!\n";
            std::exit(-1);
        }
        chislo = element;  // Копия элемента
        summa = 0;         // Обнуляем сумму чтобы считалась отдельно для каждого элемента
        while (chislo > 0) // Перевод в двоичную систему
        {
            summa += chislo % 2;
            chislo = chislo / 2;
        }
        if ((summa % 2 == 0)) // Если сумма делится на 2 без остатка то количество единиц элемента в двоичной системе четное(если нет то просто пропускаем это число)
        {
            arr[normchisla] = element; // Записываем нужное число в ячейку
            normchisla += 1;           // Счетчик чисел удовлетворяющих условию
        }
    }
    for (int i = normchisla; i < size; i += 1) // Оставшееся место в массиве заполняем нулями по условию задачи
    {
        arr[i] = 0;
    }
    return normchisla;
}

void vivod(int size)
{

    cout << "Вывод\n";

    for (int i = 0; i < size; i += 1) // Вывод элементов массива согласно условию
    {

        cout << arr[i] << " ";
    }
    cout << "\n";
}