#pragma once

#include <vector>
#include "User.h"
#include "Budget.h"
#include "BudgetRules.h"


class BudgetController
{
private:
	std::vector<Budget*>& _budgets;
	User*& _activeUser;
	std::vector<Transaction*>& _transactions;

public:
	BudgetController(
		std::vector<Budget*>& budgets,
		User*& activeUser,
		std::vector<Transaction*>& transactions
	);

	BudgetStats GetBudgetStats(
		const std::string& excludedTransactionId = ""
	) const;

	Budget* SelectBudget(const std::string& title) const;

	void ViewBudgets();

	void CreateBudget();

	void DisplayBudgetDetails();

	void UpdateBudget();

	void DeleteBudget();
};

