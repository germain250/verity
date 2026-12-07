#pragma once
#include <string>
#include <vector>
enum class TransactionType {
	INCOME,
	EXPENSE
};

enum class TransactionStatus {
	PENDING,
	COMPLETED,
	FAILED
};

class Transaction
{
public:
	// virtual default destructor
	virtual ~Transaction() = default;

	const std::string& UserID() const;

	const std::string& TransactionID() const;

	virtual TransactionType GetTransactionType() const = 0;

	const std::string& TransactionName() const;

	void TransactionName(const std::string& transactionName);

	const std::string& TransactionDescription() const;

	void TransactionDescription(const std::string& transactionDescription);

	void Recurring(const bool isRecurring);

	bool IsRecurring() const;

	long long Amount() const;

	void Amount(const long long amount);

	void SetTransactionStatus(TransactionStatus transactionStatus);

	TransactionStatus GetTransactionStatus() const;

	const std::string& CreatedAt() const;

	const std::string& UpdatedAt() const;

protected:
	// constructor accessible by the derived classes
	Transaction(
		const std::string& userId,
		const std::string& transactionName,
		const std::string& transactionDescription,
		const long long amount
	);

protected:
	std::string _transactionId;
	std::string _userId;
	std::string _transactionName;
	std::string _transactionDescription;
	bool _isRecurring = false;
	long long _amount;
	TransactionStatus _transactionStatus = TransactionStatus::PENDING;
	std::string _createdAt;
	std::string _updatedAt = "";
};

