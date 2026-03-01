//Using Yandex c++ code style
#include <vector>
#include <set>
#include <queue>
#include <cstdint>
#include <istream>
#include <iostream>

using std::cin, std::cout, std::endl;

const size_t MAX_SIZE = 100000;

class TGraph {
private:
    std::vector<std::set<uint32_t>> graph = std::vector<std::set<uint32_t>>(0);
    std::vector<uint32_t> exits = std::vector<uint32_t>(0);
    size_t graphSize = 0;

public:
    void ReadExits(std::istream& stream) {
        size_t n, k;
        stream >> n >> k;
        graphSize = n;
        for (size_t i = 0; i < k; i++) {
            uint32_t newExit;
            stream >> newExit;
            exits.push_back(newExit - 1);
        }
    }

    void ReadFromStream(std::istream& stream) {
        size_t m;
        stream >> m;
        graph.resize(graphSize);
        for (size_t i = 0; i < m; i++) {
            uint32_t firstBunker;
            uint32_t secondBunker;
            stream >> firstBunker >> secondBunker;
            graph[firstBunker - 1].insert(secondBunker - 1);
            graph[secondBunker - 1].insert(firstBunker - 1);
        }
    }

    std::vector<uint32_t> BreadthFirstSearch(const std::vector<uint32_t>& startVertices) const {
        std::vector<uint32_t> answer(graphSize, MAX_SIZE + 1);
        std::queue<int> currentQueue;
        for (size_t i = 0; i < startVertices.size(); i++) {
            currentQueue.push(startVertices[i]);
            answer[startVertices[i]] = 0;
        }
        while (!currentQueue.empty()) {
            uint32_t bunker = currentQueue.front();
            currentQueue.pop();
            for (auto nextBunker : graph[bunker]) {
                if (answer[nextBunker] == MAX_SIZE + 1) {
                    answer[nextBunker] = answer[bunker] + 1;
                    currentQueue.push(nextBunker);
                }
            }
        }
        return answer;
    }

    std::vector<uint32_t> GetDistances() const {
        return BreadthFirstSearch(exits);
    }
};


int main() {
    TGraph newGraph;
    newGraph.ReadExits(cin);
    newGraph.ReadFromStream(cin);
    std::vector<uint32_t> answer = newGraph.GetDistances();
    for (auto nextDistance : answer) {
        cout << nextDistance << " ";
    }
    cout << endl;
    return 0;
}
