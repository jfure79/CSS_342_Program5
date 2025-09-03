#ifndef BANK_H_
#define BANK_H_
#include <queue>
#include <iostream>
#include <fstream>
#include "bst.h"
#include "transaction.h"

class Bank
{
public:
    Bank();
    ~Bank();

    bool ReadTransactions(string file_name);
    void ExecuteTransactions();
    void PrintAccounts();

private:
    queue<Transaction> transaction_list_;
    BST account_tree_;

};
#endif