#pragma once
#include "Transaction.h"

// A struct to represent the summary of an  Income/Expense transaction with its aggregated data
struct TransactionSummary
{
	std::vector<Transaction*> transactions;

	long long total = 0;
	long long completedTotal = 0;
	long long pendingTotal = 0;
	long long failedTotal = 0;
	long long recurringTotal = 0;

	long long highest = 0; // highest income/expense
	long long lowest = 0; // lowest income/expense

    // count aggregations
	int completedCount = 0;
	int pendingCount = 0;
	int failedCount = 0;
	int recurringCount = 0;

    // returns the number of transactions
	int Count() const
	{
		return transactions.size();
	}

    // returns the average income/expense
	long long Average() const
	{
		return transactions.empty()
			? 0
			: total / static_cast<long long>(transactions.size());
	}

    // 
    void Add(Transaction* transaction)
    {
        // guard against nullptr
        if (transaction == nullptr) return;

        // get the amount associated with a transaction
        long long amount = transaction->Amount();

        // update lowest, setting it to the current transaction's amount initially
        if (transactions.empty() || amount < lowest)
            lowest = amount;

        //update highest, setting it to the current transaction's amount initially
        if (transactions.empty() || amount > highest)
            highest = amount;

        // push in the transaction
        transactions.push_back(transaction);

        // update the total
        total += amount;

        // update the total and count based on completion status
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

        // update recurringTotal and recurringBalance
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
    std::vector<Transaction*> transactions;
    // Create instances of TransactionSummary for both income and expense
    TransactionSummary income;
    TransactionSummary expense;

    // net balance based only on completed transactions.
    long long Balance() const
    {
        return income.completedTotal - expense.completedTotal;
    }

    // completed net balance adjusted for pending income and pending expenses.
    long long ProjectedBalance() const
    {
        return Balance()
            + income.pendingTotal
            - expense.pendingTotal;
    }

    // net difference between non-failed recurring income and recurring expenses.
    long long RecurringBalance() const
    {
        return income.recurringTotal - expense.recurringTotal;
    }

    int Count() const
    {
        return income.Count() + expense.Count();
    }

    // compute the SavingsRate
    double SavingsRate() const
    {
        if (income.completedTotal == 0)
            return 0.0;

        return static_cast<double>(Balance())
            / income.completedTotal * 100.0;
    }

    // Delegate to the correct instance based on TransactionType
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
        default:
            return;
        }

        transactions.push_back(transaction);
    }
};