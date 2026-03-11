#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
vector<vector<int>>plane(20,vector<int>(3,0));
vector<int>vis(10,0);
bool dfs(int time,int num,int target,vector<vector<int>>&plane)
{
    if(num==target){
      return true;
    }
    else{
      for(int i=0;i<target;i++)
      {
        if(vis[i]==1)continue;
        if(vis[i]==0 && plane[i][0]+plane[i][i]<time){
            vis[i]=1;
          time=max(time,plane[i][0]);
            if(dfs(time,num+1,target,plane)) return true;
        }
      }
      return false;
    }
}
int main()
{
  int n;
  cin>>n;
  for(int i=0;i<n;i++)
  {
    int t;
    cin>>t;
    for(int j=0;j<t;j++)
    {
      
      int T,D,L;
      cin>>T>>D>>L;
      plane[j][0]=T;
      plane[j][1]=D;
      plane[j][2]=L;
      
    }
    if (dfs(0,0,t,plane)){
        cout<<"YES"<<endl;
      }
      else{
        cout<<"NO"<<endl;
      }
  }
  return 0;
}