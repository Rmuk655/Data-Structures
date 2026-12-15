// Differential fuzz test: red-black-tree/red_black_tree.cpp against std::set,
// plus RB_ENUMERATE from balanced-search-trees/rb_tree_range_enumerate.cpp
// (linked from its own object file, see tests/Makefile) on the same tree.
#include "../red-black-tree/red_black_tree.cpp"
#include "fuzz_common.h"

void RB_ENUMERATE(struct Node *root, int a, int b);

struct RbTree
{
    Node *root = nullptr;

    ~RbTree() { free_tree(root); }
    void insert(int k)
    {
        capture_cout([&] { root = ::insert(root, k); });
    }
    void erase(int k)
    {
        capture_cout([&] { del(root, k); });
    }
    bool contains(int k) { return search(root, k) != nullptr; }

    // Returns the black height; checks BST order, parent links and colours.
    static int walk(Node *n, Node *parent, std::vector<int> &out, std::string &err)
    {
        if (is_ext_node(n))
        {
            if (err.empty() && n->color != BLACK)
            {
                err = "red external node";
            }
            if (err.empty() && n->parent != parent)
            {
                err = "external node has wrong parent";
            }
            return 1;
        }
        if (err.empty() && n->parent != parent)
        {
            err = "wrong parent pointer at key " + std::to_string(n->data);
        }
        if (err.empty() && n->color == RED && (n->left->color == RED || n->right->color == RED))
        {
            err = "red node with red child at key " + std::to_string(n->data);
        }
        int bl = walk(n->left, n, out, err);
        out.push_back(n->data);
        int br = walk(n->right, n, out, err);
        if (err.empty() && bl != br)
        {
            err = "black heights differ at key " + std::to_string(n->data);
        }
        return bl + (n->color == BLACK ? 1 : 0);
    }

    std::string check(const std::set<int> &ref, std::mt19937 &rng)
    {
        std::vector<int> in;
        std::string err;
        if (root && !is_ext_node(root))
        {
            if (root->color != BLACK)
            {
                return "root is red";
            }
            walk(root, nullptr, in, err);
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
        // The file's own inorder() printer.
        err = expect_seq(parse_ints(capture_cout([&] { inorder(root); })), ref, "inorder() output");
        if (!err.empty())
        {
            return err;
        }
        // Range enumeration on a random [a, b] (sometimes empty, a > b).
        for (int rep = 0; rep < 2; rep++)
        {
            int a = (int)(rng() % 5200) - 100, b = (int)(rng() % 5200) - 100;
            if (rep == 0 && a > b)
            {
                std::swap(a, b);
            }
            std::set<int> want;
            if (a <= b)
            {
                want.insert(ref.lower_bound(a), ref.upper_bound(b));
            }
            err = expect_seq(parse_ints(capture_cout([&] { RB_ENUMERATE(root, a, b); })), want,
                             ("RB_ENUMERATE(" + std::to_string(a) + ", " + std::to_string(b) + ")").c_str());
            if (!err.empty())
            {
                return err;
            }
        }
        return "";
    }
};

int main(int argc, char **argv) { return fuzz_main<RbTree>("red_black_tree", argc, argv); }
