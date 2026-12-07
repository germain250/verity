#pragma once
#include "User.h"
#include "Transaction.h"
#include "TransactionSummary.h"
#include "Budget.h"
#include "BudgetController.h"
#include "Group.h"

enum class MenuAction {
	None,

	// Guest options
	Login,
	Register,
	About,

	// Overview
	FinancialSummary,
	RecentTransactions,

	// Income
	ViewIncomes,
	AddIncome,
	UpdateIncome,
	RemoveIncome,

	// Expense
	MyExpenses,
	AddExpense,
	UpdateExpense,
	RemoveExpense,

	// Budget
	MyBudgets,
	CreateBudget,
	ViewBudgetDetails,
	UpdateBudget,
	RemoveBudget,

	// Groups
	ListMyGroups,
	CreateGroup,
	PendingInvitations,

	// Account
	ViewProfile,
	ChangePassword,
	ColorSetting,
	SoundSetting,

	// sessions
	Logout,
	Exit
};


// a struct to accomodate the nested structure of the menu
// with the action to call per option
struct MenuItem
{
	std::string label;

	MenuAction action = MenuAction::None;

	std::vector<MenuItem> children;
};

class App
{
public:
	void Run();

	~App();

private:

	// A method that navigates the full structure of the menu
	MenuAction NavigateMenu(
		const std::string& title,
		const std::vector<MenuItem>& menu,
		bool isRoot = true
	) const;

	// A method that delegates the actions
	void ExecuteMenuAction(MenuAction action);

	// StartMenu to render and return the MenuAction of the selected menu
	MenuAction StartMenu() const;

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

	// Auth related
	User* _activeUser = new User("Mugisha Irakoze", "germainconnected@gmail.com", "Aisha@1234");
	std::vector<User*> _users;
	const User* GetUser(const std::string& userEmail) const;

	// Transaction related
	std::vector<Transaction*> _transactions;

	// Budget
	std::vector<Budget*> _budgets;

	//Groups
	std::vector<Group*> _groups;
};

