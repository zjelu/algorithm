#include <iostream>
#include <vector>
using namespace std;
vector<int>map;
long long result=0;
void dfs(int i,int j,int fai,int faj,vector<int>&map,int N)
{
  if(i==N && j==1) result++;
  else{
    if(j<=map[i-1]){
    
    if(i<N) dfs(i+1,j,i,j,map,N);
    if(j-1<=map[i-1] && j-1!=faj && j-1>0) dfs(i,j-1,i,j,map,N);
    if(j+1<=map[i-1] && j+1!=faj) dfs(i,j+1,i,j,map,N);
    }
  }
}
int main()
{
  // 请在此输入您的代码
  int N;
  cin>>N;
  for(int i=0;i<N;i++)
  {
    int value;
    cin>>value;
    map.push_back(value);
  }
  dfs(1,1,0,0,map,N);
  int answer=result%998244353;
  cout<<answer<<endl;
  return 0;
}