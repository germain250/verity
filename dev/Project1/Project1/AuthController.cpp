#include "AuthController.h"
#include "Console.h"
#include "Helper.h"

AuthController::AuthController(std::vector<User*>& users, User*& activeUser) :
	_users(users), _activeUser(activeUser)
{

}

// A method that gets User details for registration

void AuthController::RegisterUser()
{
	Console::PrintHeader("Create Account");

	while (true)
	{
		// get info from the user
		std::string fullName = Console::PromptText("Full Name");
		std::string userEmail = Console::PromptEmail("Email");
		std::string rawPassword = Console::PromptPassword("Password");

		// add the user to the users list after checking if the email is not in use by another user
		if (GetUser(userEmail) == nullptr) {
			_users.push_back(new User(fullName, userEmail, Helper::HashPassword(rawPassword)));
			Console::PrintSuccess("Registration Successful.");
			return;
		}

		Console::PrintError("Email is Taken, use a different email addresses.");
	}
}

// Login Method
void AuthController::LoginUser()
{
	// Get user details
	std::string userEmail = Console::PromptEmail("Email");
	std::string password = Console::PromptPassword("Password");

	// Check if the users email exists in the users vector and the password matches
	for (auto& user : _users)
	{
		if (userEmail == user->UserEmail() && Helper::VerifyPassword(password, user->Password())) {
			// set the session
			_activeUser = user;
			Console::PrintSuccess("Logged In Successfully");
			return;
		}
	}
	// Error out incorrect credentials
	Console::PrintError("Incorrect email/password.");
}

// A method that destroy the session by setting the _activeUser to nullptr
void AuthController::Logout()
{
	if (Console::PromptConfirm("Are you sure you want to Log Out?")) {
		_activeUser = nullptr;
		Console::PrintSuccess("Logged Out successfully");
	}
}

// Private Utility method to Fetch the user associated with an email adress supplied
User* AuthController::GetUser(const std::string& email) const
{
	for (const auto& user : _users) {
		if (user->UserEmail() == email) {
			return user;
		}
	}

	return nullptr;
}