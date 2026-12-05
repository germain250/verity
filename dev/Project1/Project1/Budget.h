#pragma once

#include <string>
#include "Expense.h"
class Budget
{
private:
	std::string _budgetId;
	std::string _userId;
	std::string _name;

	ExpenseCategory _category;
	long long _limit;

	std::string _startDate;
	std::string _endDate;

	std::string _createdAt;
	std::string _updatedAt;
};

