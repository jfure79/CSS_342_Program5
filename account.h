#ifndef ACCOUNT_H_
#define ACCOUNT_H_
#include <string>
#include <iostream>
#include <vector>
#include "fund.h"
using namespace std;

class Account
{
public:
    Account();
    Account(string first_name, string last_name, int id);
    Account(const Account &rhs);
    ~Account();

    string GetFirstName() const;
    string GetLastName() const;
    int GetID() const;
    Fund GetFund(int fund_type) const;

    bool HasFunds(int fund_type, int amount);
    void Deposit(int fund_type, int amount, Transaction record);
    bool Withdraw(int fund_type, int amount, Transaction record);
    bool LinkedWithdraw(int fund_type1, int fund_type2, int amount);
    void Log(int fund_type, const Transaction record);
    void PrintFundHistory(int fund_type);
    void PrintAccountHistory();
    void PrintFundBalances();

    friend ostream& operator<<(ostream &stream, const Account &account);

    Account& operator=(const Account &rhs);

private:
    string first_name_;
    string last_name_;
    int id_;
    vector<Fund> fund_list_;


};
#endif