#include <iostream>
#include<vector>
#include<algorithm>
using namespace std;

vector<vector<int>>a(3,vector<int>(1005,0));
int caculate(int a,int b,int c)
{
  if(a==b && b==c) return 200;
  else if(a==b || b==c ||a==c) return 100;
  else if(a==b-1 && b==c-1) return 100;
  else if (max((a,b),c)+min((a,b),c)==2*a|| max((a,b),c)+min((a,b),c)==2*b||max((a,b),c)+min((a,b),c)==2*c) return 100;
  else return 0;
}
int main()
{
  
  int n;
  cin>>n;
  //三个转轮赋值
  for(int i=0;i<3;i++)
    for(int j=0;j<n;j++)
    {
      int value;
      cin>>value;
      a[i][j]=value;
    }

    int time,ans=0;
    cin>>time;
    int a1=0,a2=0,a3=0;
    for(int i=0;i<time;i++)
      for(int j=0;j<3;j++)
      {
        int change1,change2,change3;
        cin>>change1>>change2>>change3;
        a1=(a1+change1)%4;
        a2=(a2+change1)%4;
        a3=(a3+change1)%4;
        ans+=caculate(a1,a2,a3);
      }
    cout<<ans;
  return 0;
}