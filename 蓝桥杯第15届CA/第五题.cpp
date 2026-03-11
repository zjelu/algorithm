#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
const int MAXN=100005;
int n,k,t;

bool check(int x, int k, double t, vector<long long>& a) {
    vector<long long> sub(a.begin(), a.begin() + x);
    sort(sub.begin(), sub.end()); // 排序保证最小方差在连续k个元素中
    
    long long sum = 0, sum2 = 0;
    for(int i = 0; i < x; i++) {
        sum += sub[i];
        sum2 += sub[i] * sub[i];
        if(i >= k) { // 移出窗口
            sum -= sub[i-k];
            sum2 -= sub[i-k] * sub[i-k];
        }
        if(i >= k - 1) {
            // 计算当前窗口方差：sum2/k - (sum/k)^2
            double variance = (double)sum2 / k - (double)sum / k * sum / k;
            if(variance < t) return true;
        }
    }
    return false;
}

int main(){
    int flag=0;
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>n>>k>>t;
   vector<long long>data{n,0};
    
   for(int i=0;i<n;i++){
        int x;cin>>x;
        data[i]=x;
    }

    for(int i=k;i<=n;i++)
    {
        if(check(i,k, t, data))
        {
            cout<<i<<endl;
            flag=1;   
            break;
        }
    }
     if(flag==0)
     {
        cout<<-1<<endl;
     }
    return 0;
}