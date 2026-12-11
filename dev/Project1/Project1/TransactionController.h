#pragma once
#include <vector>
#include "TransactionSummary.h"
#include "Transaction.h"
#include "User.h"

class TransactionController
{
protected:
	std::vector<Transaction*>& _transactions;
	User*& _activeUser;

public:
	TransactionController(std::vector<Transaction*>& transaction, User*& activeUser);

	TransactionStats GetTransactionStats() const;

	void RecentTransactions() const;

	void FinancialSummary();
};

