//using Yandex c++ style
#include <istream>
#include <vector>
#include <algorithm>
#include <iostream>

using std::cin, std::cout, std::endl;

class TGraph {
private:
    std::vector<std::vector<int>> vertexes = std::vector<std::vector<int>>(0);
    size_t graphSize = 0;

public:
    void ReadFromStream(std::istream& stream) {
        size_t n;
        stream >> n;
        graphSize = n;
        vertexes.resize(graphSize);
        for (size_t i = 0; i < n; i++) {
            for (size_t j = 0; j < n; j++) {
                int newVertex;
                stream >> newVertex;
                vertexes[i].push_back(newVertex);
            }
        }
    }

    void FloydAlgorithm() {
        std::vector<std::vector<int>> result = vertexes;
        for (size_t i = 0; i < graphSize; i++) {
            for (size_t j = 0; j < graphSize; j++) {
                for (size_t k = 0; k < graphSize; k++) {
                    result[j][k] = std::min(result[j][k], result[j][i] + result[i][k]);
                }
            }
        }
        for (size_t i = 0; i < graphSize; i++) {
            for (size_t j = 0; j < graphSize; j++) {
                cout << result[i][j] << ' ';
            }
            cout << endl;
        }
    }
};


int main() {
    TGraph newGraph;
    newGraph.ReadFromStream(cin);
    newGraph.FloydAlgorithm();
    return 0;
}
