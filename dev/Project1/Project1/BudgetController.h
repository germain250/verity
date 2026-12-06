#pragma once
#include "Budget.h"
#include <unordered_map>

enum class BudgetStatus {
	UPCOMING,
	ACTIVE,
	LIMIT_REACHED,
	EXCEEDED,
	EXPIRED
};

struct BudgetSummary {
	Budget* budget = nullptr;
	std::vector<Transaction*> expenses;

	long long spent = 0;
	long long pending = 0;

	int completedCount = 0;
	int pendingCount = 0;

	long long Limit() const {
		return budget != nullptr ? budget->Limit() : 0;
	}

	long long Remaining() const {
		return Limit() - spent;
	}

	long long Committed() const {
		return spent + pending;
	}

	long long Available() const {
		return Limit() - Committed();
	}

	// Percentage of the already spent

	double Utilization() const {
		if (Limit() <= 0) return 0.0;

		return static_cast<double>(spent) / Limit() * 100.00;
	}

	double ProjectedUtilization() const {
		if (Limit() <= 0) return 0.0;

		return static_cast<double>(Committed()) / Limit() * 100.00;
	}

	bool IsExceeded() const {
		return spent > Limit();
	}

	bool IsLimitReached() const {
		return spent >= Limit();
	}

	bool IsNearLimit(double threshold = 80.0) const {
		return Utilization() >= threshold;
	}

	bool CanAfford(long long amount) const {
		return amount > 0 && amount <= Available();
	}

	bool IsActive(const std::string& date) const {
		return 
			budget != nullptr && 
			date >= budget->StartDate() && 
			date <= budget->EndDate();
	}

	BudgetStatus Status(const std::string& date) const;

	void Add(Transaction* transaction);

};

// Aggregated data associated with all budgets by the user
struct BudgetStats {
	std::vector<BudgetSummary> budgets;

	long long totalLimit = 0;
	long long totalSpent = 0;
	long long totalPending = 0;

	int activeCount = 0;
	int upcomingCount = 0;
	int expiredCount = 0;
	int exceededCount = 0;

	int limitReachedCount = 0;
	int nearLimitCount = 0;

	// Indexes of currently active budgets
	std::unordered_map<ExpenseCategory, size_t> activeCategories;

	size_t Count() const {
		return budgets.size();
	}

	long long Remaining() const {
		return totalLimit - totalSpent;
	}

	long long Available() const {
		return totalLimit - totalSpent - totalPending;
	}

	double Utilization() const {
		if (totalLimit <= 0) return 0.0;

		return static_cast<double>(totalSpent) / totalLimit * 100.0;
	}

	bool HasActiveBudget(ExpenseCategory category) const;

	const BudgetSummary* FindActiveBudget(ExpenseCategory category) const;

	const BudgetSummary* FindBudget(const std::string& budgetId) const;

	void Add(const BudgetSummary& summary, const std::string& date);
};

struct BudgetValidation {
	bool allowed = true;
	bool hasBudget = false;
	bool nearLimit = false;

	long long limit = 0;
	long long spent = 0;
	long long pending = 0;
	long long requestedAmount = 0;
	long long available = 0;

	std::string budgetId;
	std::string message;

	long long ProjectedSpending() const {
		return spent + pending + requestedAmount;
	}

	long long ProjectedRemaining() const {
		return limit - ProjectedSpending();
	}

	long long ExcessAmount() const {
		return hasBudget && ProjectedSpending() > limit ? ProjectedSpending() - limit : 0;
	}
};

namespace BudgetController {

	// return aggregated budget data
	BudgetSummary AggregateBudget(
		Budget* budget, 
		const std::vector<Transaction*>& transactions, 
		const std::string& excludedTransactionId = ""
	);

	// return Aggregated data across all budgets
	BudgetStats AggregateBudgets(
		const std::string& userId,
		const std::vector<Budget*>& budgets,
		const std::vector<Transaction*>& transactions,
		const std::string& date,
		const std::string& excludedTransactionId = ""
	);

	// Return BudgetValidation booleans to validate the expense before saving
	BudgetValidation ValidateExpense(
		const BudgetStats& stats,
		ExpenseCategory category,
		long long amount
	);

	// Method to validate an already actve budget covering a certain category
	bool HasOverlappingBudget(
		const std::vector<Budget*>& budgets,
		const std::string& userId,
		ExpenseCategory category,
		const std::string& startDate,
		const std::string& endDate,
		const std::string& excludedBudgetId = ""
	);
}

