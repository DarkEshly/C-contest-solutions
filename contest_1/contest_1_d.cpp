//using Yandex C++ Code Style

#include <iostream>
using namespace std;

const int MOD = 1000000000 + 7;
const int MAX_SIZE = 10;

int Kbonachi(int n, int k) {
    int lastNumbers[MAX_SIZE];
    for (int i = 0; i < k; i++) {
        lastNumbers[i] = 1;
    }
    int currentIndex = 0;
    if (n < k) {
        return 1;
    } else {
        int sum = 0;
        for (int i = k; i < n + 1; i++) {
            sum = 0;
            for (int j = 0; j < k; j++) {
                sum += lastNumbers[j];
                sum %= MOD;
            }
            lastNumbers[currentIndex] = sum;
            currentIndex++;
            if (currentIndex == k) {
                currentIndex = 0;
            }
        }
        return sum;
    }
}

int main() {
    int n, k;
    cin >> n >> k;
    cout << Kbonachi(n, k) << endl;
    return 0;
}
