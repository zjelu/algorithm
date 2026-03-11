#include <iostream>
#include<vector>
#include<algorithm>
using namespace std;
int main()
{
 
 int n;
 cin>>n;
 vector<int>dp(10,0);
 vector<int>array(n,0);
 for(int i=0;i<n;i++)
 {
  cin>>array[i];
  int first=array[i];
 while(first>10)
 {
   first=array[i]/10;
 }
  int last=array[i]%10;
  dp[last]=max(dp[first]+1,dp[last]);
 
 }
int maxvalue=0;
 for(int i=0;i<10;i++){
   maxvalue=max(maxvalue,dp[i]);
 }
 cout<<n-maxvalue<<endl;
  return 0;
}