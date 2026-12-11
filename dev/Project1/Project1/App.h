#pragma once
#include "User.h"
#include "Transaction.h"
#include "TransactionSummary.h"
#include "Budget.h"
#include "BudgetRules.h"
#include "Group.h"
#include "Menu.h"
#include "AuthController.h"
#include "TransactionController.h"
#include "IncomeController.h"

class App
{
public:
	App();

	void Run();

	~App();

private:

	// A method that delegates the actions
	void ExecuteMenuAction(MenuAction action);

	void AboutVerity();

	// Authenticated Methods

	void RecordExpense();

	void ViewExpenses();

	void UpdateExpense();

	void DeleteExpense();

	void CreateBudget();

	// Budget utilities
	BudgetStats GetBudgetStats(
		const std::string& excludedTransactionId = ""
	) const;

	Budget* SelectBudget(const std::string& title) const;

	void ViewBudgets();

	void DisplayBudgetDetails();

	void UpdateBudget();

	void DeleteBudget();

	void CreateGroup();

	Group* SelectGroup(const std::string& title) const;

	void InviteToGroup();

	void JoinGroup();

	// Auth related
	User* _activeUser = nullptr;
	std::vector<User*> _users;

	AuthController _authController;

	TransactionController _transactionController;

	IncomeController _incomeController;


	// Transaction related
	std::vector<Transaction*> _transactions;

	// Budget
	std::vector<Budget*> _budgets;

	//Groups
	std::vector<Group*> _groups;
};

