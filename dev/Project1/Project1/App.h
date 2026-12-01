#pragma once
#include "User.h"
#include "Transaction.h"
class App
{
public:
	void Run();

	~App();

private:

	int StartMenu() const;

	void RegisterUser();

	void LoginUser();

	void LogoutUser();

	void AboutVerity();

	// Authenticated Methods

	// A method that creates and save a transaction of some Type (EXPENSE Or INCOME)
	void Transact(const TransactionType& transactionType);

	// A method to visualize statements

	void ViewStatement();

	// A method that filters out the Transactions by the authenticated user	
	void SetUserTransactions();

	// A method that sets the _transactionsOverview
	void SetTransactionsOverview();

	// A method that displays the transaction details and statement
	void TransactionStatement();


	// Auth related
	User* _activeUser = new User("Mugisha Germain", "germainconnected@gmail.com", "Aisha@1234");
	std::vector<User*> _users;
	const User* GetUser(const std::string& userEmail) const;

	// Transaction related
	std::vector<Transaction*> _transactions;
	std::vector<Transaction*> _userTransactions;
	std::map < std::string, std::vector<std::string>> _userTransactionsOverview;
};

