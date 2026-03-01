//Using Yandex c++ code style
#include <vector>
#include <set>
#include <queue>
#include <istream>
#include <limits.h>
#include <iostream>

using std::cin, std::cout, std::endl;

class TGraph {
private:
    std::vector<std::vector<std::set<std::pair<std::pair<int, int>,int>>>> graph{};

public:
    void ReadFromStream(std::istream& stream) {
        int n, k;
        stream >> n >> k;
        graph.resize(n, std::vector<std::set<std::pair<std::pair<int, int>,int>>>(k + 1));
        for (int i = 1; i < k + 1; i++) {
            int r;
            stream >> r;
            for (int j = 0; j < r; j++) {
                int firstTown, secondTown;
                stream >> firstTown >> secondTown;
                graph[firstTown - 1][i].insert(std::make_pair(std::make_pair(secondTown - 1, i), 0));
                graph[secondTown- 1][i].insert(std::make_pair(std::make_pair(firstTown - 1, i), 0));
                graph[firstTown - 1][i].insert(std::make_pair(std::make_pair(firstTown - 1, 0), 0));
                graph[firstTown - 1][0].insert(std::make_pair(std::make_pair(firstTown - 1, i), 1));
                graph[secondTown - 1][i].insert(std::make_pair(std::make_pair(secondTown - 1, 0), 0));
                graph[secondTown - 1][0].insert(std::make_pair(std::make_pair(secondTown - 1, i), 1));
            }
        }
        BreadthFirstSearch(n, k);
    }

    void BreadthFirstSearch(int n, int k) {
        std::deque<std::pair<int, int>> currentQ;
        std::pair<int, int> start = std::make_pair(0, 0);
        std::vector<std::vector<int>> distances(n, std::vector<int>(k + 1, INT_MAX));
        currentQ.push_back(start);
        distances[start.first][start.second] = 0;
        while (!currentQ.empty()) {
            std::pair<int, int> currentTown = currentQ.front();
            currentQ.pop_front();
            for (auto nextTown: graph[currentTown.first][currentTown.second]) {
                if (distances[nextTown.first.first][nextTown.first.second] > distances[currentTown.first][currentTown.second] + nextTown.second) {
                    distances[nextTown.first.first][nextTown.first.second] = distances[currentTown.first][currentTown.second] + nextTown.second;
                    if (nextTown.second == 0) {
                        currentQ.push_front(nextTown.first);
                    } else {
                        currentQ.push_back(nextTown.first);
                    }
                }
            }
        }
        if (distances[n - 1][0] == INT_MAX) {
            cout << "-1" << endl;
        } else {
            cout << distances[n - 1][0] << endl;
        }
    }

};

int main() {
    TGraph newGraph;
    newGraph.ReadFromStream(cin);
    return 0;
}
