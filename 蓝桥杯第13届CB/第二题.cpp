#include <iostream>
#include <string>
using namespace std;
int ans=0;
bool isshunzi(string a)
{
  for(int i=0;i<=5;i++)
  {
    if(a[i]==a[i+1]-1 && a[i]==a[i+2]-2) return true;
  }

  return false;
}

int main()
{
  int month[12]={31,28,31,30,31,30,31,31,30,31,30,31};
  string a="2022";
  for(int i=1;i<=12;i++)
  {
    a="2022";
    if(i<10) a=a+"0"+to_string(i);
    else {
        a=a+to_string(i);
    }
    for(int j=1;j<=month[i-1];j++)
    {
      string b=a;
      if(j<10) b=b+"0"+to_string(j);
      else b=b+to_string(j);
      cout<<b<<endl;
      if(isshunzi(b)) ans++;
    }
  }
  cout<<ans;
  return 0;
}