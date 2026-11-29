#include "App.h"
#include "Console.h"
#include "Helper.h"
#include <iostream>

void App::Run()
{
	bool running = true;

	while (running)
	{
		const int choice = StartMenu();

		if (_activeUser == nullptr) {
			switch (choice)
			{
			case 1:
				LoginUser();
				break;
			case 2:
				RegisterUser();
				break;
			case 3:
				AboutVerity();
			default:
			case 0:
				running = false;
				break;
			}
		}
		else {
			// Handle cases for the authentticated menu options
			switch (choice)
			{
			default:
			case 1:
				Console::PrintInfo("Record Income coming soon");
				break;
			case 2:
				Console::PrintInfo("Record Expenses coming soon");
				break;
			case 3:
				Console::PrintInfo("View Statement coming soon");
				break;
			case 4:
				Console::PrintInfo("Groups coming soon");
				break;
			case 5:
				LogoutUser();
				break;
			case 0:
				running = false;
				break;
			}
		}
	}
}

int App::StartMenu() const
{
	const std::vector<std::string> guestOptions = {
		"Login", 
		"Join Verity", 
		"About Verity"
	}; // start menu for unauthenticated users

	const std::vector<std::string> authenticatedOptions = { 
		"Record Incomes", 
		"Record Expenses", 
		"View Statement", 
		"Groups", 
		"Logout"
	}; // start meny for authenticated users

	// check if the user in session is avaialble and render the get their choice on the designated menu
	if (_activeUser == nullptr) {
		return Console::PromptChoice("Welcome to Verity", guestOptions);
	}
	else {
		return Console::PromptChoice("Welcome to Verity, " + _activeUser->FullName(), authenticatedOptions);
	}
}

// A method that gets User details for registration
void App::RegisterUser()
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
void App::LoginUser()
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
void App::LogoutUser()
{
	if (Console::PromptConfirm("Are you sure you want to Log Out?")) {
		_activeUser = nullptr;
		Console::PrintSuccess("Logged Out successfully");
	}
}

void App::AboutVerity()
{
	Console::PrintHeader("About Verity");
	Console::PrintInfo("Verity tracks personal and group finances");
	std::cout << "Trusted by " << Console::Colorize(std::to_string(_users.size()), Console::ColorRole::Brand) << " Individuals.";
	Console::Pause();
}

App::~App()
{
	for (const auto& user : _users) {
		delete user;
	}
	_users.clear();
	_activeUser = nullptr;
}


// Private Utility method to Fetch the user associated with an email adress supplied
const User* App::GetUser(const std::string& userEmail) const
{
	for (const auto& user : _users) {
		if (user->UserEmail() == userEmail) {
			return user;
		}
	}

	return nullptr;
}
