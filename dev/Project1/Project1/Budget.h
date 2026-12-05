#pragma once

#include <string>
#include "Expense.h"
class Budget
{
public:
	Budget(
		const std::string& userId,
		const std::string& name,
		ExpenseCategory category,
		long long limit,
		std::string startDate,
		std::string endDate );

	const std::string& BudgetID() const;
	const std::string& userID() const;
	const std::string& Name() const;

	ExpenseCategory Category() const;
	long long Limit() const;

	const std::string& StartDate() const;
	const std::string EndDate() const;

	const std::string& CreatedAt() const;
	const std::string& UpdatedAt() const;

	void Update(
		const std::string& name,
		ExpenseCategory category,
		long long limit,
		std::string startDate,
		std::string endDate);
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

