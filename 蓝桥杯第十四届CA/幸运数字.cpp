#include <iostream>
#include <string>
using namespace std;
bool islucky(string u)
{
  int length=u.size();
  if(length%2!=0) return false;
  int prevalue=0,lastvalue=0;
  
  for(int i=0;i<=(length-1)/2;i++)
  {
    prevalue+=u[i]-'0';
  }
  for(int i=length/2;i<length;i++)
  {
    lastvalue+=u[i]-'0';
  }

  if(length%2==0 && lastvalue==prevalue) return true;

  return false;
}
int main()
{
  int counts=0;
 for(int i=1;i<=100000000;i++)
 {
   string str = to_string(i);
   if(islucky(str)) counts++;
 }
cout<<counts<<endl;
  return 0;
}