#pragma once
#include <string>
#include <vector>
#include <map>

class User
{
public:
	User(const std::string& fullName, const std::string& userEmail, const std::string& password);

	const std::string& UserID() const;

	void FullName(const std::string& fullName);

	const std::string& FullName() const;

	void UserEmail(const std::string& userEmail);

	const std::string& UserEmail() const;

	void Password(const std::string& password);

	std::string Password() const;

private:
	std::string _userId;
	std::string _fullName;
	std::string _userEmail;
	std::string _password;
	std::string _createdAt;
	std::string _updatedAt = "";
};

