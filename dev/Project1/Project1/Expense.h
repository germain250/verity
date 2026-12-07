#pragma once
#include "Transaction.h"

enum class ExpenseCategory {
    FOOD,
    HOUSING,
    TRANSPORTATION,
    UTILITIES,
    EDUCATION,
    HEALTHCARE,
    ENTERTAINMENT,
    SHOPPING,
    SUBSCRIPTIONS,
    OTHER
};
class Expense :
    public Transaction
{
public:
    Expense(
        const std::string& userId,
        const std::string& transactionName,
        const std::string& transactionDescription,
        long long amount,
        // additional expense specific fields
        ExpenseCategory category,
        const std::string& payee
    );

    TransactionType GetTransactionType() const override;

    ExpenseCategory Category() const;

    const std::string& Payee() const;

    void Update(
        const std::string& transactionName,
        const std::string& transactionDescription,
        long long amount,
        ExpenseCategory category,
        const std::string& payee
    );

private:
    ExpenseCategory _category;
    std::string _payee;
};

