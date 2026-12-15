// Differential fuzz test: balanced-search-trees/two_four_tree.cpp against std::set.
#include "../balanced-search-trees/two_four_tree.cpp"
#include "fuzz_common.h"

struct TwoFourTree
{
    node *root = nullptr;

    static void free_all(node *n)
    {
        if (!n)
        {
            return;
        }
        if (n->children[0])
        {
            for (int i = 0; i <= n->count; i++)
            {
                free_all(n->children[i]);
            }
        }
        delete n;
    }
    ~TwoFourTree() { free_all(root); }
    void insert(int k)
    {
        capture_cout([&] { root = ::insert(root, k); });
    }
    void erase(int k)
    {
        capture_cout([&] { del(root, k); });
    }
    bool contains(int k) { return search(root, k) != nullptr; }

    // Checks key counts, sorted keys, child slots and equal leaf depth.
    static void walk(node *n, int depth, int &leaf_depth, std::vector<int> &out, std::string &err)
    {
        if (!err.empty())
        {
            return;
        }
        if (n->count < 1 || n->count > 3)
        {
            err = "node with " + std::to_string(n->count) + " keys";
            return;
        }
        for (int i = 1; i < n->count; i++)
        {
            if (n->data[i - 1] >= n->data[i])
            {
                err = "keys not sorted in a node";
                return;
            }
        }
        bool leaf = n->children[0] == nullptr;
        for (int i = 0; i < 4; i++)
        {
            bool should_have = !leaf && i <= n->count;
            if ((n->children[i] != nullptr) != should_have)
            {
                err = "wrong child slots in node with first key " + std::to_string(n->data[0]);
                return;
            }
        }
        if (leaf)
        {
            if (leaf_depth < 0)
            {
                leaf_depth = depth;
            }
            else if (leaf_depth != depth)
            {
                err = "leaves at different depths";
                return;
            }
            out.insert(out.end(), n->data, n->data + n->count);
            return;
        }
        for (int i = 0; i <= n->count; i++)
        {
            walk(n->children[i], depth + 1, leaf_depth, out, err);
            if (i < n->count)
            {
                out.push_back(n->data[i]);
            }
        }
    }

    std::string check(const std::set<int> &ref, std::mt19937 &)
    {
        std::vector<int> in;
        std::string err;
        int leaf_depth = -1;
        if (root)
        {
            walk(root, 1, leaf_depth, in, err);
            if (!err.empty())
            {
                return err;
            }
        }
        err = expect_seq(in, ref, "in-order contents");
        if (!err.empty())
        {
            return err;
        }
        if (root && height(root) != leaf_depth)
        {
            return "height() disagrees with leaf depth";
        }
        std::vector<int> lvl = parse_ints(capture_cout([&] { print_level_order(root); }));
        std::sort(lvl.begin(), lvl.end());
        return expect_seq(lvl, ref, "print_level_order keys");
    }
};

int main(int argc, char **argv) { return fuzz_main<TwoFourTree>("two_four_tree", argc, argv); }
