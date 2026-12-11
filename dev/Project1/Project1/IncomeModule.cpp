#include "IncomeModule.h"
#include "Console.h"
#include "Income.h"
#include "ClassHelpers.h"
#include "Helper.h"


void IncomeModule::RecordIncome(std::vector<Transaction*>& _transactions, User* _activeUser)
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
void IncomeModule::ViewIncomes(std::vector<Transaction*>& _transactions, User* _activeUser)
{
	Console::PrintHeader("My Incomes");
	// get the stats
	TransactionStats stats = ClassHelpers::GetTransactionStats(_transactions, _activeUser);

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

void IncomeModule::UpdateIncome(std::vector<Transaction*>& _transactions, User* _activeUser)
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

void IncomeModule::DeleteIncome(std::vector<Transaction*>& _transactions, User* _activeUser)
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