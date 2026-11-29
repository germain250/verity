#include "Transaction.h"
#include "Helper.h"

Transaction::Transaction(
	const std::string& userId, 
	const TransactionType& transactionType, 
	const std::string& transactionName, 
	const std::string& transactionDescription, 
	const long long amount) : 
	_transactionId(Helper::GenerateID("transaction")),
	_userId(userId),
	_transactionType(transactionType),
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

const TransactionType& Transaction::GetTransactionType() const
{
	return _transactionType;
}

const std::string& Transaction::TransactionName() const
{
	return _transactionName;
}

const std::string& Transaction::TransactionDescription() const
{
	return _transactionDescription;
}

void Transaction::IsRecurring(const bool isRecurring)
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

void Transaction::SetTransactionStatus(const TransactionStatus& transactionStatus)
{
	_transactionStatus = transactionStatus;
	_updatedAt = Helper::NowIsoTimestamp();
}

const TransactionStatus& Transaction::GetTransactionStatus() const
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
