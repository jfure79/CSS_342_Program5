#include "bank.h"

Bank::Bank()
{
}

Bank::~Bank()
{
}

bool Bank::ReadTransactions(string file_name)
{
    ifstream file;
    Transaction t_data;
    file.open(file_name);
    if (!file.is_open())
    {
        cerr << file_name << " cannot be opened" << endl;
        return false;
    }
    else
    {
        while (!file.eof())
        {
            file >> t_data;
            transaction_list_.push(t_data);
        }
        file.close();
        return true;
    }
}

void Bank::ExecuteTransactions()
{
    if (transaction_list_.empty())
    {
        cerr << "ERROR: No transactions to execute in bank" << endl;
    }

    while(!transaction_list_.empty())
    {
        if (transaction_list_.front().GetType() == 'O')
        {
            string first = transaction_list_.front().GetFirstName();
            string last = transaction_list_.front().GetLastName();
            int id = transaction_list_.front().GetAccountID();
            Account o_account(first, last, id);
            account_tree_.Insert(&o_account);
        }
        else if (transaction_list_.front().GetType() == 'D')
        {
            Account *find_account;
            int find_id = transaction_list_.front().GetAccountID();
            if (account_tree_.Search(find_id, find_account))
            {
                find_account->Deposit(transaction_list_.front().GetFundType(), transaction_list_.front().GetAmount(), transaction_list_.front());
            }
            else
            {
                cerr << "ERROR: Could not deposit $" << transaction_list_.front().GetAmount() << ". Account ID " 
                << find_id << " not found" << endl;
            }
        }
        else if (transaction_list_.front().GetType() == 'W')
        {
            Account *find_account;
            int find_id = transaction_list_.front().GetAccountID();
            if (account_tree_.Search(find_id, find_account))
            {
                if (find_account->HasFunds(transaction_list_.front().GetFundType(), transaction_list_.front().GetAmount()))
                {
                    find_account->Withdraw(transaction_list_.front().GetFundType(), transaction_list_.front().GetAmount(), transaction_list_.front());
                }
                else
                {
                    find_account->Withdraw(transaction_list_.front().GetFundType(), transaction_list_.front().GetAmount(), transaction_list_.front());
                }
            }
            else
            {
                cerr << "ERROR: Account ID " << find_id << " not found. Transferral refused" << endl;
            }
        }
        else if (transaction_list_.front().GetType() == 'T')
        {
            Account *find_account1;
            Account *find_account2;
            int find_id1 = transaction_list_.front().GetAccountID();
            int find_id2 = transaction_list_.front().GetTransferAccount();
            if (account_tree_.Search(find_id2, find_account2))
            {
                if(account_tree_.Search(find_id1, find_account1))
                {
                    if (find_account1->Withdraw(transaction_list_.front().GetFundType(), transaction_list_.front().GetAmount(), transaction_list_.front()))
                    {
                        find_account2->Deposit(transaction_list_.front().GetTransferFund(), transaction_list_.front().GetAmount(), transaction_list_.front());
                    }
                }
                else
                {
                    cerr << "ERROR: Account " << find_id1 << " not found. Transferral refused" << endl;
                }
            }
            else
            {
                cerr << "ERROR: Account " << find_id2 << " not found. Transferral refused" << endl;
            }
        }
        else if (transaction_list_.front().GetType() == 'H')
        {
            Account *find_account;
            int find_id = transaction_list_.front().GetAccountID();
            if (account_tree_.Search(find_id, find_account))
            {
                find_account->PrintAccountHistory();
            }
            else
            {
                cerr << "ERROR: Could not print history for Account ID: " << find_id << ". Account ID: " << find_id << " not found" << endl;
            }
        }
        else if (transaction_list_.front().GetType() == 'F')
        {
            Account *find_account;
            int find_id = transaction_list_.front().GetAccountID();
            if (account_tree_.Search(find_id, find_account))
            {
                if ((transaction_list_.front().GetFundType() >= 0) && (transaction_list_.front().GetFundType() < 9))
                {
                    find_account->PrintFundHistory(transaction_list_.front().GetFundType());
                }
                else
                {
                    cerr << "ERROR: Fund type " << transaction_list_.front().GetFundType() << " does not exist" << endl;
                }
            }
            else
            {
                cerr << "ERROR: Could not print history for Account ID: " << find_id 
                << ". Account ID: " << find_id << " not found" << endl;
            }
        }
        else
        {
            cerr << "ERROR: Transaction type " << to_string(transaction_list_.front().GetType()) << " does not exist" << endl;
        }
        transaction_list_.pop();
    }
}

void Bank::PrintAccounts()
{
    account_tree_.PrintTree();
}