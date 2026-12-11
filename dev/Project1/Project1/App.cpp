#include "App.h"
#include "Console.h"
#include "Helper.h"
#include <iostream>
#include "Income.h"
#include "Expense.h"
#include <iomanip>


App::App() : 
	_authController(_users, _activeUser), 
	_incomeController(_transactions, _activeUser),
	_transactionController(_transactions, _activeUser),
	_expenseController(_transactions, _activeUser),
	_budgetController(_budgets, _activeUser, _transactions)
{
}

void App::Run()
{
	bool running = true;

	while (true) {
		const MenuAction action = Menu::StartMenu(_activeUser);

		if (action == MenuAction::Exit) {
			break;
		}

		ExecuteMenuAction(action);
	}
}

// Handle already implemented MenuAction
void App::ExecuteMenuAction(MenuAction action)
{
	switch (action)
	{
	case MenuAction::None:
		break;
	case MenuAction::Login:
		_authController.LoginUser();
		break;
	case MenuAction::Register:
		_authController.RegisterUser();
		break;
	case MenuAction::About:
		AboutVerity();
		break;
	case MenuAction::FinancialSummary:
		_transactionController.FinancialSummary();
		break;
	case MenuAction::RecentTransactions:
		_transactionController.RecentTransactions();
		break;
	case MenuAction::ViewIncomes:
		_incomeController.ViewIncomes();
		break;
	case MenuAction::AddIncome:
		_incomeController.RecordIncome();
		break;
	case MenuAction::UpdateIncome:
		_incomeController.UpdateIncome();
		break;
	case MenuAction::RemoveIncome:
		_incomeController.DeleteIncome();
		break;
	case MenuAction::MyExpenses:
		_expenseController.ViewExpenses();
		break;
	case MenuAction::AddExpense:
		_expenseController.RecordExpense();
		break;
	case MenuAction::UpdateExpense:
		_expenseController.UpdateExpense();
		break;
	case MenuAction::RemoveExpense:
		_expenseController.DeleteExpense();
		break;
	case MenuAction::MyBudgets:
		_budgetController.ViewBudgets();
		break;
	case MenuAction::CreateBudget:
		_budgetController.CreateBudget();
		break;
	case MenuAction::ViewBudgetDetails:
		_budgetController.DisplayBudgetDetails();
		break;
	case MenuAction::UpdateBudget:
		_budgetController.UpdateBudget();
		break;
	case MenuAction::RemoveBudget:
		_budgetController.DeleteBudget();
		break;
	case MenuAction::ListMyGroups:
		break;
	case MenuAction::CreateGroup:
		CreateGroup();
		break;
	case MenuAction::PendingInvitations:
		break;
	case MenuAction::ViewProfile:
		break;
	case MenuAction::ChangePassword:
		break;
	case MenuAction::ColorSetting:
		break;
	case MenuAction::SoundSetting:
		break;
	case MenuAction::Logout:
		_authController.Logout();
		break;
	case MenuAction::Exit:
		break;
	default:
		break;
	}
}

void App::AboutVerity()
{
	Console::PrintHeader("About Verity");
	Console::PrintInfo("Verity tracks personal and group finances");
	std::cout << "Trusted by " << Console::Colorize(std::to_string(_users.size()), Console::ColorRole::Brand) << " Individuals.";
}

App::~App()
{
	for (const auto& transaction : _transactions) {
		delete transaction;
	}

	_transactions.clear();

	for (const auto& user : _users) {
		delete user;
	}
	_users.clear();
	_activeUser = nullptr;
}

void App::CreateGroup()
{
	if (_activeUser == nullptr) return;
	Console::PrintHeader("Verity - Create Group");

	const std::string name = Console::PromptText("Group name");

	Group* group = new Group(name, _activeUser->UserID());

	_groups.push_back(group);

	Console::PrintSuccess("Successfully Created Group");
}


void App::InviteToGroup()
{
	if (_activeUser == nullptr) return;

}