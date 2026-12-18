#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <locale>

std::time_t Now()
{
    auto now = std::chrono::system_clock::now();
    return std::chrono::system_clock::to_time_t(now);
}

auto FormatTime(std::time_t time, bool is_utc_format)
{
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4996)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif

    return is_utc_format
               ? std::put_time(std::gmtime(&time), "%x %X")
               : std::put_time(std::localtime(&time), "%x %X");

#if defined(_MSC_VER)
#pragma warning(pop)
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
}

void log(std::ofstream &logFile, const std::string &message)
{
    if (logFile.is_open())
    {
        logFile << FormatTime(Now(), false) << " | " << message << "\n";
    }
}

bool proverka(const std::string &ip);

int main()
{
    std::ofstream logFile("log.txt");
    logFile.imbue(std::locale("ru_RU.UTF-8"));

    log(logFile, "opening file \"input.txt\"");
    std::ifstream file("iut.txt");
    if (!file.is_open())
    {
        std::cout << "Ошибка чтения файла\n";
        log(logFile, "error: could not open \"input.txt\"");
        log(logFile, "program has ended with code 1");
        logFile.close();
        return 1;
    }
    log(logFile, "file \"input.txt\" has been opened successfully");

    std::vector<std::string> ipv4;
    std::string ip;
    log(logFile, "reading words from \"input.txt\"");
    while (file >> ip)
    {
        log(logFile, "got word: \"" + ip + "\"");
        ipv4.push_back(ip);
    }
    file.close();
    log(logFile, "file \"input.txt\" closed");

    log(logFile, "validating IPv4 addresses");
    int size = ipv4.size();
    for (int i = size - 1; i >= 0; i--)
    {
        if (!proverka(ipv4[i]))
        {
            log(logFile, "invalid IP: \"" + ipv4[i] + "\"");
            ipv4.erase(ipv4.begin() + i);
        }
        else
        {
            log(logFile, "found valid IP: \"" + ipv4[i] + "\"");
        }
    }

    log(logFile, "opening file \"output.txt\"");
    std::ofstream outFile("output.txt");
    if (!outFile.is_open())
    {
        std::cout << "Ошибка создания output.txt\n";
        log(logFile, "error: could not open \"output.txt\"");
        log(logFile, "program has ended with code 1");
        logFile.close();
        return 1;
    }
    log(logFile, "file \"output.txt\" has been opened successfully");

    log(logFile, "writing result to \"output.txt\"");
    for (int i = 0; i < ipv4.size(); i++)
    {
        outFile << ipv4[i] << "\n";
    }
    outFile.close();
    log(logFile, "file \"output.txt\" closed");

    log(logFile, "program has ended with code 0");
    logFile.close();
    return 0;
}

bool proverka(const std::string &ip)
{
    if (ip.empty() || ip.back() == '.')
        return false;

    std::stringstream potok(ip);
    std::string part;
    int count = 0;
    while (getline(potok, part, '.'))
    {
        count++;
        if (part.empty() || count > 4)
            return false;

        for (int i = 0; i < part.size(); i++)
        {
            if (!isdigit(static_cast<unsigned char>(part[i])))
                return false;
        }

        if (part.size() > 1 && part[0] == '0')
            return false;
        if (part.size() > 3)
            return false;

        int num = std::stoi(part);
        if (num < 0 || num > 255)
            return false;
    }
    return count == 4;
}
