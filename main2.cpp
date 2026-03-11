#include<iostream>
using namespace std;

int reverse(int n)
{
    int reverse_val=0;
    while(n>0)
    {
    int a=n%10;
    n/=10;
    reverse_val=reverse_val*10+a;
    }

    return reverse_val;
}

int numberofwei(int n)
{
    int k=0,mask=1;
    while(n>0)
    {
    n/=10;
    k++;
    mask=mask*10;
    }
    mask=mask/10;
    return mask;
}

int main()
{
    int num,result;
   cin>>num;

    for(int i=0;i<num;i++)
    {
        int value,m=numberofwei(value);
        cin>>value;
        
        for(int j=m;j<value+2;j++)
        {
            if (reverse(j)>value) break;
            result=j;
        }
          cout<<result<<endl;
    }
}
  
