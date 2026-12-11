#pragma once
#include "TransactionController.h"
class IncomeController :
    public TransactionController
{
public:
    IncomeController(std::vector<Transaction*>& transactions, User*& activeUser);

    void RecordIncome();

    void ViewIncomes();

    void UpdateIncome();

    void DeleteIncome();
};

