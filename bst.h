#ifndef BST_H_
#define BST_H_
#include "account.h"
using namespace std;

class BST
{
public:
    BST();
    ~BST();

    void Insert(Account *in_account);
    bool Search(const int &id, Account *&result);
    void Empty();
    void PrintTree();

    struct Node
    {
        Account *account_ptr = nullptr;
        Node *left = nullptr;
        Node *right = nullptr;
    };

private:
    Node *root_;
    void RecursiveEmpty(Node *current_node);
    void RecursivePrint(Node *current_node);
};
#endif