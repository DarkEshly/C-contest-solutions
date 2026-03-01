#include <vector>
#include <set>
#include <istream>
#include <limits.h>
#include <algorithm>
#include <iostream>

using std::cin, std::cout, std::endl;
const int MAX_SIZE = 100;
const int MAX_LEN = 10000;

int main()
{
    int n;
    cin >> n;
    std::vector<int> coords(n);
    for (int i = 0; i < n; i++) {
        cin >> coords[i];
    }
    std::sort(coords.begin(), coords.end());
    int minLengths[MAX_SIZE][2];
    minLengths[0][0] = MAX_LEN;
    minLengths[0][1] = 0;
    for (int i = 1; i < n; i++) {
        minLengths[i][0] = std::min(minLengths[i - 1][0], minLengths[i - 1][1]) + coords[i] - coords[i - 1];
        minLengths[i][1] = minLengths[i - 1][0];
    }
    cout << minLengths[n - 1][0] << endl;
    return 0;
}
