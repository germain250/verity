#pragma once
#include <vector>
#include <string>
#include "User.h"
class AuthController
{
private:
	std::vector<User*>& _users;
	User*& _activeUser;

public:
	AuthController(std::vector<User*>& users, User*& activeUser);

	void RegisterUser();
	void LoginUser();
	void Logout();

	User* GetUser(const std::string& email) const;
};

