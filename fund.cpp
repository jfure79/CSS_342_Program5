#include "fund.h"

Fund::Fund()
{
    fund_name_ = "";
    fund_balance_ = 0;
    
}

Fund::Fund(string fund_name, int fund_balance)
{
    fund_name_ = fund_name;
    fund_balance_ = fund_balance;
}

Fund::Fund(const Fund &rhs)
{
    *this = rhs;
}

Fund::~Fund()
{
}

string Fund::GetFundName() const
{
    return fund_name_;
}

int Fund::GetFundBalance() const
{
    return fund_balance_;
}

int Fund::HistorySize() const
{
    return fund_history_.size();
}

Transaction Fund::GetTransaction(int place) const
{
    return fund_history_[place];
}

void Fund::Deposit(int amount)
{
    fund_balance_ += amount;
}

bool Fund::Withdraw(int amount)
{
    fund_balance_ -= amount;
    return true;
}

void Fund::Log(const Transaction record)
{
    fund_history_.push_back(record);
}

void Fund::PrintHistory()
{
    if (fund_history_.size() == 0)
    {
        return;
    }
    else
    {
        for (int i = 0; i < fund_history_.size(); i++)
        {
            cout << "   " << fund_history_[i];
        }
    }
}

ostream& operator<<(ostream& stream, const Fund &fund)
{
    stream << fund.GetFundName() << ": $" << fund.GetFundBalance() << endl;
    return stream;
}

Fund& Fund::operator=(const Fund &rhs)
{
    fund_name_ = rhs.GetFundName();
    fund_balance_ = rhs.GetFundBalance();
    fund_history_.clear();
    for (int i = 0; i < rhs.HistorySize(); i++)
    {
        Transaction temp(rhs.GetTransaction(i));
        fund_history_.push_back(temp);
    }
    return *this;
}