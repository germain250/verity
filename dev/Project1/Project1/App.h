#pragma once
#include "User.h"
class App
{
public:
	void Run();

	int StartMenu() const;

	void RegisterUser();

	void LoginUser();

	void LogoutUser();

	void AboutVerity();

	~App();
private:
	User* _activeUser = nullptr;
	std::vector<User*> _users;
	const User* GetUser(const std::string& userEmail) const;
};

