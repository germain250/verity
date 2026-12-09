#pragma once
#include <vector>
#include <string>
#include "User.h"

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

namespace Menu {
	// A method that navigates the full structure of the menu
	MenuAction NavigateMenu(
		const std::string& title,
		const std::vector<MenuItem>& menu,
		bool isRoot = true
	);

	// StartMenu to render and return the MenuAction of the selected menu
	MenuAction StartMenu(User* user);
}

