#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

const int MAX_SIZE = 1001;

using std::cin, std::cout, std::endl;

int levenshteinDistance(std::string& firstString, std::string& secondString) {
    size_t firstLen = firstString.length();
    size_t secondLen = secondString.length();
    int minLengths[MAX_SIZE][MAX_SIZE];
    for (size_t i = 0; i < std::max(firstLen + 1, secondLen + 1); i++) {
        if (i < firstLen + 1) {
            minLengths[i][0] = i;
        }
        if (i < secondLen + 1) {
            minLengths[0][i] = i;
        }
    }
    for (size_t i = 1; i < firstLen + 1; i++) {
        for (size_t j = 1; j < secondLen + 1; j++) {
            if (firstString[i - 1] == secondString[j - 1]) {
                minLengths[i][j] = minLengths[i - 1][j - 1];
            } else {
                minLengths[i][j] = minLengths[i - 1][j - 1] + 1;
            }
            if (minLengths[i][j] > minLengths[i - 1][j] + 1) {
                minLengths[i][j] = minLengths[i - 1][j] + 1;
            }
            if (minLengths[i][j] > minLengths[i][j - 1] + 1) {
                minLengths[i][j] = minLengths[i][j - 1] + 1;
            }
        }
    }
    return minLengths[firstLen][secondLen];
}

int main() {
    std::string firstString, secondString;
    cin >> firstString >> secondString;
    cout << levenshteinDistance(firstString, secondString) << endl;
    return 0;
}
