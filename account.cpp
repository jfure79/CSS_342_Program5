#include "account.h"

Account::Account()
{
    first_name_ = "";
    last_name_ = "";
    id_ = -1;
    Fund mm("Money Market" , 200);
    fund_list_.push_back(mm);
    Fund pmm("Prime Money Market" , 0);
    fund_list_.push_back(pmm);
    Fund ltb("Long-Term Bond" , 0);
    fund_list_.push_back(ltb);
    Fund stb("Short-Term Bond" , 0);
    fund_list_.push_back(stb);
    Fund fhif("500 Index Fund" , 0);
    fund_list_.push_back(fhif);
    Fund cvf("Capital Value Fund" , 0);
    fund_list_.push_back(cvf);
    Fund gef("Growth Equity Fund" , 0);
    fund_list_.push_back(gef);
    Fund gif("Growth Index Fund" , 0);
    fund_list_.push_back(gif);
    Fund inf("International Fund" , 0);
    fund_list_.push_back(inf);
}

Account::Account(string first_name, string last_name, int id)
{
    first_name_ = first_name;
    last_name_ = last_name;
    id_ = id;
    Fund mm("Money Market" , 200);
    fund_list_.push_back(mm);
    Fund pmm("Prime Money Market" , 0);
    fund_list_.push_back(pmm);
    Fund ltb("Long-Term Bond" , 0);
    fund_list_.push_back(ltb);
    Fund stb("Short-Term Bond" , 0);
    fund_list_.push_back(stb);
    Fund fhif("500 Index Fund" , 0);
    fund_list_.push_back(fhif);
    Fund cvf("Capital Value Fund" , 0);
    fund_list_.push_back(cvf);
    Fund gef("Growth Equity Fund" , 0);
    fund_list_.push_back(gef);
    Fund gif("Growth Index Fund" , 0);
    fund_list_.push_back(gif);
    Fund inf("International Fund" , 0);
    fund_list_.push_back(inf);
}

Account::Account(const Account &rhs)
{
    *this = rhs;
}

Account::~Account()
{
}

string Account::GetFirstName() const
{
    return first_name_;
}

string Account::GetLastName() const
{
    return last_name_;
}

int Account::GetID() const
{
    return id_;
}

Fund Account::GetFund(int fund_type) const
{
    return fund_list_[fund_type];
}

bool Account::HasFunds(int fund_type, int amount)
{
    int funds_after = fund_list_[fund_type].GetFundBalance() - amount;
    if (funds_after < 0)
    {
        return false;
    }
    else
    {
        return true;
    }
}

void Account::Deposit(int fund_type, int amount, Transaction record)
{
    if (amount <= 0)
    {
        cerr << "ERROR: Cannot deposit amounts less than or equal to $0";
        record.SetError("(Failed)");
        Log(fund_type, record);
        return;
    }
    else
    {
        fund_list_[fund_type].Deposit(amount);
        Log(fund_type, record);
    }
}

bool Account::Withdraw(int fund_type, int amount, Transaction record)
{
    if (amount <= 0)
    {
        cerr << "ERROR: Cannot withdraw amounts less than or equal to $0" << endl;
        record.SetError("(Failed)");
        Log(fund_type, record);
        return false;
    }

    if (fund_list_[fund_type].GetFundBalance() >= amount)
    {
        Log(fund_type, record);
        return (fund_list_[fund_type].Withdraw(amount));
    }
    else if ((fund_type <= 1) && (fund_list_[0].GetFundBalance() + fund_list_[1].GetFundBalance() >= amount))
    {
        if (fund_type == 0)
        {
            return LinkedWithdraw(0, 1, amount);
        }
        else if (fund_type == 1)
        {
            return LinkedWithdraw(1, 0, amount);
        }
    }
    else if ((fund_type <= 3) && (fund_list_[2].GetFundBalance() + fund_list_[3].GetFundBalance() >= amount))
    {
        if (fund_type == 2)
        {
            return LinkedWithdraw(2, 3, amount);
        }
        else if (fund_type == 3)
        {
            return LinkedWithdraw(3, 2, amount);
        }
    }
    else
    {
        cerr << "ERROR: Not enough funds to withdraw $" << amount << " from " << GetFirstName() << " " 
        << GetLastName() << " " << fund_list_[fund_type].GetFundName() << endl;
        record.SetError("(Failed)");
        Log(fund_type, record);
        return false;
    }
    return false;
}

bool Account::LinkedWithdraw(int fund_type1, int fund_type2, int amount)
{
    int fund1_balance;
    int fund2_remainder;
    fund1_balance = fund_list_[fund_type1].GetFundBalance();
    fund2_remainder = amount - fund1_balance;

    Transaction linked_withdraw1;
    linked_withdraw1.SetType('W');
    linked_withdraw1.SetAccountID(id_);
    linked_withdraw1.SetFundType(fund_type1);
    linked_withdraw1.SetAmount(fund1_balance);

    Transaction linked_withdraw2;
    linked_withdraw2.SetType('W');
    linked_withdraw2.SetAccountID(id_);
    linked_withdraw2.SetFundType(fund_type2);
    linked_withdraw2.SetAmount(fund2_remainder);

    fund_list_[fund_type1].Withdraw(fund1_balance);
    fund_list_[fund_type1].Log(linked_withdraw1);
    fund_list_[fund_type2].Withdraw(fund2_remainder);
    fund_list_[fund_type2].Log(linked_withdraw2);
    return true;
}

void Account::Log(int fund_type, const Transaction record)
{
    fund_list_[fund_type].Log(record);
}

void Account::PrintFundHistory(int fund_type)
{
    cout << "Transaction History for " << first_name_ << " " << last_name_ << " " << fund_list_[fund_type].GetFundName() 
    << ": $" << fund_list_[fund_type].GetFundBalance() << endl;
    fund_list_[fund_type].PrintHistory();
    cout << endl;
}

void Account::PrintAccountHistory()
{
    cout << "Transaction History for " << first_name_ << " " << last_name_ << " by fund" << endl;
    for (int i = 0; i < fund_list_.size(); i++)
    {
        if (fund_list_[i].HistorySize() != 0)
        {
            cout << fund_list_[i].GetFundName() << ": $" << fund_list_[i].GetFundBalance() << endl;
            fund_list_[i].PrintHistory();
        }
    }
    cout << endl;
}

void Account::PrintFundBalances()
{
    for (int i = 0; i < fund_list_.size(); i++)
    {
        cout << "   " << fund_list_[i];
    }
}

ostream& operator<<(ostream &stream, const Account &account)
{
    stream << account.GetFirstName() << " " << account.GetLastName() << " Account ID: " << account.GetID() << endl;
    return stream;
}

Account& Account::operator=(const Account &rhs)
{
    first_name_ = rhs.GetFirstName();
    last_name_ = rhs.GetLastName();
    id_ = rhs.GetID();

    for (int i = 0; i < fund_list_.size(); i++)
    {
        fund_list_[i] = rhs.GetFund(i);
    }
    return *this;
}