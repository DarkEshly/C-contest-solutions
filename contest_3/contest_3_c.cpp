//using Yandex c++ style
#include <istream>
#include <algorithm>
#include <iostream>

using std::cin, std::cout, std::endl;


const size_t MAX_SIZE = 100000;
int tree[MAX_SIZE];
int ranks[MAX_SIZE];

class TDisjointSetUnion {

public:
     void ReadFromStream(std::istream& stream) {
        int n, m;
        stream >> n >> m;
        for (int i = 0; i < n; i++) {
            tree[i] = i;
            ranks[i] = 1;
        }
        int currentSets = n - 1;
        int answer = 0;
        bool found = false;
        for (int i = 0; i < m; i++) {
            int x, y;
            stream >> x >> y ;
            if (FindSet(x) != FindSet(y) && currentSets) {
                UnionSets(x, y);
                currentSets--;
            }
            if (!currentSets && !found) {
                found = true;
                answer = i;
            }
        }
        cout << answer + 1 << endl;
    }

    int FindSet(int start) const {
        if (tree[start] == start) {
            return start;
        } else {
            return tree[start] = FindSet(tree[start]);
        }
    }

    void UnionSets(int start, int ending) {
        int first = FindSet(start);
        int second = FindSet(ending);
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
