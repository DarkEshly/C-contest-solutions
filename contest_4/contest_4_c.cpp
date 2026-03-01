#include <iostream>

using std::cin, std::cout, std::endl;

const int MAX_SIZE = 10000;

int main()
{
    size_t n, k;
    cin >> n >> k;
    int lengths[MAX_SIZE];
    int maxNum = 0;
    for (size_t i = 0; i < n; i++) {
        cin >> lengths[i];
        if (lengths[i] > maxNum) {
            maxNum = lengths[i];
        }
    }
    int minLen = 0, maxLen = maxNum;
    int answer = 0;
    while (minLen <= maxLen && minLen >= 0) {
        int middleLen = (minLen + maxLen) / 2;
        if (!middleLen) {
            break;
        }
        size_t currentK = 0;
        for (size_t j = 0; j < n; j++) {
            currentK += lengths[j] / middleLen;
        }
        if (currentK >= k) {
            minLen = middleLen + 1;
            answer = middleLen;
        } else {
            maxLen = middleLen - 1;
        }
    }
    cout << answer << endl;
    return 0;
}
