#include "Expense.h"
#include "Helper.h"

Expense::Expense(
	const std::string& userId, 
	const std::string& transactionName, 
	const std::string& transactionDescription, 
	long long amount, 
	ExpenseCategory category, 
	const std::string& payee) : 

	Transaction(
		userId,
		transactionName,
		transactionDescription,
		amount
	),
	_category(category),
	_payee(payee)
{
}

TransactionType Expense::GetTransactionType() const
{
	return TransactionType::EXPENSE;
}

ExpenseCategory Expense::Category() const
{
	return _category;
}

const std::string& Expense::Payee() const
{
	return _payee;
}

void Expense::Update(
	const std::string& transactionName, 
	const std::string& transactionDescription, 
	long long amount, 
	ExpenseCategory category, 
	const std::string& payee)
{
	_transactionName = transactionName;
	_transactionDescription = transactionDescription;
	_amount = amount;
	_category = category;
	_payee = payee;
	_updatedAt = Helper::NowIsoTimestamp();

}
