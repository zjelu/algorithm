#include <iostream>
#include <vector>
using namespace std;
typedef long long ll;
int main()
{
  // 请在此输入您的代码
  int N;
  cin>>N;
  vector<vector<ll>>dp(N+1,vector<ll>(3,0));
  dp[1][0]=1;
  dp[2][0]=2;
 
  dp[1][1]=1;
  dp[1][2]=1;

  for(int n=3;n<=N;n++){
  dp[n][0]=dp[n-1][0]+dp[n-2][0]+dp[n-2][1]+dp[n-2][2];
  dp[n][1]=dp[n-1][2]+dp[n-1][0];
  dp[n][2]=dp[n-1][1]+dp[n-1][0];
  }
  cout<<dp[N][0]<<endl;
  return 0;
}