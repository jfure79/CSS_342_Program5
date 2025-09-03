#ifndef FUND_H_
#define FUND_H_
#include <iostream>
#include <vector>
#include <string>
#include "transaction.h"
using namespace std;

class Fund
{
public:
    Fund();
    Fund(string fund_name, int fund_balance);
    Fund(const Fund &rhs);
    ~Fund();

    string GetFundName() const;
    int GetFundBalance() const;
    int HistorySize() const;
    Transaction GetTransaction(int place) const;

    void Deposit(int amount);
    bool Withdraw(int amount);
    void Log(const Transaction record);
    void PrintHistory();

    friend ostream& operator<<(ostream& stream, const Fund &fund);
    
    Fund& operator=(const Fund &rhs);

private:
    string fund_name_;
    int fund_balance_;
    vector<Transaction> fund_history_;

};
#endif