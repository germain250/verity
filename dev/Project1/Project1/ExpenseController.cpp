#include "ExpenseController.h"
#include "Expense.h"
#include "Console.h"
#include "Helper.h"
#include <iostream>
#include "BudgetRules.h"

ExpenseController::ExpenseController(std::vector<Transaction*>& transactions, User*& activeUser) :
	TransactionController(transactions, activeUser)
{

}

void ExpenseController::RecordExpense()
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

	const BudgetStats stats = {}; // want it to compile for now

	const BudgetValidation validation = BudgetRules::ValidateExpense(stats, category, amount);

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

void ExpenseController::ViewExpenses()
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

void ExpenseController::UpdateExpense()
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

void ExpenseController::DeleteExpense()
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