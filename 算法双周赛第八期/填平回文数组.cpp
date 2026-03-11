#include <iostream>
#include <vector>
#include <cmath>
using namespace std;
typedef long long ll;
int main()
{
  // 请在此输入您的代码
  int n;
  cin>>n;
  vector<ll>src(n,0);
  vector<ll> huiwen((n+1)/2,0);
  for(int i=0;i<n;i++)
  {
    cin>>src[i];
  }

  for(int i=0;i<(n+1)/2;i++)
  {
    huiwen[i]=src[i]-src[n-1-i];
  }
  ll result=0;
  for(int i=(n+1)/2-1;i>=0;i--)
  {
    if(huiwen[i]==0) continue;
    else{
      result+=abs(huiwen[i]);
      if(i!=0){
        if(huiwen[i]*huiwen[i-1]>0)
        {
        if( huiwen[i-1]>0) huiwen[i-1]-=min(huiwen[i],huiwen[i-1]);
        if( huiwen[i-1]<0) huiwen[i-1]-=max(huiwen[i],huiwen[i-1]);
        }
      }
    }
  }
  cout<<result;

  return 0;
}