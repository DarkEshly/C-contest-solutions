//using Yandex C++ Code Style
#include <algorithm>
#include <iostream>
using namespace std;

const int FIRST_STEP = 2;
const int SECOND_STEP = 3;
const int MAX_SIZE = 1000;

int main()
{
    int n, m;
    cin >> n >> m;
    char field[MAX_SIZE][MAX_SIZE];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> field[i][j];
        }
    }
    int hCount = 0;
    for (int i = 0; i < n - FIRST_STEP; i++) {
        for (int j = 0; j < m - FIRST_STEP; j++) {
            if ((field[i][j] == '#' && field[i][j + 1] == '.' &&
                field[i][j + FIRST_STEP] == '#') &&
                (field[i + 1][j] == '#' && field[i + 1][j + 1] == '#' &&
                field[i + 1][j + FIRST_STEP] == '#') &&
                (field[i + FIRST_STEP][j] == '#' &&
                field[i + FIRST_STEP][j + 1] == '.' &&
                field[i + FIRST_STEP][j + FIRST_STEP] == '#')) {
                bool rightPlace = true;
                if (i > 0) {
                    for (int k = max(j - 1, 0);
                        k < min(m, j + SECOND_STEP + 1); k++) {
                        if (field[i - 1][k] == '#') {
                            rightPlace = false;
                        }
                    }
                }
                if (i + FIRST_STEP < n - 1) {
                    for (int k = max(j - 1, 0);
                        k < min(m, j + SECOND_STEP + 1); k++) {
                        if (field[i + SECOND_STEP][k] == '#') {
                            rightPlace = false;
                        }
                    }
                }
                if (j > 0) {
                    for (int k = max(i - 1, 0);
                        k < min(n, i + SECOND_STEP + 1); k++) {
                        if (field[k][j - 1] == '#') {
                            rightPlace = false;
                        }
                    }
                }
                if (j + FIRST_STEP < m - 1) {
                    for (int k = max(i - 1, 0);
                        k < min(n, i + SECOND_STEP + 1); k++) {
                        if (field[k][j + SECOND_STEP] == '#') {
                            rightPlace = false;
                        }
                    }
                }
                if (rightPlace) {
                    hCount++;
                }
            }
        }
    }
    cout << hCount << endl;
    return 0;
}
