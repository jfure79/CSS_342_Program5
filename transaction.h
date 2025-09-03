#ifndef TRANSACTION_H_
#define TRANSACTION_H_
#include <string>
#include <iostream>
using namespace std;

class Transaction
{
public:
    //constructor/destructor
    Transaction();
    Transaction(const Transaction &rhs);
    ~Transaction();
    
    //setters
    void SetType(char type);
    void SetFirstName(string first_name);
    void SetLastName(string last_name);
    void SetAccountID(int account_id);
    void SetFundType(int fund_type);
    void SetAmount(int amount);
    void SetTransferAccount(int transfer_account);
    void SetTransferFund(int transfer_fund);
    void SetError(string error);
    
    //getters
    char GetType() const;
    string GetFirstName() const;
    string GetLastName() const;
    int GetAccountID() const;
    int GetFundType() const;
    int GetAmount() const;
    int GetTransferAccount() const;
    int GetTransferFund() const;
    string GetError() const;

    //operator overloads
    friend istream& operator>>(istream& stream, Transaction &transaction);
    friend ostream& operator<<(ostream& stream, const Transaction &transaction);

    Transaction& operator=(const Transaction &rhs);

private:
    char type_;
    string first_name_;
    string last_name_;
    int account_id_;
    int fund_type_;
    int amount_;
    int transfer_account_;
    int transfer_fund_;
    string error_;
};
#endif