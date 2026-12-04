#include "App.h"
#include "Console.h"
#include "Helper.h"
#include <iostream>
#include <unordered_map>
#include "Income.h"
#include "Expense.h"
#include <iomanip>

void App::Run()
{
	bool running = true;

	while (true) {
		const MenuAction action = StartMenu();

		if (action == MenuAction::Exit) {
			break;
		}

		ExecuteMenuAction(action);
	}
}

MenuAction App::NavigateMenu(
	const std::string& title,
	const std::vector<MenuItem>& menu,
	bool isRoot) const
{
	// a vector to hold the menu labels
	std::vector<std::string> options;
	options.reserve(menu.size());

	// iterating through each item  of the menu and saving it's label in the options vector
	for (const auto& item : menu)
	{
		options.push_back(item.label);
	}

	while (true)
	{
		// get the choice of the user using PromptChoice console helper
		const int choice = Console::PromptChoice(title, options, !isRoot);

		// everytime the choice is 0, the action is either exit or none
		if (choice == 0)
		{
			return isRoot
				? MenuAction::Exit
				: MenuAction::None;
		}
		// get the selected  item
		const MenuItem& selected = menu[choice - 1];

		// calling the function recursively to re_render the menu 
		// using the selected's children if not emppty
		if (!selected.children.empty())
		{
			const MenuAction action = NavigateMenu(
				selected.label,
				selected.children,
				false
			);

			if (action != MenuAction::None)
				return action;

			continue;
		}

		// returning the action of the selected option
		return selected.action;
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
		LoginUser();
		break;
	case MenuAction::Register:
		RegisterUser();
		break;
	case MenuAction::About:
		AboutVerity();
		break;
	case MenuAction::FinancialSummary:
		FinancialSummary();
		break;
	case MenuAction::RecentTransactions:
		RecentTransactions();
		break;
	case MenuAction::ViewIncomes:
		break;
	case MenuAction::AddIncome:
		RecordIncome();
		break;
	case MenuAction::UpdateIncome:
		break;
	case MenuAction::RemoveIncome:
		break;
	case MenuAction::MyExpenses:
		break;
	case MenuAction::AddExpense:
		RecordExpense();
		break;
	case MenuAction::UpdateExpense:
		break;
	case MenuAction::RemoveExpense:
		break;
	case MenuAction::MyBudgets:
		break;
	case MenuAction::CreateBudget:
		break;
	case MenuAction::UpdateBudget:
		break;
	case MenuAction::RemoveBudget:
		break;
	case MenuAction::ListMyGroups:
		break;
	case MenuAction::CreateGroup:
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
		LogoutUser();
		break;
	case MenuAction::Exit:
		break;
	default:
		break;
	}
}
// Rendering the actual state based menu and returning
// MenuAction associated with the selected menu
MenuAction App::StartMenu() const
{
	static const std::vector<MenuItem> guestMenu = {
		{"Login", MenuAction::Login},
		{"Join Verity", MenuAction::Register},
		{"About Verity", MenuAction::About},
		{"Exit", MenuAction::Exit}
	}; // start menu for unauthenticated users

	static const std::vector<MenuItem> authenticatedMenu = {
		{
			"Overview", MenuAction::None, {
				{"Financial Summary", MenuAction::FinancialSummary},
				{"Recent Transactions", MenuAction::RecentTransactions}
			}
		},
		{
			"Incomes", MenuAction::None , {
				{"My Incomes", MenuAction::ViewIncomes},
				{"Add Income", MenuAction::AddIncome},
				{"Update Income", MenuAction::UpdateIncome},
				{"Remove Income", MenuAction::RemoveIncome}
			}
		},
		{
			"Expenses", MenuAction::None, {
				{"My Expenses", MenuAction::MyExpenses},
				{"Add Expense", MenuAction::AddExpense},
				{"Update Expense", MenuAction::UpdateExpense},
				{"Remove Expense", MenuAction::RemoveExpense}
			}
		},
		{
			"Budget", MenuAction::None, {
				{"My Budgets", MenuAction::MyBudgets},
				{"Create Budget", MenuAction::CreateBudget},
				{"Update Budget", MenuAction::UpdateBudget},
				{"Remove Budget", MenuAction::RemoveBudget}
			}
		},
		{
			"Groups", MenuAction::None ,{
				{"My Groups", MenuAction::ListMyGroups},
				{"Create Group", MenuAction::CreateGroup},
				{"Pending Invitations", MenuAction::PendingInvitations}
			}
		},
		{
			"My Account", MenuAction::None, {
				{"View Profile", MenuAction::ViewProfile},
				{"Change Password", MenuAction::ChangePassword},
				{
					"Preferences", MenuAction::None, {
						{"Color Settings", MenuAction::ColorSetting},
						{"Sound Settings", MenuAction::SoundSetting}
					}
				}
			}
		},
		{"Logout", MenuAction::Logout},
	}; // start meny for authenticated users

	// check if the user in session is avaialble and render the get their choice on the designated menu

	if (_activeUser == nullptr) {
		return NavigateMenu(
			"Welcome to Verity",
			guestMenu
		);
	}

	return NavigateMenu(
		"Welcome to Verity, " + _activeUser->FullName(),
		authenticatedMenu
	);
}

// A method that gets User details for registration
void App::RegisterUser()
{
	Console::PrintHeader("Create Account");

	while (true)
	{
		// get info from the user
		std::string fullName = Console::PromptText("Full Name");
		std::string userEmail = Console::PromptEmail("Email");
		std::string rawPassword = Console::PromptPassword("Password");

		// add the user to the users list after checking if the email is not in use by another user
		if (GetUser(userEmail) == nullptr) {
			_users.push_back(new User(fullName, userEmail, Helper::HashPassword(rawPassword)));
			Console::PrintSuccess("Registration Successful.");
			return;
		}

		Console::PrintError("Email is Taken, use a different email addresses.");
	}
}


// Login Method
void App::LoginUser()
{
	// Get user details
	std::string userEmail = Console::PromptEmail("Email");
	std::string password = Console::PromptPassword("Password");

	// Check if the users email exists in the users vector and the password matches
	for (auto& user : _users)
	{
		if (userEmail == user->UserEmail() && Helper::VerifyPassword(password, user->Password())) {
			// set the session
			_activeUser = user;
			Console::PrintSuccess("Logged In Successfully");
			return;
		}
	}
	// Error out incorrect credentials
	Console::PrintError("Incorrect email/password.");

}

// A method that destroy the session by setting the _activeUser to nullptr
void App::LogoutUser()
{
	if (Console::PromptConfirm("Are you sure you want to Log Out?")) {
		_activeUser = nullptr;
		Console::PrintSuccess("Logged Out successfully");
	}
}

void App::AboutVerity()
{
	Console::PrintHeader("About Verity");
	Console::PrintInfo("Verity tracks personal and group finances");
	std::cout << "Trusted by " << Console::Colorize(std::to_string(_users.size()), Console::ColorRole::Brand) << " Individuals.";
}

void App::RecordIncome()
{
	if (_activeUser == nullptr) return; // validate session for safety

	// Get User to Input the transaction details
	std::string transactionName = Console::PromptText("Income Name", true, 2, 50);
	std::string transactionDescription = Console::PromptText("Income Description", true, 10, 255);
	long long amount = Console::PromptMoneyCents("Amount");
	std::string source = Console::PromptText(
		"Income Source", true, 2, 100
	);
	// a vector of source as per defined IncomeSource enum
	const std::vector<std::string> categories = { "Salary", "Business", "Investment", "Gift", "Freelance", "Refund", "Other" };

	int choice = Console::PromptChoice(
		"Income Category", categories, false
	);
	// convert the choice to expected IncomeCategory enum
	IncomeCategory category = static_cast<IncomeCategory>(choice - 1);

	// Get User choose to make the transaction recurring or not
	bool isRecurring = Console::PromptConfirm(
		"Is this a monthly recurring income?"
	);

	// create a transaction on the heap using the constructor
	Income* income = new Income(
		_activeUser->UserID(),
		transactionName,
		transactionDescription,
		amount,
		category,
		source		
	);

	income->Recurring(isRecurring);

	// push the income in the transactions vector
	_transactions.push_back(income);

	Console::PrintSuccess("Income Created Successfully");
}

void App::RecordExpense()
{
	if (_activeUser == nullptr) return; // validate session for safety

	// Get User to Input the transaction details
	std::string transactionName = Console::PromptText("Expense Name", true, 2, 50);
	std::string transactionDescription = Console::PromptText("Expense Description", true, 10, 255);
	long long amount = Console::PromptMoneyCents("Amount");

	std::string payee = Console::PromptText(
		"Payee / Merchant", true, 2, 100
	);

	// expense categories as per the enum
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

	int choice = Console::PromptChoice("Expense Category", categories, false);

	// convert the choice int to expected ExpenseCategory enum type
	ExpenseCategory category = static_cast<ExpenseCategory>(choice - 1);

	// // Get User choose to make the expense recurring or not 
	bool isRecurring = Console::PromptConfirm("Is this a monthly recurring expense?");

	// create a transaction on the heap using the constructor
	Expense* expense = new Expense(
		_activeUser->UserID(),
		transactionName,
		transactionDescription,
		amount,
		category,
		payee
	);
	
	expense->Recurring(isRecurring);

	// push the transaction in the transactions vector
	_transactions.push_back(expense);

	Console::PrintSuccess("Expense Created Successfully");
}

void App::RecentTransactions()
{
	SetTransactionsOverview();

	const std::vector<std::string> headers = {
		"Transaction Type",
		"Transaction Name",
		"Transaction Description",
		"Recurring?",
		"Amount",
		"Status",
		"Created At",
	};
	std::vector<std::vector<std::string>> dataBody = {};

	for (const auto& [key, row] : _userTransactionsOverview) {

		// corresponsing to the count of fields transaction can have so far
		if (row.size() != 9) break;

		// Displaying only the transactions whose status is Completed
		if (row[6] == "Completed") {
			// Copying the row excluding first and last (transactionId and updatedAt)
			std::vector<std::string> displayRow(row.begin() + 1, row.end() - 1);
			dataBody.push_back(std::move(displayRow));
		}
	}

	Console::PrintTable(headers, dataBody);
}

TransactionStats App::GetTransactionStats() const
{
	// Create an Instance of TransactionStats struct
	TransactionStats stats;
	if (_activeUser == nullptr) {
		return stats;
	}

	// call Add method on each of the _transactions vector
	for (Transaction* transaction : _transactions) {

		// nullptr guard
		if (transaction == nullptr) continue;

		// filter only the transactions associated with the currently authenticated user
		if (transaction->UserID() != _activeUser->UserID()) continue;

		stats.Add(transaction);
	}
}

void App::FinancialSummary()
{
	// recheck authenitcation
	if (_activeUser == nullptr) return;

	// get user transaction stats
	const TransactionStats stats = GetTransactionStats();

	Console::PrintHeader("Verity - Financial Summary");

	// Financial Overview
	const long long balance = stats.Balance();

	std::cout << Console::Colorize("Available Balance", Console::ColorRole::Muted)
		<< '\n';

	std::cout << Colorize(
		Helper::FormatCurrency(balance),
		balance >= 0 ? Console::ColorRole::Success : Console::ColorRole::Error
	) << "\n\n";

	std::cout << Console::Colorize("Total Completed Income:  ", Console::ColorRole::Muted)
		<< Colorize(
			Helper::FormatCurrency(stats.income.completedTotal),
			Console::ColorRole::Success
		) << '\n';

	std::cout << Colorize("Total Completed Expenses: ", Console::ColorRole::Muted)
		<< Colorize(
			Helper::FormatCurrency(stats.expense.completedTotal),
			Console::ColorRole::Error
		) << '\n';

	std::cout << Colorize("Total Transactions:      ", Console::ColorRole::Muted)
		<< stats.Count() << '\n';

	std::cout << Console::Colorize("Savings Rate:            ", Console::ColorRole::Muted)
		<< std::fixed << std::setprecision(2)
		<< stats.SavingsRate() << "%\n\n";

	// Transaction Statistics
	std::cout << Console::Colorize("Transaction Statistics", Console::ColorRole::Brand)
		<< "\n\n";

	// Table Headers
	const std::vector<std::string> headers = {
		"Metric", "Income", "Expense"
	};

	// Overview table rows
	const std::vector<std::vector<std::string>> rows = {
		{
			"Completed Transactions",
			std::to_string(stats.income.completedCount),
			std::to_string(stats.expense.completedCount)
		},
		{
			"Pending Transactions",
			std::to_string(stats.income.pendingCount),
			std::to_string(stats.expense.pendingCount)
		},
		{
			"Failed Transactions",
			std::to_string(stats.income.failedCount),
			std::to_string(stats.expense.failedCount)
		},
		{
			"Recurring Transactions",
			std::to_string(stats.income.recurringCount),
			std::to_string(stats.expense.recurringCount)
		},
		{
			"Total Amount",
			Helper::FormatCurrency(stats.income.total),
			Helper::FormatCurrency(stats.expense.total)
		},
		{
			"Completed Amount",
			Helper::FormatCurrency(stats.income.completedTotal),
			Helper::FormatCurrency(stats.expense.completedTotal)
		},
		{
			"Pending Amount",
			Helper::FormatCurrency(stats.income.pendingTotal),
			Helper::FormatCurrency(stats.expense.pendingTotal)
		},
		{
			"Failed Amount",
			Helper::FormatCurrency(stats.income.failedTotal),
			Helper::FormatCurrency(stats.expense.failedTotal)
		},
		{
			"Recurring Amount",
			Helper::FormatCurrency(stats.income.recurringTotal),
			Helper::FormatCurrency(stats.expense.recurringTotal)
		},
		{
			"Highest Transaction",
			Helper::FormatCurrency(stats.income.highest),
			Helper::FormatCurrency(stats.expense.highest)
		},
		{
			"Lowest Transaction",
			Helper::FormatCurrency(stats.income.lowest),
			Helper::FormatCurrency(stats.expense.lowest)
		},
		{
			"Average Transaction",
			Helper::FormatCurrency(stats.income.Average()),
			Helper::FormatCurrency(stats.expense.Average())
		}
	};

	Console::PrintTable(headers, rows);

	// Projected Finances
	std::cout << '\n'
		<< Console::Colorize("Projected Finances", Console::ColorRole::Brand)
		<< "\n\n";

	const long long projectedBalance = stats.ProjectedBalance();
	const long long recurringBalance = stats.RecurringBalance();

	std::cout << Console::Colorize("Expected Income:          ", Console::ColorRole::Muted)
		<< Console::Colorize(
			Helper::FormatCurrency(stats.income.pendingTotal),
			Console::ColorRole::Success
		) << '\n';

	std::cout << Console::Colorize("Expected Expenses:        ", Console::ColorRole::Muted)
		<< Console::Colorize(
			Helper::FormatCurrency(stats.expense.pendingTotal),
			Console::ColorRole::Error
		) << '\n';

	std::cout << Colorize("Projected Balance:        ", Console::ColorRole::Muted)
		<< Console::Colorize(
			Helper::FormatCurrency(projectedBalance),
			projectedBalance >= 0
			? Console::ColorRole::Success
			: Console::ColorRole::Error
		) << '\n';

	std::cout << Console::Colorize("Monthly Recurring Net:    ", Console::ColorRole::Muted)
		<< Console::Colorize(
			Helper::FormatCurrency(recurringBalance),
			recurringBalance >= 0
			? Console::ColorRole::Success
			: Console::ColorRole::Error
		) << "\n\n";
}

void App::SetUserTransactions()
{
	// clear the userTransactions to avoid appending
	_userTransactions.clear();

	if (_transactions.empty() || _activeUser == nullptr) return;

	for (const auto& transaction : _transactions) {
		if (transaction->UserID() == _activeUser->UserID()) {
			_userTransactions.push_back(transaction);
		}
	}
}

// userTransactionOverview Setter implementation
void App::SetTransactionsOverview()
{
	_userTransactionsOverview.clear();
	SetUserTransactions();

	std::vector<std::string> transactionField;

	// iterate through
	size_t index = 0;
	const std::vector<std::string> statuses = { "Pending", "Completed", "Failed" };
	for (const auto& _userTransaction : _userTransactions) {
		const std::string transactionType =
			_userTransaction->GetTransactionType() == TransactionType::INCOME ?
			"Income" : "Expense";
		transactionField.push_back(_userTransaction->TransactionID());
		transactionField.push_back(transactionType);
		transactionField.push_back(_userTransaction->TransactionName());
		transactionField.push_back(_userTransaction->TransactionDescription());
		transactionField.push_back(_userTransaction->IsRecurring() ? "Yes" : "No");
		transactionField.push_back(Helper::FormatCurrency(_userTransaction->Amount()));
		transactionField.push_back(statuses[static_cast<int>(_userTransaction->GetTransactionStatus())]);
		transactionField.push_back(_userTransaction->CreatedAt());
		transactionField.push_back(_userTransaction->UpdatedAt());

		_userTransactionsOverview.insert({ std::to_string(index++) ,transactionField });

		transactionField.clear();
	}
}

void App::TransactionStatement()
{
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


// Private Utility method to Fetch the user associated with an email adress supplied
const User* App::GetUser(const std::string& userEmail) const
{
	for (const auto& user : _users) {
		if (user->UserEmail() == userEmail) {
			return user;
		}
	}

	return nullptr;
}
