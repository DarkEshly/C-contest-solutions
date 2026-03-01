//Using Yandex c++ code style
#include <cstdint>
#include <istream>
#include <iostream>

using std::cin, std::cout, std::endl;

const size_t MAX_SIZE = 50;
bool hasCycle = false;

class TGraph {
private:
    uint32_t vertexes[MAX_SIZE][MAX_SIZE];
    size_t graphSize = 0;
    void DepthFirstSearch(const uint32_t start, int colors[]) const {
        colors[start] = 1;
        for (size_t i = 0; i < graphSize; i++) {
            if (vertexes[start][i]) {
                if (colors[i] == 0) {
                    DepthFirstSearch(i, colors);
                } else if (colors[i] == 1) {
                    hasCycle = true;
                }
            }
        }
        colors[start] = 2;
    }

public:
    void ReadFromStream(std::istream& stream) {
        size_t n;
        stream >> n;
        graphSize = n;
        for (size_t i = 0; i < n; i++) {
            for (size_t j = 0; j < n; j++) {
                stream >> vertexes[i][j];
            }
        }
    }

    bool HasCycle() const {
        hasCycle = false;
        int colors[MAX_SIZE] = {};
        for (size_t i = 0; i < graphSize; i++) {
            if (colors[i] == 0) {
                DepthFirstSearch(i, colors);
            }
        }
        return hasCycle;
    }
};


int main() {
    TGraph newGraph;
    newGraph.ReadFromStream(cin);
    if (newGraph.HasCycle()) {
        cout << 1 << endl;
    } else {
        cout << 0 << endl;
    }
    return 0;
}
