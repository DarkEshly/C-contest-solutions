//Using Yandex c++ code style
#include <vector>
#include <cstdint>
#include <istream>
#include <set>
#include <iostream>

using namespace std;

std::vector<int> vertexesInOrder;
const size_t MAX_SIZE = 20000;

class TGraph {
private:
    std::vector<std::set<uint32_t>> graph = std::vector<std::set<uint32_t>>(0);
    std::vector<std::set<uint32_t>> graphTransform = std::vector<std::set<uint32_t>>(0);
    size_t graphSize = 0;

public:
    void ReadFromStream(std::istream& stream) {
        size_t n;
        stream >> n;
        graphSize = n;
        size_t m;
        stream >> m;
        graph.resize(graphSize);
        graphTransform.resize(graphSize);
        for (size_t i = 0; i < m; i++) {
            uint32_t firstVertex;
            uint32_t secondVertex;
            stream >> firstVertex >> secondVertex;
            graph[firstVertex - 1].insert(secondVertex - 1);
            graphTransform[secondVertex - 1].insert(firstVertex - 1);
        }

    }

    void DepthFirstSearch(const uint32_t start, int colors[]) const {
        colors[start] = 1;
        for (auto nextVertex: graph[start]) {
            if (colors[nextVertex] == 0) {
                DepthFirstSearch(nextVertex, colors);
            }
        }
        colors[start] = 2;
        vertexesInOrder.push_back(start);
    }

    void DepthFirstSearchTransform(const uint32_t start, int colors[], int components[], int &lastComponent) const {
        colors[start] = 1;
        components[start] = lastComponent;
        for (auto nextVertex: graphTransform[start]) {
            if (colors[nextVertex] == 0) {
                DepthFirstSearchTransform(nextVertex, colors, components, lastComponent);
            }
        }
        colors[start] = 2;
    }

    size_t GetSize() {
        return graphSize;
    }



};


int main() {
    TGraph newGraph;
    newGraph.ReadFromStream(cin);
    int colors1[MAX_SIZE] = {};
    for (size_t i = 0; i < newGraph.GetSize(); i++) {
        if (colors1[i] == 0) {
            newGraph.DepthFirstSearch(i, colors1);
        }
    }
    int colors2[MAX_SIZE] = {};
    int components[MAX_SIZE] = {};
    int component = 1;
    for (size_t i = newGraph.GetSize(); i > 0; i--) {
        if (colors2[vertexesInOrder[i - 1]] == 0) {
            newGraph.DepthFirstSearchTransform(vertexesInOrder[i - 1], colors2, components, component);
            component++;
        }
    }
    cout << component - 1 << endl;
    for (size_t i = 0; i < newGraph.GetSize(); i++) {
        cout << components[i] << ' ';
    }
    cout << endl;
    return 0;
}
