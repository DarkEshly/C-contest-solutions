//Using Yandex c++ code style
#include <vector>
#include <cstdint>
#include <istream>
#include <iostream>

using std::cin, std::cout;

const size_t MAX_SIZE = 100;
int countAnswer = 0;
bool rightVertex = false;

class TGraph {
private:
    uint32_t vertexes[MAX_SIZE][MAX_SIZE];
    size_t graphSize = 0;

public:
    void ReadFromStream(std::istream& stream) {
        size_t n, s;
        stream >> n >> s;
        graphSize = n;
        for (size_t i = 0; i < n; i++) {
            for (size_t j = 0; j < n; j++) {
                stream >> vertexes[i][j];
            }
        }
        GetConnectedComponent(s);
    }

    void GetConnectedComponent(const uint32_t vertex) const {
        int index = 0;
        std::vector<bool> visitedVertexes;
        for (size_t i = 0; i < graphSize; i++) {
            visitedVertexes.push_back(false);
        }
        for (auto newVertex : visitedVertexes) {
            if (!newVertex) {
                countAnswer = 0;
                DepthFirstSearch(index, vertex - 1, visitedVertexes);
            }
            index++;
            if (rightVertex) {
                cout << countAnswer;
                break;
            }
        }
    }

    void DepthFirstSearch(const uint32_t start,
    const uint32_t rightVertexIndex, std::vector<bool>& visitedVertexes) const {
        countAnswer++;
        if (start == rightVertexIndex) {
            rightVertex = true;
        }
        visitedVertexes[start] = true;
        for (size_t i = 0; i < graphSize; i++) {
            if (vertexes[start][i] && !visitedVertexes[i]) {
                DepthFirstSearch(i, rightVertexIndex, visitedVertexes);
            }
        }
    }
};


int main() {
    TGraph newGraph;
    newGraph.ReadFromStream(cin);
    return 0;
}
