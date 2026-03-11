#include <iostream>
using namespace std;

bool isgoodnumber(int i)
{
  int wei=1;
  while(i>0){
  if(wei%2==1)
  {
    if(((i%10)%2)!=1) return false;
    wei++;
  }
  else if(wei%2==0)
  {
    if(((i%10)%2)!=0) return false;
    wei++;
  }
  i/=10;
  }
  return true;
}
int main()
{
  // 请在此输入您的代码
  int n;
  cin>>n;
  int result=0;
  for(int i=1;i<=n;i+=2)
  {
    if(isgoodnumber(i)) result++;
  }
    cout<<result<<endl;
  return 0;
}