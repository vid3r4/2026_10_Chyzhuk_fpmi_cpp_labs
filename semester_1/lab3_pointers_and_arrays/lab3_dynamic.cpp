#include <iostream>
#include <vector>


using std::cin;
using std::cout;

void proverka(int size);
void sort(std::vector<int>& arr);

int main() {
    int size;
    cout << "Введите размер массива\n";
    
    if (!(cin >> size)) { 
        cout << "Error\n";
        std::exit(-1);
    }

    proverka(size);

    std::vector<int> arr(size);

    for (int i = 0; i < size; i++) {
        if (!(cin >> arr[i])) {
            cout << "Error\n";
            std::exit(-1);
        }
    }

    sort(arr);

    return 0;
}

void proverka(int size) {
    if (size < 1) //Проверка на правильность ввода (размер массива больше 0)
    { 
        cout << "Размер массива должен быть больше 0\n";
        std::exit(-1);
    }
}

void sort(std::vector<int>& arr) {
    int min = arr[0];
    int max = arr[0];
    int size = arr.size();
    
    for (int i = 1; i < size; i++) {
        if (min > arr[i]) {
            min = arr[i];
        }
        if (max < arr[i]) {
            max = arr[i];
        }
    }
    
    int psize = max - min + 1;
    std::vector<int> podschet(psize, 0);
    
    for (int i = 0; i < size; i++) {
        int index = arr[i] - min;
        podschet[index]++;
    }

    for (int k = 1; k <= size; ++k) // Идем с конца массива подсчета к началу, чтобы сразу найти макс число
    {       
        for (int i = psize - 1; i >= 0; --i) {
            if (podschet[i] == k) {
                std::cout<< (i + min)<< std::endl;
                return;
            }//Массив в подсчете уже отсортирован и если мы идем с конца и находим элемент с нужной кратностью то он будет самым болшим среди чисел с такой же кратностью
        }
    }
}
