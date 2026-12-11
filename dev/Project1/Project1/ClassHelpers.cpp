#include "ClassHelpers.h"

TransactionStats ClassHelpers::GetTransactionStats(std::vector<Transaction*>& _transactions, User* _activeUser)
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