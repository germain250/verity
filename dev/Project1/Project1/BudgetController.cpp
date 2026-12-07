#include "BudgetController.h"

// Determine the current status of an individual budget
BudgetStatus BudgetSummary::Status(const std::string& date) const
{
    if (budget == nullptr) return BudgetStatus::EXPIRED;

    // Determine status based on the budget's period
    if (date < budget->StartDate())
        return BudgetStatus::UPCOMING;

    if (date > budget->EndDate())
        return BudgetStatus::EXPIRED;

    // Determine status based on actual spending
    if (IsExceeded())
        return BudgetStatus::EXCEEDED;

    if (IsLimitReached())
        return BudgetStatus::LIMIT_REACHED;

    return BudgetStatus::ACTIVE;
}


// Aggregate an eligible expense into the budget summary
void BudgetSummary::Add(Transaction* transaction)
{
    if (transaction == nullptr) return;

    // Only expenses contribute to budget utilization
    if (transaction->GetTransactionType() !=
        TransactionType::EXPENSE)
        return;

    const long long amount = transaction->Amount();

    switch (transaction->GetTransactionStatus())
    {
    case TransactionStatus::COMPLETED:

        expenses.push_back(transaction);

        spent += amount;
        completedCount++;

        break;

    case TransactionStatus::PENDING:

        expenses.push_back(transaction);

        pending += amount;
        pendingCount++;

        break;

    case TransactionStatus::FAILED:

        // Failed expenses do not contribute on the budget
        break;
    }
}


// Check whether the category is already covered by an active budget
bool BudgetStats::HasActiveBudget(ExpenseCategory category) const
{
    return activeCategories.find(category) != activeCategories.end();
}


// Retrieve the summary associated with an active category budget
const BudgetSummary* BudgetStats::FindActiveBudget(ExpenseCategory category) const
{
    const auto it = activeCategories.find(category);

    if (it == activeCategories.end()) return nullptr;

    // The map stores the corresponding index in budgets
    return &budgets[it->second];
}


// Retrieve a budget summary using its unique identifier
const BudgetSummary* BudgetStats::FindBudget(const std::string& budgetId) const
{
    for (const auto& summary : budgets)
    {
        if (summary.budget == nullptr) continue;

        if (summary.budget->BudgetID() == budgetId)
            return &summary;
    }

    return nullptr;
}


// Add an individual budget summary to the overall statistics
void BudgetStats::Add(const BudgetSummary& summary, const std::string& date)
{
    if (summary.budget == nullptr) return;

    // Capture the index before inserting the summary
    const std::size_t index = budgets.size();

    // Store all budgets
    budgets.push_back(summary);

    if (date < summary.budget->StartDate())
    {
        upcomingCount++;
        return;
    }

    if (date > summary.budget->EndDate())
    {
        expiredCount++;
        return;
    }

    // Only active budgets contribute to current financial totals
    activeCount++;

    totalLimit += summary.Limit();
    totalSpent += summary.spent;
    totalPending += summary.pending;

    // Associate the expense category with its budget summary index
    activeCategories.emplace(
        summary.budget->Category(),
        index
    );

    // Classify active budgets according to their utilization
    if (summary.IsExceeded())
    {
        exceededCount++;
    }
    else if (summary.IsLimitReached())
    {
        limitReachedCount++;
    }
    else if (summary.IsNearLimit())
    {
        nearLimitCount++;
    }
}

namespace BudgetController
{
    // Aggregate all eligible expenses for an individual budget
    BudgetSummary AggregateBudget(
        Budget* budget,
        const std::vector<Transaction*>& transactions,
        const std::string& excludedTransactionId
    )
    {
        BudgetSummary summary;

        if (budget == nullptr)
            return summary;

        summary.budget = budget;

        for (Transaction* transaction : transactions)
        {
            if (transaction == nullptr) continue;

            // Only consider transactions belonging to the budget owner
            if (transaction->UserID() != budget->UserID())
                continue;

            // Ignore income transactions
            if (transaction->GetTransactionType() !=
                TransactionType::EXPENSE)
                continue;

            if (transaction->TransactionID() ==
                excludedTransactionId)
                continue;

            // Downcast to access expense properties
            Expense* expense =
                dynamic_cast<Expense*>(transaction);

            if (expense == nullptr) continue;

            // Only expenses matching the budget category
            if (expense->Category() != budget->Category())
                continue;

            // Extract year-month-date from the ISO timestamp
            const std::string date =
                expense->CreatedAt().substr(0, 10);

            // Ignore expenses outside the budget period
            if (date < budget->StartDate() ||
                date > budget->EndDate())
                continue;

            // Delegate spending and count aggregation
            summary.Add(expense);
        }

        return summary;
    }


    // Aggregate statistics across all budgets belonging to a user
    BudgetStats AggregateBudgets(
        const std::string& userId,
        const std::vector<Budget*>& budgets,
        const std::vector<Transaction*>& transactions,
        const std::string& date,
        const std::string& excludedTransactionId
    )
    {
        BudgetStats stats;

        stats.budgets.reserve(budgets.size());

        for (Budget* budget : budgets)
        {
            if (budget == nullptr) continue;

            if (budget->UserID() != userId)
                continue;

            BudgetSummary summary = AggregateBudget(
                budget,
                transactions,
                excludedTransactionId
            );

            // Delegate overall aggregation to BudgetStats
            stats.Add(summary, date);
        }

        return stats;
    }


    // Validate whether a proposed expense fits within its budget
    BudgetValidation ValidateExpense(
        const BudgetStats& stats,
        ExpenseCategory category,
        long long amount
    )
    {
        BudgetValidation validation;

        validation.requestedAmount = amount;

        if (amount <= 0)
        {
            validation.allowed = false;
            validation.message = "Invalid expense amount.";

            return validation;
        }

        const BudgetSummary* summary =
            stats.FindActiveBudget(category);

        if (summary == nullptr)
        {
            validation.message =
                "No active budget for this category.";

            return validation;
        }

        validation.hasBudget = true;

        validation.budgetId = summary->budget->BudgetID();

        validation.limit = summary->Limit();
        validation.spent = summary->spent;
        validation.pending = summary->pending;
        validation.available = summary->Available();

        // Reject expenses exceeding the available budget capacity
        if (!summary->CanAfford(amount))
        {
            validation.allowed = false;

            validation.message =
                "Expense exceeds the available budget.";

            return validation;
        }

        // Calculate utilization after including the proposed expense
        const double projectedUtilization =
            static_cast<double>(validation.ProjectedSpending())
            / validation.limit * 100.0;

        // Warn the user when approaching the budget limit
        validation.nearLimit = projectedUtilization >= 80.0;

        if (validation.ProjectedRemaining() == 0)
        {
            validation.message =
                "This expense will exhaust the budget.";
        }
        else if (validation.nearLimit)
        {
            validation.message =
                "Expense is within budget but approaching the limit.";
        }
        else
        {
            validation.message =
                "Expense is within budget.";
        }

        return validation;
    }


    // Check whether a proposed budget overlaps an existing budget
    // belonging to the same user and covering the same category
    bool HasOverlappingBudget(
        const std::vector<Budget*>& budgets,
        const std::string& userId,
        ExpenseCategory category,
        const std::string& startDate,
        const std::string& endDate,
        const std::string& excludedBudgetId
    )
    {
        for (const Budget* budget : budgets)
        {
            if (budget == nullptr) continue;

            if (budget->UserID() != userId)
                continue;

            if (budget->Category() != category)
                continue;

            if (budget->BudgetID() == excludedBudgetId)
                continue;

            // Two inclusive date ranges overlap when the start
            // of each range occurs before or on the other's end
            const bool overlaps =
                startDate <= budget->EndDate() &&
                endDate >= budget->StartDate();

            if (overlaps)
                return true;
        }

        return false;
    }
}