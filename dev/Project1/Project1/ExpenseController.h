#pragma once
#include "TransactionController.h"
class ExpenseController :
    public TransactionController
{
public:
    ExpenseController(std::vector<Transaction*>& transactions, User*& activeUser);

	void RecordExpense();

	void ViewExpenses();

	void UpdateExpense();

	void DeleteExpense();
};

