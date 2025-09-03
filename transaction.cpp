#include "transaction.h"

Transaction::Transaction()
{
    type_ = ' ';
    first_name_ = "";
    last_name_ = "";
    account_id_ = -1;
    fund_type_ = -1;
    amount_ = -1;
    transfer_account_ = -1;
    transfer_fund_ = -1;
    error_ = "";
}

Transaction::Transaction(const Transaction &rhs)
{
    *this = rhs;
}

Transaction::~Transaction()
{
}

void Transaction::SetType(char type)
{
    type_ = type;
}

void Transaction::SetFirstName(string first_name)
{
    first_name_ = first_name;
}

void Transaction::SetLastName(string last_name)
{
    last_name_ = last_name;
}

void Transaction::SetAccountID(int account_id)
{
    account_id_ = account_id;
}

void Transaction::SetFundType(int fund_type)
{
    fund_type_ = fund_type;
}

void Transaction::SetAmount(int amount)
{
    amount_ = amount;
}

void Transaction::SetTransferAccount(int transfer_account)
{
    transfer_account_ = transfer_account;
}

void Transaction::SetTransferFund(int transfer_fund)
{
    transfer_fund_ = transfer_fund;
}

void Transaction::SetError(string error)
{
    error_ = error;
}

char Transaction::GetType() const
{
    return type_;
}

string Transaction::GetFirstName() const
{
    return first_name_;
}

string Transaction::GetLastName() const
{
    return last_name_;
}

int Transaction::GetAccountID() const
{
    return account_id_;
}

int Transaction::GetFundType() const
{
    return fund_type_;
}

int Transaction::GetAmount() const
{
    return amount_;
}

int Transaction::GetTransferAccount() const
{
    return transfer_account_;
}

int Transaction::GetTransferFund() const
{
    return transfer_fund_;
}

string Transaction::GetError() const
{
    return error_;
}

istream& operator>>(istream& stream, Transaction &transaction)
{
    char type = ' ';
    stream >> type;
    transaction.type_ = toupper(type);

    if (transaction.type_ == 'D')
    {
        stream >> transaction.account_id_ >> transaction.fund_type_ >> transaction.amount_;
    }
    else if (transaction.type_ == 'W')
    {
        stream >> transaction.account_id_ >> transaction.fund_type_ >> transaction.amount_;
    }
    else if (transaction.type_ == 'T')
    {
        stream >> transaction.account_id_ >> transaction.fund_type_ >> transaction.transfer_account_ 
        >> transaction.transfer_fund_ >> transaction.amount_;
    }
    else if (transaction.type_ == 'H')
    {
        stream >> transaction.account_id_;
    }
    else if (transaction.type_ == 'F')
    {
        stream >> transaction.account_id_ >> transaction.fund_type_;
    }
    else if (transaction.type_ == 'O')
    {
        stream >> transaction.account_id_ >> transaction.last_name_ >> transaction.first_name_;
    }
    else
    {
        cerr << "ERROR: No transaction type available for " << to_string(type) << endl;
    }
    return stream;
}

ostream& operator<<(ostream& stream, const Transaction &transaction)
{
    if (transaction.type_ == 'D')
    {
        stream << transaction.type_ << " " << transaction.account_id_ << " " << transaction.fund_type_ << " " 
        << transaction.amount_;
    }
    else if (transaction.type_ == 'W')
    {
        stream << transaction.type_ << " " << transaction.account_id_ << " " << transaction.fund_type_ << " " 
        << transaction.amount_;
    }
    else if (transaction.type_ == 'T')
    {
        stream << transaction.type_ << " " << transaction.account_id_ << " " << transaction.fund_type_ << " "
        << transaction.transfer_account_ << " " << transaction.transfer_fund_ << " " << transaction.amount_;
    }
    stream << " " << transaction.error_ << endl;

    return stream;
}

Transaction& Transaction::operator=(const Transaction &rhs)
{
    type_ = rhs.type_;
    first_name_ = rhs.first_name_;
    last_name_ = rhs.last_name_;
    account_id_ = rhs.account_id_;
    fund_type_ = rhs.fund_type_;
    amount_ = rhs.amount_;
    transfer_account_ = rhs.transfer_account_;
    transfer_fund_ = rhs.transfer_fund_;
    error_ = rhs.error_;
    return *this;
}
