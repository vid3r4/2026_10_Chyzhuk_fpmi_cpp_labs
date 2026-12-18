#include <iostream>
#include <string>
#include <vector>
#include <sstream>
bool proverka(const std::string& ip);

int main()
{
    std::string stroka;
    std::vector<std::string> ipv4;
    std::getline(std::cin, stroka);
    std::stringstream potok(stroka);
    std::string ip;
    while(potok >> ip)
    {
        ipv4.push_back(ip);
    }
    int size = ipv4.size();
    for(int i = size-1;i >= 0;i--)
    {
        if(!proverka(ipv4[i]))
        {
            ipv4.erase(ipv4.begin()+i);
        }
    }
    for(int i = 0;i < ipv4.size(); i++)
    {
        std::cout << ipv4[i]<<std::endl;
    }

}

bool proverka(const std::string& ip)
{
    std::stringstream potok(ip);
    std::string part;
    int count = 0;
    while(getline(potok, part, '.'))
    {
        count++;

        if(part.empty() || count>4) return false;

        for (int i = 0;i < part.size(); i++)
        {
            if(!isdigit(part[i])) return false;
        }

        if(part.size()>1 && part[0] == '0') return false;

        if (part.size() > 3) return false;

        int num = std::stoi(part);
        if(num < 0 || num > 255) return false;
    }
    return count == 4;
}