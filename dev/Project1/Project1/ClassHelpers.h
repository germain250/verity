#pragma once
#include "TransactionSummary.h"
#include "User.h"
namespace ClassHelpers
{
	TransactionStats GetTransactionStats(std::vector<Transaction*>& _transactions, User* _activeUser);

};

