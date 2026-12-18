#include <iostream>
    using std::cout;
    using std::cin;
    int func (int a,int b);

int main()
{
    
    int a,b;
    cout<<"Введите a и b\n";
    
    while(!(cin>>a>>b))
    {
        cout<<"\033[31m"<<"a и b ЧИСЛА!(Максимальное допустимое значение = 2147483647,минимальное = -2147483648)\n"<<"\033[0m";
        cout<<"Введите a и b\n";
        std::cin.clear();
        std::cin.ignore();
    }
    func (a,b);
    
return 0;
}

int func (int a,int b)
{

    int c;
  if (a<1)
   {
    a = 1;
   }
   
     for(int i = a; (c=(1 << i) - 1) <= b; i += 1)
    {
        
        if(c == 0)
        {
            break;
        }
        cout<<c<<" ";
        
        
    }
    cout<<"\n";
return 0;
}