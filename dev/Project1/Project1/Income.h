#pragma once
#include "Transaction.h"

// Categorizing the income for added clarity and tracking
enum class IncomeCategory {
    SALARY,
    BUSINESS,
    INVESTMENT,
    GIFT,
    FREELANCE,
    REFUND,
    OTHER
};

class Income :
    public Transaction
{
public:
    Income(
        const std::string& userId,
        const std::string& transactionName,
        const std::string& transactionDescription,
        long long amount,
        // additional income specific fields
        IncomeCategory category,
        const std::string& source
    );

    TransactionType GetTransactionType() const override;

    IncomeCategory Category() const;

    const std::string& source() const;

private:
    IncomeCategory _category;
    std::string _source;
};

