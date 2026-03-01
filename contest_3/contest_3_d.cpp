//using Yandex c++ style
#include <vector>
#include <istream>
#include <algorithm>
#include <map>
#include <iostream>

using std::cin, std::cout, std::endl;

std::map<std::pair<int, int>, std::pair<int, int>> tree;
std::map<std::pair<int, int>, int> ranks;

const int FIRST_MODE = 1;
const int SECOND_MODE = 2;
const int THIRD_MODE = 3;
const int VERTICAL_COST = 1;
const int HORIZONTAL_COST = 2;

class TDisjointSetUnion {

public:
     void ReadFromStream(std::istream& stream) {
        int n, m;
        stream >> n >> m;
        for (int i = 1; i <= n + 1; i++) {
            for (int j = 1; j <= m + 1; j++) {
                tree[std::make_pair(i, j)] = std::make_pair(i, j);
                ranks[std::make_pair(i, j)] = 1;
            }
        }
        for (int i = 1; i < n + 1; i++) {
            for (int j = 1; j < m + 1; j++) {
                int mode;
                cin >> mode;
                std::pair<int,int> newNode;
                std::pair<int,int> currentNode = std::make_pair(i, j);
                if (mode == FIRST_MODE || mode == THIRD_MODE) {
                    newNode = std::make_pair(i + 1, j);
                    if (FindSet(currentNode) != FindSet(newNode)) {
                        UnionSets(newNode, currentNode);
                    }
                }
                if (mode == SECOND_MODE || mode == THIRD_MODE) {
                    newNode = std::make_pair(i, j + 1);
                    if (FindSet(currentNode) != FindSet(newNode)) {
                        UnionSets(newNode, currentNode);
                    }
                }
            }
        }
        std::vector<int> iIndex;
        std::vector<int> jIndex;
        std::vector<int> dIndex;
        int nodesCount = 0;
        int totalCost = 0;
        for (int i = 1; i < n; i++) {
            for (int j = 1; j < m + 1; j++) {
                std::pair<int,int> currentNode = std::make_pair(i, j);
                std::pair<int,int> newNode = std::make_pair(i + 1, j);
                if (FindSet(currentNode) != FindSet(newNode)) {
                    UnionSets(newNode, currentNode);
                    iIndex.push_back(i);
                    jIndex.push_back(j);
                    dIndex.push_back(VERTICAL_COST);
                    nodesCount++;
                    totalCost++;
                }
            }
        }
        for (int i = 1; i < n + 1; i++) {
            for (int j = 1; j < m; j++) {
                std::pair<int,int> currentNode = std::make_pair(i, j);
                std::pair<int,int> newNode = std::make_pair(i, j + 1);
                if (FindSet(currentNode) != FindSet(newNode)) {
                    UnionSets(newNode, currentNode);
                    iIndex.push_back(i);
                    jIndex.push_back(j);
                    dIndex.push_back(HORIZONTAL_COST);
                    nodesCount++;
                    totalCost += HORIZONTAL_COST;
                }
            }
        }
        cout << nodesCount << ' ' << totalCost << endl;
        for (int i = 0; i < nodesCount; i++) {
            cout << iIndex[i] << ' ' << jIndex[i] << ' ' << dIndex[i] << endl;
        }
    }

    std::pair<int, int> FindSet(std::pair<int, int> start) const {
        if (tree[start] == start) {
            return start;
        } else {
            return tree[start] = FindSet(tree[start]);
        }
    }

    void UnionSets(std::pair<int, int> start, std::pair<int, int> ending) {
        std::pair<int, int> first = FindSet(start);
        std::pair<int, int> second = FindSet(ending);
        if (ranks[first] > ranks[second]) {
            std::swap(first, second);
        }
        tree[first] = second;
        ranks[second] = std::max(ranks[second], ranks[first] + 1);
    }
};

int main() {
    TDisjointSetUnion newUnion;
    newUnion.ReadFromStream(cin);
    return 0;
}
