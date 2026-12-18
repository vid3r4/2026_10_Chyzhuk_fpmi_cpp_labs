#include <iostream>

int main()
{
    int razmer;
    std::cin >> razmer;

    int matrix[razmer][razmer] = {0};

    for (int row = 0; row < razmer; ++row)
        for (int col = 0; col < razmer; ++col)
        {
            matrix[row][col] = std::abs(row - col);
        }
    for (int row = 0; row < razmer; ++row)
    {
        for (int col = 0; col < razmer; ++col)

            std::cout << matrix[row][col] << "\t";

        std::cout << '\n';
    }

    int sumVerh = 0, sumNiz = 0, sumLevo = 0, sumPravo = 0;

    for (int row = 0; row < razmer; ++row)
        for (int col = 0; col < razmer; ++col)
            if (row < col && row + col < razmer - 1)
                sumVerh += matrix[row][col];
            else if (row > col && row + col > razmer - 1)
                sumNiz += matrix[row][col];
            else if (row > col && row + col < razmer - 1)
                sumLevo += matrix[row][col];
            else if (row < col && row + col > razmer - 1)
                sumPravo += matrix[row][col];
    std::cout << "Сумма чисел в области сверху = " << sumVerh << ";" << '\n';
    std::cout << "Сумма чисел в области снизу = " << sumNiz << ";" << '\n';
    std::cout << "Сумма чисел в области справа = " << sumLevo << ";" << '\n';
    std::cout << "Сумма чисел в области слева = " << sumPravo << "." << '\n';

    return 0;
}