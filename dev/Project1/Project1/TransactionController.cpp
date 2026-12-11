#include "Transaction.h"
#include "Console.h"
#include "Helper.h"
#include "TransactionSummary.h"
#include <iostream>
#include <iomanip>
#include "TransactionController.h"

TransactionController::TransactionController(std::vector<Transaction*>& transaction, User*& activeUser) :
	_transactions(transaction), _activeUser(activeUser)
{
}

TransactionStats TransactionController::GetTransactionStats() const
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

void TransactionController::RecentTransactions() const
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

void TransactionController::FinancialSummary()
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