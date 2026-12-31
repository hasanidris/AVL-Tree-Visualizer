// Supplemental verification for the original academic implementation.
// Rename the console application's entry point to test its tree functions
// without modifying the original source file.
#define main avl_console_main
#include "../src/AVLTreeVisualizer.cpp"
#undef main

#include <cassert>
#include <cmath>
#include <numeric>
#include <set>
#include <sstream>
#include <string>

static int verifyTree(AVLTree* node, int low = -1, int high = 256)
{
    if (!node) return 0;
    const int key = static_cast<unsigned char>(node->key);
    assert(low < key && key < high);
    const int lh = verifyTree(node->left, low, key);
    const int rh = verifyTree(node->right, key, high);
    assert(node->height == 1 + std::max(lh, rh));
    assert(std::abs(lh - rh) <= 1);
    return node->height;
}

static void collectInorder(AVLTree* node, std::vector<char>& keys)
{
    if (!node) return;
    collectInorder(node->left, keys);
    keys.push_back(node->key);
    collectInorder(node->right, keys);
}

static void destroy(AVLTree* node)
{
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

static void checkTraversals(AVLTree* root, const std::set<char>& expected)
{
    std::vector<char> actual;
    collectInorder(root, actual);
    assert((actual == std::vector<char>(expected.begin(), expected.end())));

    std::ostringstream ascending, descending;
    for (char c : expected) ascending << c << " ";
    for (auto i = expected.rbegin(); i != expected.rend(); ++i)
        descending << *i << " ";

    std::ostringstream output;
    std::streambuf* previous = std::cout.rdbuf(output.rdbuf());
    printInorder(root);
    std::cout.rdbuf(previous);
    assert(output.str() == ascending.str());

    output.str("");
    output.clear();
    previous = std::cout.rdbuf(output.rdbuf());
    printReverseOrder(root);
    std::cout.rdbuf(previous);
    assert(output.str() == descending.str());
}

int main()
{
    // Four canonical cases: LL, RR, LR and RL.
    const std::vector<std::vector<char>> cases = {
        {'C', 'B', 'A'}, {'A', 'B', 'C'},
        {'C', 'A', 'B'}, {'A', 'C', 'B'}
    };
    for (const auto& sequence : cases)
    {
        AVLTree* root = nullptr;
        for (char key : sequence)
        {
            root = insert(root, key);
            verifyTree(root);
        }
        assert(root->key == 'B');
        checkTraversals(root, {'A', 'B', 'C'});
        destroy(root);
    }

    // Fixed seed provides reproducible test sequences.
    std::mt19937 rng(3200);
    std::vector<char> alphabet;
    for (char c = 'A'; c <= 'Z'; ++c) alphabet.push_back(c);

    // Direct insertion in shuffled order, including duplicate keys.
    for (int trial = 0; trial < 500; ++trial)
    {
        std::shuffle(alphabet.begin(), alphabet.end(), rng);
        const std::size_t length = 1 + (rng() % alphabet.size());
        AVLTree* root = nullptr;
        std::set<char> keys;
        for (std::size_t i = 0; i < length; ++i)
        {
            root = insert(root, alphabet[i]);
            keys.insert(alphabet[i]);
            verifyTree(root);
            root = insert(root, alphabet[i]);
            assert(verifyTree(root) > 0);
            checkTraversals(root, keys);
        }
        destroy(root);
    }

    // Original console flow: select ten distinct letters, sort, recurse.
    for (int trial = 0; trial < 500; ++trial)
    {
        std::shuffle(alphabet.begin(), alphabet.end(), rng);
        std::vector<char> letters(alphabet.begin(), alphabet.begin() + 10);
        std::sort(letters.begin(), letters.end());
        AVLTree* root = nullptr;
        buildTreeRecursive(root, letters);
        verifyTree(root);
        checkTraversals(root, std::set<char>(letters.begin(), letters.end()));
        destroy(root);
    }

    AVLTree* empty = nullptr;
    buildTreeRecursive(empty, {});
    assert(empty == nullptr);
    checkTraversals(empty, {});

    std::cout << "PASS: 4 rotation cases\n"
              << "PASS: 500 shuffled insertion sequences and duplicate handling\n"
              << "PASS: 500 sorted recursive construction sequences\n"
              << "PASS: empty tree\n"
              << "All AVL verification checks passed.\n";
}
