#include <iostream>
#include<vector>
#include<cstring>
using namespace std;
int ans=0;
int di[]={0,1,0,-1,1,1,-1,-1};
int dj[]={1,0,-1,0,1,-1,1,-1};
vector<vector<int>>vis(100,vector<int>(100,0));
void dfsland(int i,int j,vector<vector<int>>maap)
{
  for(int k=0;k<4;k++)
  {
    int newi=i+di[k];
    int newj=j+dj[k];
    if(newi>=0 && newi<maap.size() && newj>=0 && newj<maap[0].size()&& maap[newi][newj]==1 && !vis[newi][newj])
    {
      vis[newi][newj]=1;
      dfsland(newi,newj,maap);
    }
  }
}

void dfsocean(int i,int j,vector<vector<int>>maap)
{
  for(int i=0;i<8;i++)
  {
    int newi=i+di[i];
    int newj=j+dj[j];
    if(newi>=0 && newi<maap.size() && newj>=0 && newj<maap[0].size()&& maap[newi][newj]==1 && !vis[newi][newj])
    {
      ans++;
      vis[newi][newj]=1;
      dfsland(newi,newj,maap);
    }
    if(newi>=0 && newi<maap.size() && newj>=0 && newj<maap[0].size()&& maap[newi][newj]==0 && !vis[newi][newj])
    {
      vis[newi][newj]=1;
      dfsocean(newi,newj,maap);
    }
  }
}

int main()
{
  // 请在此输入您的代码
  int T;
  cin>>T;
  for(int i=0;i<T;i++)
  {
    int M,N;
    cin>>M>>N;
    vector<vector<int>>maap(M+2,vector<int>(N+2,0));
    ans=0;
    //memset(vis,0,sizeof(vis));
    for(int j=1;j<M+1;j++)
      for(int k=1;k<N+1;k++)
      {
        cin>>maap[j][k];
      }
    dfsocean(0,0,maap);
    cout<<ans<<endl;
  }
  return 0;
}