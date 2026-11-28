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
private:
	User* _activeUser = nullptr;
	std::vector<User*> _users;
};

