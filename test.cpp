#include <iostream>
#include <cmath>
using namespace std;
typedef long long ll;
int main()
{
  // 请在此输入您的代码
  int n;
  cin>>n;
  for(int i=0;i<n;i++)
  {
    int flag=1;
    ll value;
    cin>>value;
  ll a=sqrt(value);
  cout<<a<<endl;
  if(a*a==value) flag=0;
  else{
    for(int b=1;b<a;b++)
    {
    if((a-b)*(a+b)==value)
    {
      flag=0;
      break;
    }
   }
  }
  cout<<flag<<endl;
  if(flag==1) cout<<"NO"<<endl;
  else{
    cout<<"YES"<<endl;
  }
}
}