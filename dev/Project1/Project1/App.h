#pragma once
#include "User.h"
#include "Transaction.h"
class App
{
public:
	void Run();

	int StartMenu() const;

	void RegisterUser();

	void LoginUser();

	void LogoutUser();

	void AboutVerity();

	// Authenticated Methods

	// A method that creates and save a transaction of some Type (EXPENSE Or INCOME)
	void Transact(const TransactionType& transactionType);

	~App();
private:
	User* _activeUser = nullptr;
	std::vector<User*> _users;
	const User* GetUser(const std::string& userEmail) const;
	std::vector<Transaction*> _transactions;
};

