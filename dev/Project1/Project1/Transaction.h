#pragma once
#include <string>
#include <vector>
enum TransactionType {
	INCOME,
	EXPENSE
};

enum TransactionStatus {
	PENDING,
	COMPLETED,
	FAILED
};

class Transaction
{
public:
	Transaction(
		const std::string& userId, 
		TransactionType& transactionType, 
		const std::string& transactionName, 
		const std::string& transactionDescription, 
		const long long amount
	);

	const std::string& UserID() const;

	const std::string& TransactionID() const;

	const TransactionType& GetTransactionType() const;

	const std::string& TransactionName() const;

	const std::string& TransactionDescription() const;

	bool IsRecurring() const;

	long long Amount() const;

	const TransactionStatus& GetTransactionStatus() const;

	const std::string& CreatedAt() const;

	const std::string& UpdatedAt() const;

private:
	std::string _userId;
	std::string _transactionId;
	TransactionType _transactionType;
	std::string _transactionName;
	std::string _transactionDescription;
	bool isRecurring = false;
	long long _amount;
	TransactionStatus _transactionStatus = TransactionStatus::PENDING;
	std::string createdAt;
	std::string updatedAt;
};

