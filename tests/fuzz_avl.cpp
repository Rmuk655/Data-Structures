// Differential fuzz test: balanced-search-trees/avl_tree.cpp against std::set.
#include "../balanced-search-trees/avl_tree.cpp"
#include "fuzz_common.h"

struct AvlTree
{
    node *root = nullptr;

    static void free_all(node *n)
    {
        if (n)
        {
            free_all(n->left);
            free_all(n->right);
            delete n;
        }
    }
    ~AvlTree() { free_all(root); }
    void insert(int k)
    {
        capture_cout([&] { root = ::insert(root, k); });
    }
    void erase(int k)
    {
        capture_cout([&] { root = del(root, k); });
    }
    bool contains(int k) { return search(root, k) != nullptr; }

    // Returns the true height; checks stored heights and the AVL balance rule.
    static int walk(node *n, std::vector<int> &out, std::string &err)
    {
        if (!n)
        {
            return 0;
        }
        int hl = walk(n->left, out, err);
        out.push_back(n->data);
        int hr = walk(n->right, out, err);
        int h = 1 + std::max(hl, hr);
        if (err.empty() && n->height != h)
        {
            err = "stored height wrong at key " + std::to_string(n->data);
        }
        if (err.empty() && std::abs(hl - hr) > 1)
        {
            err = "AVL balance violated at key " + std::to_string(n->data);
        }
        return h;
    }

    std::string check(const std::set<int> &ref, std::mt19937 &)
    {
        std::vector<int> in;
        std::string err;
        walk(root, in, err);
        if (!err.empty())
        {
            return err;
        }
        err = expect_seq(in, ref, "in-order contents");
        if (!err.empty())
        {
            return err;
        }
        // The file's own level-order printer must list every key exactly once.
        std::vector<int> lvl = parse_ints(capture_cout([&] { print_level_order(root); }));
        std::sort(lvl.begin(), lvl.end());
        return expect_seq(lvl, ref, "print_level_order keys");
    }
};

int main(int argc, char **argv) { return fuzz_main<AvlTree>("avl_tree", argc, argv); }
