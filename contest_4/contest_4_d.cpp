#include <cstring>
#include <iostream>

const int TABLE_SIZE = 1000000;
const int BASE = 31;

using std::cin, std::cout, std::endl;

struct HashElement {
    HashElement* nextElement{};
    std::string currentString{};
};

class HashTable {
private:
    HashElement* table[TABLE_SIZE]{};

public:
    HashTable() {
        std::memset(table, 0, sizeof(table));
    }

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    int ToHash(std::string newString) {
        int result = 0;
        for (char newLetter : newString) {
            result  = (result * BASE + (newLetter - 'a' + 1)) % TABLE_SIZE;
        }
        return result;
    }

    void AddElement(std::string newString) {
        int key = ToHash(newString);
        HashElement* newElement = new HashElement();
        newElement->currentString = newString;
        newElement->nextElement = table[key];
        table[key] = newElement;
    }

    void RemoveElement(std::string newString) {
        int key = ToHash(newString);
        HashElement* currentElement = table[key];
        HashElement* lastElement = NULL;
        while (currentElement) {
            if (!newString.compare(currentElement->currentString)) {
                if (lastElement) {
                    lastElement->nextElement = currentElement->nextElement;
                } else {
                    table[key] = currentElement->nextElement;
                }
                delete currentElement;
                break;
            }
            lastElement = currentElement;
            currentElement = currentElement->nextElement;
        }
    }

    bool FindElement(std::string newString) {
        int key = ToHash(newString);
        HashElement* currentElement = table[key];
        while (currentElement) {
            if (!newString.compare(currentElement->currentString)) {
                return true;
            }
            currentElement = currentElement->nextElement;
        }
        return false;
    }

    ~HashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashElement* currentElement = table[i];
            while (currentElement) {
                HashElement* tempElement = currentElement;
                currentElement = currentElement->nextElement;
                delete tempElement;
            }
        }
    }
};


int main() {
    HashTable newTable;
    char currOperation;
    std::string newString;
    cin >> currOperation;
    while (currOperation != '#') {
        cin >> newString;
        if (currOperation == '+') {
            newTable.AddElement(newString);
        }
        if (currOperation == '-') {
            newTable.RemoveElement(newString);
        }
        if (currOperation == '?') {
            if (newTable.FindElement(newString)) {
                cout << "YES" << endl;
            } else {
                cout << "NO" << endl;
            }
        }
        cin >> currOperation;
    }
    return 0;
}
