#pragma once
#include "User.h"
#include "Transaction.h"
#include "TransactionSummary.h"
#include "Budget.h"
#include "BudgetRules.h"
#include "Group.h"
#include "Menu.h"
#include "AuthController.h"

class App
{
public:
	App();

	void Run();

	~App();

private:

	// A method that delegates the actions
	void ExecuteMenuAction(MenuAction action);

	void RegisterUser();

	void LoginUser();

	void LogoutUser();

	void AboutVerity();

	// Authenticated Methods

	void RecordIncome();

	void RecordExpense();

	// A method to visualize statements

	void RecentTransactions();

	TransactionStats GetTransactionStats() const;

	void FinancialSummary();

	void ViewIncomes();

	void UpdateIncome();

	void DeleteIncome();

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


	// Transaction related
	std::vector<Transaction*> _transactions;

	// Budget
	std::vector<Budget*> _budgets;

	//Groups
	std::vector<Group*> _groups;
};

