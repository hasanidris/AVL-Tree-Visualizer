#include <iostream>
#include <vector>
#include <random>
#include <algorithm>

using namespace std;

struct AVLTree
{
    char key;
    int height;
    AVLTree* left, * right;
    AVLTree(char val) : key(val), height(1), left(nullptr), right(nullptr) {}
};

int height(AVLTree* n)
{
    return n ? n->height : 0;
}

int getBalance(AVLTree* n)
{
    return n ? height(n->left) - height(n->right) : 0;
}

AVLTree* rotateRight(AVLTree* y)
{
    AVLTree* x = y->left;
    y->left = x->right;
    x->right = y;
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;
    return x;
}

AVLTree* rotateLeft(AVLTree* x)
{
    AVLTree* y = x->right;
    x->right = y->left;
    y->left = x;
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;
    return y;
}

AVLTree* insert(AVLTree* node, char key)
{
    if (!node) return new AVLTree(key);
    if (key < node->key) node->left = insert(node->left, key);
    else if (key > node->key) node->right = insert(node->right, key);
    else return node;
    node->height = 1 + max(height(node->left), height(node->right));
    int balance = getBalance(node);
    if (balance > 1 && key < node->left->key) return rotateRight(node);
    if (balance < -1 && key > node->right->key) return rotateLeft(node);

    if (balance > 1 && key > node->left->key)
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && key < node->right->key)
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

void printInorder(AVLTree* node)
{
    if (!node) return;
    printInorder(node->left);
    cout << node->key << " ";
    printInorder(node->right);
}

void printReverseOrder(AVLTree* node)
{
    if (!node) return;
    printReverseOrder(node->right);
    cout << node->key << " ";
    printReverseOrder(node->left);
}

void printTree(AVLTree* node, int space = 0, int gap = 6)
{
    if (!node) return;
    space += gap;
    printTree(node->right, space);
    cout << string(space, ' ') << node->key << "\n";
    printTree(node->left, space);
}

void buildTreeRecursive(AVLTree*& tree, const vector<char>& letters, int i = 0)
{
    if (i >= letters.size()) return;
    tree = insert(tree, letters[i]);
    buildTreeRecursive(tree, letters, i + 1);
}

int main()
{
    vector<char> letters;
    mt19937 gen(random_device{}());
    uniform_int_distribution<> dist(65, 90); // ASCII A-Z

    while (letters.size() < 10)
    {
        char c = static_cast<char>(dist(gen));
        if (find(letters.begin(), letters.end(), c) == letters.end()) letters.push_back(c);
    }

    cout << "Random Letters: ";
    for (char c : letters) cout << c << " ";
    cout << "\n\nInorder Traversal: ";

    sort(letters.begin(), letters.end());
    AVLTree* tree = nullptr;
    buildTreeRecursive(tree, letters);
    printInorder(tree);

    cout << "\nReverse Traversal: ";
    printReverseOrder(tree);

    cout << "\n\nAVL Tree Structure:\n";
    printTree(tree);
    cout << endl;
    return 0;
}