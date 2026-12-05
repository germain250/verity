#include "Budget.h"
#include "Helper.h"

Budget::Budget(
	const std::string& userId,
	const std::string& name,
	ExpenseCategory category,
	long long limit,
	std::string startDate,
	std::string endDate) :
	_budgetId(Helper::GenerateID("bgt")),
	_userId(userId),
	_name(name),
	_category(category),
	_limit(limit),
	_startDate(startDate),
	_endDate(endDate),
	_createdAt(Helper::NowIsoTimestamp()),
	_updatedAt("")
{
}

const std::string& Budget::BudgetID() const
{
	return _budgetId;
}

const std::string& Budget::userID() const
{
	return _userId;
}

ExpenseCategory Budget::Category() const
{
	return _category;
}

long long Budget::Limit() const
{
	return _limit;
}

const std::string& Budget::StartDate() const
{
	return _startDate;
}

const std::string Budget::EndDate() const
{
	return _endDate;
}

const std::string& Budget::CreatedAt() const
{
	return _createdAt;
}

const std::string& Budget::UpdatedAt() const
{
	return _updatedAt;
}

void Budget::Update(const std::string& name, ExpenseCategory category, long long limit, std::string startDate, std::string endDate)
{
	_name = name;
	_category = category;
	_limit = limit;
	_startDate = startDate;
	_endDate = endDate;
	_updatedAt = Helper::NowIsoTimestamp();
}

const std::string& Budget::Name() const
{
	return _name;
}