#include "App.h"
#include "Console.h"
#include "Helper.h"
#include <iostream>
#include "Income.h"
#include "Expense.h"
#include <iomanip>

void App::Run()
{
	std::cout << Helper::NowIsoTimestamp();
	bool running = true;

	while (true) {
		const MenuAction action = StartMenu();

		if (action == MenuAction::Exit) {
			break;
		}

		ExecuteMenuAction(action);
	}
}

MenuAction App::NavigateMenu(const std::string& title, const std::vector<MenuItem>& menu, bool isRoot) const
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
		ViewIncomes();
		break;
	case MenuAction::AddIncome:
		RecordIncome();
		break;
	case MenuAction::UpdateIncome:
		UpdateIncome();
		break;
	case MenuAction::RemoveIncome:
		DeleteIncome();
		break;
	case MenuAction::MyExpenses:
		ViewExpenses();
		break;
	case MenuAction::AddExpense:
		RecordExpense();
		break;
	case MenuAction::UpdateExpense:
		UpdateExpense();
		break;
	case MenuAction::RemoveExpense:
		DeleteExpense();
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
				{"View Budget Details",  MenuAction::ViewBudgetDetails},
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

	// Validate Expense against budget

	const BudgetStats stats = GetBudgetStats();

	const BudgetValidation validation = BudgetController::ValidateExpense(stats, category, amount);

	if (!validation.allowed) {
		Console::PrintError(validation.message);
		return;
	}

	if (validation.hasBudget)
	{
		Console::PrintHeader("Budget Impact");

		Console::PrintTable(
			{ "Metric", "Amount" },
			{
				{
					"Budget Limit",
					Helper::FormatCurrency(validation.limit)
				},
				{
					"Currently Committed",
					Helper::FormatCurrency(
						validation.spent + validation.pending
					)
				},
				{
					"Available Before Expense",
					Helper::FormatCurrency(validation.available)
				},
				{
					"Proposed Expense",
					Helper::FormatCurrency(amount)
				},
				{
					"Projected Spending",
					Helper::FormatCurrency(
						validation.ProjectedSpending()
					)
				},
				{
					"Available After Expense",
					Helper::FormatCurrency(
						validation.ProjectedRemaining()
					)
				}
			}
		);

		if (validation.nearLimit)
		{
			Console::PrintWarning(validation.message);
		}
		else
		{
			Console::PrintInfo(validation.message);
		}
	}

	// // Get User choose to make the expense recurring or not 
	bool isRecurring = Console::PromptConfirm("Is this a monthly recurring expense?");

	// Display final expense details before saving
	Console::PrintHeader("Expense Summary");

	Console::PrintTable(
		{ "Field", "Value" },
		{
			{"Name", transactionName},
			{"Description", transactionDescription},
			{"Payee", payee},
			{"Category", categories[choice - 1]},
			{"Amount", Helper::FormatCurrency(amount)},
			{"Recurring", isRecurring ? "Yes" : "No"}
		}
	);

	if (!Console::PromptConfirm("Confirm and save expense?"))
	{
		Console::PrintInfo("Expense creation cancelled.");
		return;
	}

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
	Console::PrintHeader("Recent Transaction");
	// get the stats
	TransactionStats stats = GetTransactionStats();

	Helper::PrintTransactions(stats.transactions);

	// Print Total Completed Income
	std::cout << Console::Colorize("Total Completed Income:  ", Console::ColorRole::Muted)
		<< Colorize(
			Helper::FormatCurrency(stats.income.completedTotal),
			Console::ColorRole::Success
		) << '\n';

	// Print Total Completed Expenses
	std::cout << Colorize("Total Completed Expenses: ", Console::ColorRole::Muted)
		<< Colorize(
			Helper::FormatCurrency(stats.expense.completedTotal),
			Console::ColorRole::Error
		) << '\n';

	std::cout << "\n";

	// Print Balance
	const long long balance = stats.Balance();

	std::cout << Console::Colorize("Available Balance", Console::ColorRole::Muted)
		<< '\n';

	std::cout << Colorize(
		Helper::FormatCurrency(balance),
		balance >= 0 ? Console::ColorRole::Success : Console::ColorRole::Error
	) << "\n\n";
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
	return stats;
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

void App::ViewIncomes()
{
	Console::PrintHeader("My Incomes");
	// get the stats
	TransactionStats stats = GetTransactionStats();

	Helper::PrintTransactions(stats.income.transactions);

	// Print Total Completed Income
	std::cout << Console::Colorize("Total Completed Income:  ", Console::ColorRole::Muted)
		<< Colorize(
			Helper::FormatCurrency(stats.income.completedTotal),
			Console::ColorRole::Success
		) << '\n';
	// Expected Income
	std::cout << Console::Colorize("Expected Income:   ", Console::ColorRole::Muted)
		<< Console::Colorize(
			Helper::FormatCurrency(stats.income.pendingTotal),
			Console::ColorRole::Success
		) << '\n';
}

void App::UpdateIncome()
{
	if (_activeUser == nullptr) return;

	Console::PrintHeader("Verity - Update Income");

	const TransactionStats stats = GetTransactionStats();

	const auto& incomes = stats.income.transactions;

	std::vector<Income*> eligibleIncomes;
	std::vector<std::string> options;

	eligibleIncomes.reserve(incomes.size());
	options.reserve(incomes.size());

	// Collect eligible incomes and their corresponding options
	for (Transaction* transaction : incomes)
	{
		if (transaction == nullptr) continue;

		if (transaction->GetTransactionStatus() !=
			TransactionStatus::COMPLETED) continue;

		Income* income = dynamic_cast<Income*>(transaction);

		if (income == nullptr) continue;

		eligibleIncomes.push_back(income);

		options.push_back(
			income->TransactionName() + " - " +
			Helper::FormatCurrency(income->Amount())
		);
	}

	if (eligibleIncomes.empty())
	{
		Console::PrintInfo("You have no eligible incomes to update.");
		return;
	}

	// Select income
	const int choice = Console::PromptChoice(
		"Choose an income to update", options, false
	);

	if (choice < 1 ||
		static_cast<std::size_t>(choice) > eligibleIncomes.size())
		return;

	Income* selected = eligibleIncomes[choice - 1];

	const std::vector<std::string> categories = {
		"Salary",
		"Business",
		"Investment",
		"Gift",
		"Freelance",
		"Refund",
		"Other"
	};

	// Display existing income details
	Console::PrintHeader("Current Income Details");

	Console::PrintTable(
		{ "Field", "Current Value" },
		{
			{"Transaction ID", selected->TransactionID()},
			{"Name", selected->TransactionName()},
			{"Description", selected->TransactionDescription()},
			{"Amount", Helper::FormatCurrency(selected->Amount())},
			{"Source", selected->source()},
			{"Category", categories[
				static_cast<std::size_t>(selected->Category())
			]},
			{"Recurring", selected->IsRecurring() ? "Yes" : "No"},
			{"Created At", selected->CreatedAt()},
			{"Updated At", selected->UpdatedAt()}
		}
	);

	// Collect updated values
	std::string transactionName = Console::PromptText(
		"Update income name", true, 2, 50
	);

	std::string transactionDescription = Console::PromptText(
		"Update income description", true, 10, 255
	);

	long long amount = Console::PromptMoneyCents(
		"Update amount"
	);

	std::string source = Console::PromptText(
		"Update income source", true, 2, 100
	);

	const int categoryChoice = Console::PromptChoice(
		"Update income category", categories, false
	);

	if (categoryChoice < 1 ||
		static_cast<std::size_t>(categoryChoice) > categories.size())
		return;

	IncomeCategory category =
		static_cast<IncomeCategory>(categoryChoice - 1);

	bool isRecurring = Console::PromptConfirm(
		selected->IsRecurring()
		? "Keep this as a monthly recurring income?"
		: "Set this as a monthly recurring income?"
	);

	// Confirm changes before modifying the object
	if (!Console::PromptConfirm("Save changes to this income?"))
	{
		Console::PrintInfo("Income update cancelled.");
		return;
	}

	selected->TransactionName(transactionName);
	selected->TransactionDescription(transactionDescription);
	selected->Amount(amount);
	selected->Source(source);
	selected->Category(category);
	selected->Recurring(isRecurring);

	Console::PrintSuccess("Income updated successfully.");
}

void App::DeleteIncome()
{
	Console::PrintHeader("Verity - Delete Income");

	const TransactionStats stats = GetTransactionStats();

	std::vector<Transaction*> incomes = stats.income.transactions;

	if (incomes.empty()) {
		Console::PrintInfo("You have no saved Incomes");
		return;
	}
	std::vector<std::string> options;
	options.reserve(incomes.size());
	for (const auto& income : incomes) {
		options.push_back(income->TransactionName() + "-" + Helper::FormatCurrency(income->Amount()));
	}

	int choice = Console::PromptChoice("Choose an income to delete", options);

	if (!Console::PromptConfirm("Are you sure you want to delete selected income?"))
	{
		Console::PrintInfo("Deletion cancelled.");
	}

	incomes.erase(incomes.begin() + choice - 1);

	Console::PrintSuccess("Income deleted successfully.");
}

void App::ViewExpenses()
{
	Console::PrintHeader("My Expenses");
	// get the stats
	TransactionStats stats = GetTransactionStats();

	Helper::PrintTransactions(stats.expense.transactions);

	// Print Total Completed Expense
	std::cout << Console::Colorize("Total Completed Expenses:  ", Console::ColorRole::Muted)
		<< Colorize(
			Helper::FormatCurrency(stats.expense.completedTotal),
			Console::ColorRole::Error
		) << '\n';
	// Expected Expense
	std::cout << Console::Colorize("Expected Expense:   ", Console::ColorRole::Muted)
		<< Console::Colorize(
			Helper::FormatCurrency(stats.expense.pendingTotal),
			Console::ColorRole::Error
		) << '\n';
}

void App::UpdateExpense()
{
	if (_activeUser == nullptr) return;

	Console::PrintHeader("Verity - Update Expense");

	const TransactionStats stats = GetTransactionStats();

	const auto& expenses = stats.expense.transactions;

	std::vector<Expense*> eligibleExpenses;
	std::vector<std::string> options;

	eligibleExpenses.reserve(expenses.size());
	options.reserve(expenses.size());

	// Collect eligible incomes and their corresponding options
	for (Transaction* transaction : expenses)
	{
		if (transaction == nullptr) continue;

		if (transaction->GetTransactionStatus() !=
			TransactionStatus::COMPLETED) continue;

		Expense* expense = dynamic_cast<Expense*>(transaction);

		if (expense == nullptr) continue;

		eligibleExpenses.push_back(expense);

		options.push_back(
			expense->TransactionName() + " - " +
			Helper::FormatCurrency(expense->Amount())
		);
	}

	if (eligibleExpenses.empty())
	{
		Console::PrintInfo("You have no eligible expenses to update.");
		return;
	}

	// Select income
	const int choice = Console::PromptChoice(
		"Choose an expense to update", options, false
	);

	if (choice < 1 ||
		static_cast<std::size_t>(choice) > eligibleExpenses.size())
		return;

	Expense* selected = eligibleExpenses[choice - 1];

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

	// Display existing income details
	Console::PrintHeader("Current Expense Details");

	Console::PrintTable(
		{ "Field", "Current Value" },
		{
			{"Transaction ID", selected->TransactionID()},
			{"Name", selected->TransactionName()},
			{"Description", selected->TransactionDescription()},
			{"Amount", Helper::FormatCurrency(selected->Amount())},
			{"Payee/Merchant", selected->Payee()},
			{"Category", categories[
				static_cast<std::size_t>(selected->Category())
			]},
			{"Recurring", selected->IsRecurring() ? "Yes" : "No"},
			{"Created At", selected->CreatedAt()},
			{"Updated At", selected->UpdatedAt()}
		}
	);

	// Collect updated values
	std::string transactionName = Console::PromptText(
		"Update expense name", true, 2, 50
	);

	std::string transactionDescription = Console::PromptText(
		"Update expense description", true, 10, 255
	);

	long long amount = Console::PromptMoneyCents(
		"Update amount"
	);

	std::string payee = Console::PromptText(
		"Update Payee/Merchant", true, 2, 100
	);

	const int categoryChoice = Console::PromptChoice(
		"Update expense category", categories, false
	);

	if (categoryChoice < 1 ||
		static_cast<std::size_t>(categoryChoice) > categories.size())
		return;

	ExpenseCategory category =
		static_cast<ExpenseCategory>(categoryChoice - 1);

	bool isRecurring = Console::PromptConfirm(
		selected->IsRecurring()
		? "Keep this as a monthly recurring expense?"
		: "Set this as a monthly recurring expense?"
	);

	// Confirm changes before modifying the object
	if (!Console::PromptConfirm("Save changes to this expense?"))
	{
		Console::PrintInfo("Expense update cancelled.");
		return;
	}

	selected->Update(transactionName, transactionDescription, amount, category, payee);

	Console::PrintSuccess("Income updated successfully.");
}

void App::DeleteExpense()
{
	Console::PrintHeader("Verity - Delete Expense");

	const TransactionStats stats = GetTransactionStats();

	std::vector<Transaction*> expenses = stats.expense.transactions;

	if (expenses.empty()) {
		Console::PrintInfo("You have no saved Expenses");
		return;
	}
	std::vector<std::string> options;
	options.reserve(expenses.size());
	for (const auto& expense : expenses) {
		options.push_back(expense->TransactionName() + "-" + Helper::FormatCurrency(expense->Amount()));
	}

	int choice = Console::PromptChoice("Choose an expense to delete", options);

	if (!Console::PromptConfirm("Are you sure you want to delete selected expense?"))
	{
		Console::PrintInfo("Deletion cancelled.");
	}

	expenses.erase(expenses.begin() + choice - 1);

	Console::PrintSuccess("Expense deleted successfully.");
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
	return BudgetController::AggregateBudgets(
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
		BudgetController::AggregateBudget(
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

	const BudgetSummary current = BudgetController::AggregateBudget(selected, _transactions);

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
		BudgetController::HasOverlappingBudget(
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
	const BudgetSummary projected =	BudgetController::AggregateBudget(&proposed, _transactions);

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

	const BudgetSummary summary = BudgetController::AggregateBudget(selected, _transactions);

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
