//using Yandex C++ Code Style
#include <map>
#include <string>
#include <iostream>
using namespace std;

int main() {
    std::string domen, ip;
    std::map<std::string, std::string> sites;
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        cin >> domen >> ip;
        sites[domen] = ip;
    }
    for (int i = 0; i < m; i++) {
        cin >> domen;
        if (sites.find(domen) == sites.end()) {
            cout << "PUSTO" << endl;
        } else {
            cout << sites[domen] << endl;
        }
    }
}
