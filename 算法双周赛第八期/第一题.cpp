//学会写排序比较器
#include<iostream>
#include<string>
#include<vector>
using namespace std;
bool compare(const string&a,const string&b)
{
    return a+b<b+a;
}

int main()
{
    int n;
    cin>>n;
    vector<string>result;
    for(int i=0;i<n;i++)
    {
        string value;
        cin>>value;
        result.push_back(value);
    }

    sort(result.begin(),result.end(),compare);
    for(int i=0;i<n;i++)
    {
        cout<<result[i];
    }
}