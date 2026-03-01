#include <iostream>

using std::cin, std::cout, std::endl;

class Node {
private:
    int number{0};
public:
    Node *leftNode{0}, *rightNode{0};
    Node(int newNumber) {
        number = newNumber;
    }

    int GetNumber() {
        return number;
    }
};

class Tree {
private:
    Node *rootNode{0};
public:
    int AddNode(int newNumber) {
        return AddNode(rootNode, newNumber);
    }

    int AddNode(Node *&nextNode, int newNumber) {
        if (!nextNode) {
            nextNode = new Node(newNumber);
            return 1;
        } else if (newNumber < nextNode->GetNumber()) {
            return AddNode(nextNode->leftNode, newNumber) + 1;
        } else if (newNumber > nextNode->GetNumber()) {
            return AddNode(nextNode->rightNode, newNumber) + 1;
        }
        return 1;
    }

    Node * GetRoot() {
        return rootNode;
    }
};

int main()
{
    Tree newTree;
    int newNumber;
    cin >> newNumber;
    int height = 0;
    int maxHeight = 0;
    while (newNumber != 0) {
        height = newTree.AddNode(newNumber);
        if (maxHeight < height) {
            maxHeight = height;
        }
        cin >> newNumber;
    }
    cout << maxHeight << endl;
    return 0;
}
