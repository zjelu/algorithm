#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <algorithm>

using namespace std;
typedef long long ll;

int main() {
    ifstream infile("log.txt");
    
    // 增加：检查文件是否存在

    string line;
    char first, second;
    ll curr_time, prevtime = 0;
    int timeofk = 0;
    int maxtime = 0;
    bool started = false;

    while (getline(infile, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        if (!(ss >> first >> second >> curr_time)) continue;

        if (first == second) {
            // 如果是该轮连击的第一下，或者与上一个【正确】敲击间隔 <= 1s
            if (!started || (curr_time - prevtime <= 1000)) {
                timeofk++;
            } else {
                timeofk = 1;
            }
            prevtime = curr_time;
            started = true;
        } else {
            // 打错了，连击断开，下一发正确的将作为新连击的第一发
            timeofk = 0;
            started = false; 
        }
        maxtime = max(maxtime, timeofk);
    }
    
    cout << "最大连击数为: " << maxtime << endl;
    infile.close();
    return 0;
}