//using Yandex C++ Code Style
#include <cmath>
#include <iostream>
using namespace std;

const int SEQUENCE_BASE = 2;

int main() {
    int n, d, c = 0;
    cin >> n;
    d = int(log2(n + SEQUENCE_BASE)) - 1;
    if (int(pow(SEQUENCE_BASE, d + 1) - SEQUENCE_BASE) != n) {
       c = pow(SEQUENCE_BASE, d + SEQUENCE_BASE) - SEQUENCE_BASE - n;
    }
    cout << d << ' ' << c << endl;
    return 0;
}
