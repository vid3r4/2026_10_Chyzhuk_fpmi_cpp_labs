#include "Playlist.h"
#include <iostream>
#include <limits>
#include <string>

void printMenu()
{
    std::cout << "\n=== Музыкальный стриминговый сервис ===\n"
              << "1. Добавить трек в основной плейлист\n"
              << "2. Включить трек по номеру (индексу)\n"
              << "3. Перемотать на N треков вперед/назад\n"
              << "4. Поменять два трека местами\n"
              << "5. Добавить трек в начало очереди 'Играть далее'\n"
              << "6. Добавить трек в конец очереди 'Играть далее'\n"
              << "7. Включить следующий трек\n"
              << "8. Удалить трек из истории по ID\n"
              << "9. Сохранить историю в файл вручную\n"
              << "0. Выход\n"
              << "Выберите действие: ";
}

int main()
{
    size_t maxHistory = 50;
    size_t saveStep = 5;

    std::cout << "Введите лимит истории (M): ";
    std::cin >> maxHistory;
    std::cout << "Введите шаг автосохранения в файл (K): ";
    std::cin >> saveStep;

    MusicManager player(maxHistory, saveStep);

    int choice = -1;
    while (choice != 0)
    {
        printMenu();
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка ввода. Введите число.\n";
            continue;
        }

        try
        {
            if (choice == 1 || choice == 5 || choice == 6)
            {
                std::string title;
                std::string singers;
                double duration = 0.0;

                std::cout << "Название трека: ";
                std::getline(std::cin >> std::ws, title);

                std::cout << "Исполнитель(и): ";
                std::getline(std::cin >> std::ws, singers);

                std::cout << "Длительность (в секундах): ";
                std::cin >> duration;

                uint64_t id = 0;
                if (choice == 1)
                {
                    id = player.addToPlaylist(title, singers, duration);
                    std::cout << "Добавлено в плейлист. Присвоен ID: " << id << '\n';
                }
                else if (choice == 5)
                {
                    id = player.playNext(title, singers, duration);
                    std::cout << "Добавлено в начало очереди. Присвоен ID: " << id << '\n';
                }
                else
                {
                    id = player.addToQueue(title, singers, duration);
                    std::cout << "Добавлено в конец очереди. Присвоен ID: " << id << '\n';
                }
            }
            else if (choice == 2)
            {
                size_t index = 0;
                std::cout << "Введите индекс трека (с 0): ";
                std::cin >> index;
                player.playTrackByIndex(index);
            }
            else if (choice == 3)
            {
                int offset = 0;
                std::cout << "Введите смещение (+N вперед, -N назад): ";
                std::cin >> offset;
                player.skipTracks(offset);
            }
            else if (choice == 4)
            {
                size_t idx1 = 0;
                size_t idx2 = 0;
                std::cout << "Введите два индекса через пробел: ";
                std::cin >> idx1 >> idx2;
                player.swapTracks(idx1, idx2);
                std::cout << "Треки поменяны местами.\n";
            }
            else if (choice == 7)
            {
                player.playNextAvailable();
            }
            else if (choice == 8)
            {
                uint64_t id = 0;
                std::cout << "Введите ID трека для удаления из истории: ";
                std::cin >> id;
                player.removeFromHistory(id);
                std::cout << "Запрос на удаление выполнен.\n";
            }
            else if (choice == 9)
            {
                player.saveHistoryToFile("history.txt");
                std::cout << "История сохранена в history.txt\n";
            }
            else if (choice == 0)
            {
                std::cout << "Выход из программы.\n";
            }
            else
            {
                std::cout << "Неизвестная команда.\n";
            }
        }
        catch (const std::exception& e)
        {
            std::cout << "Ошибка: " << e.what() << '\n';
        }
    }

    return 0;
}
