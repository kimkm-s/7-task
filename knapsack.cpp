#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip> // setw 사용
using namespace std;

struct Object {
    string name; // 이름 추가
    int value;
    int weight;
};

int main() {
    int capacity = 40; // 배낭 용량

    // 물건 4개 정의
    vector<Object> items = {
        {"백금", 600000, 10},
        {"금",   750000, 15},
        {"은",   100000, 5},
        {"주석",  50000, 30}
    };

    int n = items.size();
    vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, 0));

    // DP 계산
    for (int i = 1; i <= n; i++) {
        for (int w = 1; w <= capacity; w++) {
            if (items[i - 1].weight <= w) {
                dp[i][w] = max(
                    items[i - 1].value + dp[i - 1][w - items[i - 1].weight],
                    dp[i - 1][w]
                );
            }
            else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    // 결과 출력
    cout << "배낭 용량: " << capacity << "kg\n";
    cout << "최대 가치: " << dp[n][capacity] << "원\n\n";

    // 어떤 물건이 선택되었는지 추적
    int w = capacity;
    int totalWeight = 0;
    int totalValue = 0;

    cout << "선택된 물건 목록:\n";
    cout << left << setw(10) << "이름"
        << setw(10) << "가치(원)"
        << setw(10) << "무게(kg)" << endl;

    for (int i = n; i > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            cout << left << setw(10) << items[i - 1].name
                << setw(10) << items[i - 1].value
                << setw(10) << items[i - 1].weight << endl;

            totalWeight += items[i - 1].weight;
            totalValue += items[i - 1].value;
            w -= items[i - 1].weight;
        }
    }

    cout << "총 무게: " << totalWeight << "kg\n";
    cout << "총 가치: " << totalValue << "원\n";

    return 0;
}
