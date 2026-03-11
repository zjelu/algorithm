#include <iostream>
#include <cmath>

using namespace std;

int main() {
    double n = 23333333.0;
    double target = 11625907.5798;
    
    // 题目说 0 出现次数比 1 少，所以搜索一半即可
    for (int count0 = 1; count0 <= 23333333 / 2; count0++) {
        int count1 = 23333333 - count0;
        
        // 浮点数除法，获取准确概率
        double p0 = count0 / n;
        double p1 = count1 / n;
        
        // 【核心修复】严格按照题目定义的累加方式计算
        // 0 出现了 count0 次，1 出现了 count1 次
        double result = -(count0 * p0 * log2(p0) + count1 * p1 * log2(p1));
        
        // 容差判断
        if (abs(result - target) < 0.0001) {
            cout << "找到 0 的个数了：" << count0 << endl;
            break;
        }
    }
    
    return 0;
}