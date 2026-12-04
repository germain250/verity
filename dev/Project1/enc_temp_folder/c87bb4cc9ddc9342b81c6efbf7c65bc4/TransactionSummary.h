#pragma once
#include "Transaction.h";

struct TransactionSummary
{
	std::vector<Transaction*> transactions;

	long long total = 0;
	long long completedTotal = 0;
	long long pendingTotal = 0;
	long long failedTotal = 0;
	long long recurringTotal = 0;

	long long highest = 0;
	long long lowest = 0;

	std::size_t completedCount = 0;
	std::size_t pendingCount = 0;
	std::size_t failedCount = 0;
	std::size_t recurringCount = 0;

	std::size_t Count() const
	{
		return transactions.size();
	}

	long long Average() const
	{
		return transactions.empty()
			? 0
			: total / static_cast<long long>(transactions.size());
	}

    void Add(Transaction* transaction)
    {
        if (transaction == nullptr) return;

        long long amount = transaction->Amount();

        if (transactions.empty() || amount < lowest)
            lowest = amount;

        if (transactions.empty() || amount > highest)
            highest = amount;

        transactions.push_back(transaction);

        total += amount;

        switch (transaction->GetTransactionStatus())
        {
        case TransactionStatus::COMPLETED:
            completedTotal += amount;
            completedCount++;
            break;

        case TransactionStatus::PENDING:
            pendingTotal += amount;
            pendingCount++;
            break;

        case TransactionStatus::FAILED:
            failedTotal += amount;
            failedCount++;
            break;
        }

        if (transaction->IsRecurring() &&
            transaction->GetTransactionStatus() != TransactionStatus::FAILED)
        {
            recurringTotal += amount;
            recurringCount++;
        }
    }
};


struct TransactionStats
{
    TransactionSummary income;
    TransactionSummary expense;

    long long Balance() const
    {
        return income.completedTotal - expense.completedTotal;
    }

    long long ProjectedBalance() const
    {
        return Balance()
            + income.pendingTotal
            - expense.pendingTotal;
    }

    long long RecurringBalance() const
    {
        return income.recurringTotal - expense.recurringTotal;
    }

    std::size_t Count() const
    {
        return income.Count() + expense.Count();
    }

    double SavingsRate() const
    {
        if (income.completedTotal == 0)
            return 0.0;

        return static_cast<double>(Balance())
            / income.completedTotal * 100.0;
    }

    void Add(Transaction* transaction)
    {
        if (transaction == nullptr) return;

        switch (transaction->GetTransactionType())
        {
        case TransactionType::INCOME:
            income.Add(transaction);
            break;

        case TransactionType::EXPENSE:
            expense.Add(transaction);
            break;
        }
    }
};