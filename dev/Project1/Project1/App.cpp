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
	_expenseController(_transactions, _activeUser)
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
		ViewBudgets();
		break;
	case MenuAction::CreateBudget:
		CreateBudget();
		break;
	case MenuAction::ViewBudgetDetails:
		DisplayBudgetDetails();
		break;
	case MenuAction::UpdateBudget:
		UpdateBudget();
		break;
	case MenuAction::RemoveBudget:
		DeleteBudget();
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


void App::CreateBudget()
{
	// auth check
	if (_activeUser == nullptr) return;

	//Get the user's inputs

	std::string name = Console::PromptText("Budget name", true, 2, 20);

	const std::vector<std::string> categories = {
		"Food",
		"Housing",
		"Transportation",
		"Utilities",
		"Education",
		"Healthcare",
		"Entertainment",
		"Shopping",
		"Subscriptions",
		"Other"
	};

	int categoryChoice = Console::PromptChoice("Choose a category", categories, false);

	ExpenseCategory category = static_cast<ExpenseCategory>(categoryChoice -1);

	long long limit = Console::PromptMoneyCents("Maximum spending amount");

	std::string startDate = "";
	std::string endDate = "";

	// Get the users confirmation to start the budget now or after some days
	const bool startNow = Console::PromptConfirm("Start the budget today?");

	int startOffsetDays = 0;

	if (startNow) {
		startDate = Helper::NowIsoTimestamp();
	}
	else {
		startOffsetDays = Console::PromptInt(
			"Start the budget in how many days from today?", 1, 365);
		startDate = Helper::AddDays(Helper::NowIsoTimestamp(), startOffsetDays);
	}

	// Confirm from the user whether the budget remains active until deleted
	const bool keepUntilDeleted = Console::PromptConfirm(
		"Keep this budget active until manually deleted?");

	if (keepUntilDeleted) {
		endDate = "9999-12-31";
	}

	const int activeDays = Console::PromptInt("How many days should the budget stay active after its start date?", 1, 365);

	endDate = Helper::AddDays(startDate, activeDays);

	startDate = startDate.substr(0, 10);
	endDate = endDate.substr(0, 10);

	Budget* budget = new Budget(
		_activeUser->UserID(),
		name,
		category,
		limit,
		startDate,
		endDate
	);

	_budgets.push_back(budget);

	Console::PrintSuccess("Budget has been created successsfully");
	
}

BudgetStats App::GetBudgetStats(const std::string& excludedTransactionId) const
{
	// if there is no auth user
	if (_activeUser == nullptr) return BudgetStats{};
	return BudgetRules::AggregateBudgets(
		_activeUser->UserID(),
		_budgets,
		_transactions,
		Helper::NowIsoTimestamp().substr(0, 10),
		excludedTransactionId
	);
}
// A utility to list available options and select one for delete, update details operations
Budget* App::SelectBudget(const std::string& title) const
{
	if (_activeUser == nullptr) return nullptr;

	const BudgetStats stats= GetBudgetStats();

	if (stats.budgets.empty()) {
		Console::PrintInfo("You have no registered Budget!");
		return nullptr;
	}

	const std::vector<std::string> categories = {
		"Food",
		"Housing",
		"Transportation",
		"Utilities",
		"Education",
		"Healthcare",
		"Entertainment",
		"Shopping",
		"Subscriptions",
		"Other"
	};

	std::vector<std::string> options;
	options.reserve(stats.Count());
	
	for (const auto& summary : stats.budgets) {
		Budget* budget = summary.budget;

		options.push_back(
			categories.at(static_cast<size_t>(
				budget->Category())) + "-" + Helper::FormatCurrency(budget->Limit()) +
			" (" + budget->StartDate() + " to " + budget->EndDate() + ")"
		);
	}

	const int choice = Console::PromptChoice(title, options, true);

	// return the choosen budget
	return stats.budgets[choice - 1].budget;

}

void App::ViewBudgets()
{
	if (_activeUser == nullptr) return;

	Console::PrintHeader("Verity - My Budgets");

	const BudgetStats stats = GetBudgetStats();

	if (stats.budgets.empty()) {
		Console::PrintInfo("You have no registered Budgets");
		return;
	}

	const std::string today = Helper::NowIsoTimestamp().substr(0, 10);

	const std::vector<std::string> categories = {
		"Food",
		"Housing",
		"Transportation",
		"Utilities",
		"Education",
		"Healthcare",
		"Entertainment",
		"Shopping",
		"Subscriptions",
		"Other"
	};

	const std::vector<std::string> statuses = { "Upcoming","Active","Limit Reached","Exceeded","Expired" };

	const std::vector<std::string> headers = {
		"Category",
		"Limit",
		"Spent",
		"Pending",
		"Available",
		"Usage",
		"Status"
	};

	std::vector<std::vector<std::string>> rows;

	rows.reserve(stats.Count());

	for (const auto& summary : stats.budgets) {
		const std::string utilization = std::to_string(summary.Utilization()) + "%";

		rows.push_back({
			categories.at(static_cast<size_t>(summary.budget->Category())),
			Helper::FormatCurrency(summary.Limit()),
			Helper::FormatCurrency(summary.spent),
			Helper::FormatCurrency(summary.pending),
			Helper::FormatCurrency(summary.Available()),
			utilization,
			statuses.at(static_cast<size_t>(
				summary.Status(today)
			))
		});

	}

	Console::PrintTable(headers, rows);

	Console::PrintHeader("Active Budget Overview");

	Console::PrintTable(
		{ "Metric", "Value" },
		{
			{"Total Budget", Helper::FormatCurrency(stats.totalLimit)},
			{"Total Spent", Helper::FormatCurrency(stats.totalSpent)},
			{"Total Pending", Helper::FormatCurrency(stats.totalPending)},
			{"Total Available", Helper::FormatCurrency(stats.Available())},
			{"Active Budgets", std::to_string(stats.activeCount)},
			{"Upcoming Budgets", std::to_string(stats.upcomingCount)},
			{"Expired Budgets", std::to_string(stats.expiredCount)},
			{"Exceeded budgets", std::to_string(stats.exceededCount)},
			{"Budgets Near Limit", std::to_string(stats.nearLimitCount)}
		}
	);

}

void App::DisplayBudgetDetails()
{
	if (_activeUser == nullptr) return;

	Console::PrintHeader("Verity - Budget Details");
	// prompt and select a budget from a list of all budgets
	Budget* selected = SelectBudget("Select a budget");

	if (selected == nullptr) return;

	// get the aggregated data associated with the selected budget
	const BudgetSummary summary =
		BudgetRules::AggregateBudget(
			selected,
			_transactions
		);

	const std::vector<std::string> categories = {
		"Food",
		"Housing",
		"Transportation",
		"Utilities",
		"Education",
		"Healthcare",
		"Entertainment",
		"Shopping",
		"Subscriptions",
		"Other"
	};

	const std::vector<std::string> statuses = {
		"Upcoming",
		"Active",
		"Limit Reached",
		"Exceeded",
		"Expired"
	};

	const std::string today =
		Helper::NowIsoTimestamp().substr(0, 10);

	const std::string utilization = std::to_string(summary.Utilization()) + "%";
	const std::string projectedUtilization = std::to_string(summary.ProjectedUtilization()) + "%";

	// Print the Budget Information table
	Console::PrintTable(
		{ "Budget Information", "Value" },
		{
			{"Budget ID", selected->BudgetID()},
			{
				"Category",
				categories.at(static_cast<std::size_t>(
					selected->Category()
				))
			},
			{"Start Date", selected->StartDate()},
			{"End Date", selected->EndDate()},
			{
				"Status",
				statuses.at(static_cast<std::size_t>(
					summary.Status(today)
				))
			},
			{
				"Budget Limit",
				Helper::FormatCurrency(summary.Limit())
			},
			{
				"Completed Expenses",
				Helper::FormatCurrency(summary.spent)
			},
			{
				"Pending Expenses",
				Helper::FormatCurrency(summary.pending)
			},
			{
				"Committed Amount",
				Helper::FormatCurrency(summary.Committed())
			},
			{
				"Remaining Amount",
				Helper::FormatCurrency(summary.Remaining())
			},
			{
				"Available Amount",
				Helper::FormatCurrency(summary.Available())
			},
			{"Utilization", utilization},
			{"Projected Utilization", projectedUtilization},
			{
				"Completed Transactions",
				std::to_string(summary.completedCount)
			},
			{
				"Pending Transactions",
				std::to_string(summary.pendingCount)
			}
		}
	);

	Console::PrintHeader("Associated Expenses");
	std::vector<Transaction*> expenses = summary.expenses;
	if (expenses.empty())
	{
		Console::PrintInfo(
			"No expenses associated with this budget."
		);

		return;
	}

	Helper::PrintTransactions(expenses);
}

void App::UpdateBudget()
{
	Console::PrintHeader("Verity - Update Budget");

	Budget* selected = SelectBudget("Select a budget to update");
	if (selected == nullptr) return;

	const std::vector<std::string> categories = {
		"Food",
		"Housing",
		"Transportation",
		"Utilities",
		"Education",
		"Healthcare",
		"Entertainment",
		"Shopping",
		"Subscriptions",
		"Other"
	};

	const BudgetSummary current = BudgetRules::AggregateBudget(selected, _transactions);

	// Display current budget's information

	Console::PrintTable(
		{ "Field", "Current Value" },
		{
			{"Category", categories.at(static_cast<size_t>(selected->Category()))},
			{"Limit", Helper::FormatCurrency(selected->Limit())},
			{"Commited", Helper::FormatCurrency(current.Committed())},
			{"Start Date", selected->StartDate()},
			{"End Date", selected->EndDate()}
		}
	);
	const std::string name = Console::PromptText("Updated Budget name", true, 2, 20);
	const int choice = Console::PromptChoice("Update Budget Category", categories, false);

	const ExpenseCategory category = static_cast<ExpenseCategory>(choice - 1);

	const long long limit = Console::PromptMoneyCents("Update Budget Limit");

	if(
		BudgetRules::HasOverlappingBudget(
			_budgets,
			_activeUser->UserID(),
			category,
			selected->StartDate(), 
			selected->EndDate(), 
			selected->BudgetID()))
	{
		Console::PrintError("The proposed budget overlaps an existing budget");
		return;
	}
	// Create a temporary copy to evaluate the proposed changes
	Budget proposed = *selected;

	proposed.Update(name, category, limit);

	// Aggregate expenses against the proposed budget definition
	const BudgetSummary projected =	BudgetRules::AggregateBudget(&proposed, _transactions);

	if (projected.Committed() > limit)
	{
		Console::PrintError(
			"Budget limit cannot be lower than committed expenses."
		);

		Console::PrintTable(
			{ "Metric", "Amount" },
			{
				{"Proposed Limit",Helper::FormatCurrency(limit)},
				{"Committed Expenses",Helper::FormatCurrency(projected.Committed())},
				{"Shortfall",Helper::FormatCurrency(projected.Committed() - limit)}
			}
		);

		return;
	}

	// Confirm before applying changes
	if (!Console::PromptConfirm("Save budget changes?"))
	{
		Console::PrintInfo("Budget update cancelled.");
		return;
	}

	selected->Update(name, category, limit);

	Console::PrintSuccess("Budget updated successfully.");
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


void App::DeleteBudget()
{
	Console::PrintHeader("Verity - Delete Budget");
	Budget* selected = SelectBudget("Select budget to delete");
	if (selected == nullptr) return;

	const BudgetSummary summary = BudgetRules::AggregateBudget(selected, _transactions);

	// Show the user the Info they are about to delete
	Console::PrintTable(
		{ "Budget Information", "Value" },
		{
			{"Budget ID", selected->BudgetID()},
			{"Start Date", selected->StartDate()},
			{"End Date", selected->EndDate()},
			{
				"Budget Limit",
				Helper::FormatCurrency(summary.Limit())
			},
			{
				"Amount Spent",
				Helper::FormatCurrency(summary.spent)
			},
			{
				"Associated Expenses",
				std::to_string(summary.expenses.size())
			}
		}
	);

	Console::PrintInfo("Deleting this budget will not delete associated expenses");

	if (!Console::PromptConfirm("Are you sure you want to delete this budget?")) {
		Console::PrintInfo("Budget deletion cancelled.");
		return;
	}

	auto it = std::find(_budgets.begin(), _budgets.end(), selected);

	if (it == _budgets.end()) {
		Console::PrintError("Budget not found");
		return;
	}

	delete *it;
	_budgets.erase(it);

	Console::PrintSuccess("Budget deleted Successfully.");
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