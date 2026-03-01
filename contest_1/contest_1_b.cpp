//using Yandex C++ Code Style
#include <vector>
#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;
    std::vector<unsigned int> numbers;
    for (int i = 0; i < n; i++) {
        int newNumber;
        cin >> newNumber;
        numbers.push_back(newNumber);
    }
    unsigned long long minLeftSum = 0;
    for (auto newNumber : numbers) {
        minLeftSum += newNumber;
    }
    unsigned long long minRightSum = 0;
    unsigned long long minSum = 0;
    unsigned long long lastMinLeftSum = minLeftSum;
    for (auto newNumber : numbers) {
        minRightSum += newNumber;
        minLeftSum -= newNumber;
        if (minRightSum > minLeftSum) {
            minSum = minRightSum;
            if (lastMinLeftSum < minSum) {
                minSum = lastMinLeftSum;
            }
            break;
        }
        lastMinLeftSum = minLeftSum;
    }
    cout << minSum << endl;
    return 0;
}
