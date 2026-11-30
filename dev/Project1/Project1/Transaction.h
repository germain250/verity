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
		const TransactionType& transactionType, 
		const std::string& transactionName, 
		const std::string& transactionDescription, 
		const long long amount
	);

	const std::string& UserID() const;

	const std::string& TransactionID() const;

	const TransactionType& GetTransactionType() const;

	const std::string& TransactionName() const;

	const std::string& TransactionDescription() const;

	void IsRecurring(const bool isRecurring);

	bool IsRecurring() const;

	long long Amount() const;

	void SetTransactionStatus(const TransactionStatus& transactionStatus);

	const TransactionStatus& GetTransactionStatus() const;

	const std::string& CreatedAt() const;

	const std::string& UpdatedAt() const;

private:
	std::string _transactionId;
	std::string _userId;
	TransactionType _transactionType;
	std::string _transactionName;
	std::string _transactionDescription;
	bool _isRecurring = false;
	long long _amount;
	TransactionStatus _transactionStatus = TransactionStatus::PENDING;
	std::string _createdAt;
	std::string _updatedAt = "";
};

