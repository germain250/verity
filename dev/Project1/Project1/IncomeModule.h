#pragma once
#include "TransactionSummary.h"

namespace IncomeModule {
	void RecordIncome(std::vector<Transaction*>& _transactions, User* _activeUser);

	void ViewIncomes(std::vector<Transaction*>& _transactions, User* _activeUser);

	void UpdateIncome(std::vector<Transaction*>& _transactions, User* _activeUser);

	void DeleteIncome(std::vector<Transaction*>& _transactions, User* _activeUser);
}

