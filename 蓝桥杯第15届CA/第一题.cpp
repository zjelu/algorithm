#include<iostream>
using namespace std;
class date{
    int year,month,day;


bool isleapyear(int y){
   return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}


int getdaysinmonth(int m,int y)
{
static const int day[]={0,31,28,31,30,31,30,31,31,30,31,30,31};
    if(isleapyear(y) && m==2)
    {
        return 29;
    }
    return day[m];
}
public:

date(int y,int m,int d):year(y),month(m),day(d){}

bool isequal(date& other)
{
    return year == other.year && month == other.month && day == other.day;
}

void addoneday()
{
    day++;
    if(day>getdaysinmonth(month,year))
    {
        month++;
        day=1;
        if(month>12)
        {
            year++;
            month=1;
        }
    } 

}

int get_the_number_of_characters()
{
   int result=year*10000+month*100+day;
   int answer=0;
   int num[]={13,1,2,3,5,4,4,2,2,2};
    for(int i=0;i<8;i++)
    {
        int a=result%10;
        answer+=num[a];
        result/=10;
    }

    return answer;
}

};

int main()
{
    date d1(2000,1,1);
    date d2(2024, 4, 13);
    int dayodbasketball=0;
    while (true) {
        // 计算当天的笔画数并判断
        if (d1.get_the_number_of_characters() > 50) {
            dayodbasketball++;
        }

        // 如果已经到了最后一天，退出循环
        if (d1.isequal(d2)) break;

        // 没到最后一天，就加一天继续
        d1.addoneday();
    }

    cout<<dayodbasketball<<endl;

}


/*using namespace std;

// 1. 定义平年月天数表（0索引占位，方便1-12月对应）
int months[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int main() {
    int y = 2000, m = 1, d = 1;
    int count = 0;

    // 2. 开一个大循环，直到终点
    while (true) {
        // --- 这里写题目要求的逻辑 ---
        // 比如：判断当前 y, m, d 对应的笔画数是否 > 50
        
        // 3. 检查是否到达终点日期
        if (y == 2024 && m == 4 && d == 13) break;

        // 4. 固定模板：自增日期
        d++;
        // 动态处理 2 月天数：如果是闰年且是 2 月，天数 +1
        int max_d = months[m];
        if (m == 2 && isLeap(y)) max_d = 29;

        if (d > max_d) {
            d = 1;
            m++;
        }
        if (m > 12) {
            m = 1;
            y++;
        }
    }
    return 0;
}*/