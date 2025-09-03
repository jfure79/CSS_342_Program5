#include "bst.h"

BST::BST()
{
    root_ = nullptr;
}

BST::~BST()
{
    Empty();
}

void BST::Insert(Account *in_account)
{
    int in_id = in_account->GetID();
    Account *temp;

    if (in_account->GetID() < 0)
    {
        cerr << "ERROR: Cannot use negative numbers as ID" << endl;
        return;
    }

    if (Search(in_id, temp))
    {
        cerr << "ERROR: Account " << in_id << " is already open. Transaction refused" << endl;
        return;
    }

    Node *inode = new Node;
    Account *iaccount = new Account;
    *iaccount = *in_account;
    inode->account_ptr = iaccount;
    
    if (root_ == nullptr)
    {
        root_ = inode;
        return;
    }
    else
    {
        int current_id;
        Node *current_node;
        current_node = root_;

        while (current_node != nullptr)
        {
            current_id = current_node->account_ptr->GetID();
            if (in_id < current_id)
            {
                if (current_node->left == nullptr)
                {
                    current_node->left = inode;
                    return;
                }
                else
                {
                    current_node = current_node->left;
                }
            }
            else if(in_id > current_id)
            {
                if (current_node->right == nullptr)
                {
                    current_node->right = inode;
                    return;
                }
                else
                {
                    current_node = current_node->right;
                }
            }
        }
    }
}

bool BST::Search(const int &id, Account *&result)
{
    if (id < 0)
    {
        cerr << "ERROR: ID search parameter cannot be less than zero" << endl;
        return false;
    }

    Node *current_node = root_;
    int current_id;

    while(current_node != nullptr)
    {
        current_id = current_node->account_ptr->GetID();
        if (id == current_id)
        {
            result = current_node->account_ptr;
            return true;
        }
        else if (id < current_id)
        {
            current_node = current_node->left;
        }
        else if (id > current_id)
        {
            current_node = current_node->right;
        }
    }
    return false;  
}

void BST::RecursivePrint(Node *current_node)
{
    Node *temp;
    temp = current_node;
    if ((temp->left != nullptr) && (temp->right != nullptr))
    {
        RecursivePrint(temp->left);
        cout << temp->account_ptr->GetFirstName() << " " << temp->account_ptr->GetLastName() << " Account ID: " 
        << temp->account_ptr->GetID() << endl;
        temp->account_ptr->PrintFundBalances();
        cout << endl;
        RecursivePrint(temp->right);
    }
    else if (temp->left != nullptr)
    {
        RecursivePrint(temp->left);
        cout << temp->account_ptr->GetFirstName() << " " << temp->account_ptr->GetLastName() << " Account ID: " 
        << temp->account_ptr->GetID() << endl;
        temp->account_ptr->PrintFundBalances();
        cout << endl;
    }
    else if (temp->right != nullptr)
    {
        cout << temp->account_ptr->GetFirstName() << " " << temp->account_ptr->GetLastName() << " Account ID: " 
        << temp->account_ptr->GetID() << endl;
        temp->account_ptr->PrintFundBalances();
        cout << endl;
        RecursivePrint(temp->right);
    }
    else
    {
        cout << temp->account_ptr->GetFirstName() << " " << temp->account_ptr->GetLastName() << " Account ID: " 
        << temp->account_ptr->GetID() << endl;
        temp->account_ptr->PrintFundBalances();
        cout << endl;
    }   
}

void BST::PrintTree()
{  
    cout << "Account Balances:" << endl << endl;
    RecursivePrint(root_);
}

void BST::RecursiveEmpty(Node *current_node)
{
    if (current_node == nullptr)
    {
        return;
    }

    RecursiveEmpty(current_node->left);
    RecursiveEmpty(current_node->right);
    delete current_node->account_ptr;
    current_node->account_ptr = nullptr;
    delete current_node;
    current_node = nullptr;

}

void BST::Empty()
{
    if (root_ == nullptr)
    {
        cerr << "ERROR: No accounts exist in binary search tree" << endl;
        return;
    }
    else
    {
        RecursiveEmpty(root_);
    }
}