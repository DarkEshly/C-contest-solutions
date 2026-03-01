//Using Yandex c++ code style
#include <vector>
#include <cstdint>
#include <istream>
#include <set>
#include <algorithm>
#include <iostream>

using std::cin, std::cout, std::endl;

const size_t MAX_SIZE = 100;
bool hasCycle = false;
std::vector<int> soldiers;

class TGraph {
private:
    std::vector<std::set<uint32_t>> graph = std::vector<std::set<uint32_t>>(0);
    size_t graphSize = 0;


public:
        void DepthFirstSearch(const uint32_t start, int colors[]) const {
        colors[start] = 1;
        for (auto nextVertex: graph[start]) {
            if (colors[nextVertex] == 0) {
                DepthFirstSearch(nextVertex, colors);
            } else if (colors[nextVertex] == 1) {
                hasCycle = true;
            }
        }
        colors[start] = 2;
        soldiers.push_back(start);
    }
    void ReadFromStream(std::istream& stream) {
        size_t n;
        stream >> n;
        graphSize = n;
        size_t m;
        stream >> m;
        graph.resize(graphSize);
        for (size_t i = 0; i < m; i++) {
            uint32_t firstSoldier;
            uint32_t secondSoldier;
            stream >> firstSoldier >> secondSoldier;
            graph[firstSoldier - 1].insert(secondSoldier - 1);
        }

    }

    size_t GetSize() {
        return graphSize;
    }

};


int main() {
    TGraph newGraph;
    newGraph.ReadFromStream(cin);
    int colors[MAX_SIZE] = {};
    for (size_t i = 0; i < newGraph.GetSize(); i++) {
        if (colors[i] == 0) {
            newGraph.DepthFirstSearch(i, colors);
        }
    }
    if (hasCycle) {
        cout << "No" << endl;
    } else {
        cout << "Yes" << endl;
        std::reverse(soldiers.begin(), soldiers.end());
        for (auto soldier: soldiers) {
            cout << soldier + 1 << ' ';
        }
        cout << endl;
    }
    return 0;
}
