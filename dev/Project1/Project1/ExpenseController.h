#pragma once
#include "TransactionController.h"
#include "BudgetRules.h"
class ExpenseController :
    public TransactionController
{
public:
    ExpenseController(std::vector<Transaction*>& transactions, User*& activeUser);

	void RecordExpense(const BudgetStats& stats);

	void ViewExpenses();

	void UpdateExpense();

	void DeleteExpense();
};

