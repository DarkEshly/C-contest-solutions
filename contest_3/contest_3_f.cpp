//Using Yandex c++ code style
#include <vector>
#include <set>
#include <istream>
#include <limits.h>
#include <iostream>

using std::cin, std::cout, std::endl;


class TGraph {
private:
    std::vector<std::vector<std::pair<int, int>>> graph{};
    int graphSize = 0;

public:
    void ReadFromStream(std::istream& stream) {
        int n, k;
        stream >> n >> k;
        graph.resize(n);
        graphSize = n;
        for (int i = 0; i < k; i++) {
            int a, b, l;
            stream >> a >> b >> l;
            graph[a - 1].push_back(std::make_pair(b - 1, l));
            graph[b - 1].push_back(std::make_pair(a - 1, l));
        }
        int a, b;
        cin >> a >> b;
        DijkstraAlgorithm(a - 1, b - 1);
    }

    void DijkstraAlgorithm(int first, int last) {
        std::vector<unsigned long long> distances(graphSize, ULLONG_MAX);
        distances[first] = 0;
        std::set <std::pair<int,int>> currentSet;
        currentSet.insert(std::make_pair(0, first));
        while(!currentSet.empty()) {
            int currentTown = currentSet.begin()->second;
            currentSet.erase(currentSet.begin());
            for (auto nextTown: graph[currentTown]) {
                if (distances[nextTown.first] > distances[currentTown] + nextTown.second) {
                    currentSet.erase(std::make_pair(distances[nextTown.first], nextTown.first));
                    distances[nextTown.first] = distances[currentTown] + nextTown.second;
                    currentSet.insert(std::make_pair(distances[nextTown.first], nextTown.first));
                }
            }
        }
        if (distances[last] == ULLONG_MAX) {
            cout << "-1" << endl;
        } else {
            cout << distances[last] << endl;
        }
    }

};


int main() {
    TGraph newGraph;
    newGraph.ReadFromStream(cin);
    return 0;
}
