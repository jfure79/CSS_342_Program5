#include "bank.h"

int main(int argc, char* argv[])
{
    if (argc == 2)
    {
        char *file_name;
        file_name = argv[1];

        Bank banker;
        if (banker.ReadTransactions(file_name))
        {
            banker.ExecuteTransactions();
            banker.PrintAccounts();
        }
    }
    else
    {
        cerr << "ERROR: Jolly Banker did not execute properly. Please enter executeable name followed by file name" << endl;
    }
}