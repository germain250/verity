#include "Transaction.h"
#include "Helper.h"

Transaction::Transaction(
	const std::string& userId, 
	const std::string& transactionName, 
	const std::string& transactionDescription, 
	const long long amount) : 
	_transactionId(Helper::GenerateID("transaction")),
	_userId(userId),
	_transactionName(transactionName),
	_transactionDescription(transactionDescription),
	_amount(amount),
	_createdAt(Helper::NowIsoTimestamp())
{
	_transactionStatus = TransactionStatus::COMPLETED;
}

const std::string& Transaction::UserID() const
{
	return _userId;
}

const std::string& Transaction::TransactionID() const
{
	return _transactionId;
}


const std::string& Transaction::TransactionName() const
{
	return _transactionName;
}

void Transaction::TransactionName(const std::string& transactionName)
{
	_transactionName = transactionName;
}

const std::string& Transaction::TransactionDescription() const
{
	return _transactionDescription;
}

void Transaction::TransactionDescription(const std::string& transactionDescription)
{
	_transactionDescription = transactionDescription;
}

void Transaction::Recurring(const bool isRecurring)
{
	_isRecurring = isRecurring;
	_updatedAt = Helper::NowIsoTimestamp();
}

bool Transaction::IsRecurring() const
{
	return _isRecurring;
}

long long Transaction::Amount() const
{
	return _amount;
}

void Transaction::Amount(const long long amount)
{
	_amount = amount;
}

void Transaction::SetTransactionStatus(TransactionStatus transactionStatus)
{
	_transactionStatus = transactionStatus;
	_updatedAt = Helper::NowIsoTimestamp();
}

TransactionStatus Transaction::GetTransactionStatus() const
{
	return _transactionStatus;
}

const std::string& Transaction::CreatedAt() const
{
	return _createdAt;
}

const std::string& Transaction::UpdatedAt() const
{
	return _updatedAt;
}
