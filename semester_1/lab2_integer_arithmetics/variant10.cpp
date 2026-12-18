#include <iostream>
int main()
{
    using std::cout;
    using std::cin;
    int a,b,c;
    cout<<"Введите a и b\n";
    
    while(!(cin>>a>>b))
    {
        cout<<"\033[31m"<<"a и b ЧИСЛА!(Максимальное допустимое значение = 2147483647,минимальное = -2147483648)\n"<<"\033[0m";
        cout<<"Введите a и b\n";
        std::cin.clear();
        std::cin.ignore();
    }
   if (a<1)
   {
    a = 1;
   }
   
     for(int i = 1; (c=(1 << i) - 1) <= b; i += 1)
    {
        if (c >= a)
        {
        cout<<c<<" ";
        }
          if(c == 0)
        {
            break;
        }
    }
    

    
    cout<<"\n";
return 0;
}
