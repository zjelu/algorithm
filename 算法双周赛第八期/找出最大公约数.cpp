#include <iostream>
#include<vector>
#include<algorithm>
using namespace std;
int main()
{
  // 请在此输入您的代码
  int N;
  cin>>N;
  vector<int>src(N,0);//记录原数组
  vector<int>cnt(N,0);//记录频数
  int maxvalue=0;
  for(int i=0;i<N;i++)
  {
    cin>>src[i];
    cnt[src[i]]++;
    maxvalue=max(maxvalue,src[i]);
  }
  vector<int>select;
  for(int i=maxvalue;i>=1;i--)//gcd为i
  {
    select.clear();
    for(int j=i;j<=maxvalue;j+=i)//遍历i,2i,3i
    {
      if(cnt[j]>0){
      for(int k=0; k < cnt[j] && select.size() < 3; k++) {
        select.push_back(j);
      }
      }
    }
    if(select.size()>=3) break;
  }
  for(int k=0;k<3;k++)
  {
    cout<<select[k]<<(k==2 ? "":" ");
  }

  return 0;
}