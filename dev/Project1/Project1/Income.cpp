#include "Income.h"

Income::Income(
	const std::string& userId, 
	const std::string& transactionName, 
	const std::string& transactionDescription, 
	long long amount, 
	IncomeCategory category, 
	const std::string& source) : 

	Transaction(
		userId, 
		transactionName, 
		transactionDescription, 
		amount
	),
	_category(category),
	_source(source)
{
}

TransactionType Income::GetTransactionType() const
{
	return TransactionType::INCOME;
}

IncomeCategory Income::Category() const
{
	return _category;
}

void Income::Category(IncomeCategory category)
{
	_category = category;
}

const std::string& Income::source() const
{
	return _source;
}

void Income::Source(const std::string& source)
{
	_source = source;
}
