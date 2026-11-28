#include "App.h"
#include "Console.h"
#include "Helper.h"

void App::Run()
{
	const int choice = StartMenu();

	if (_activeUser == nullptr) {
		switch (choice)
		{
		case 1:
			break;
		case 2:
			RegisterUser();
			break;
		case3:
			Console::Pause;
		default:
			break;
		}
	}
	else {
		// Handle cases for the authentticated menu options
	}
}

int App::StartMenu() const
{
	const std::vector<std::string> guestOptions = { "Login", "Join Verity", "About Verity" }; // start menu for unauthenticated users
	const std::vector<std::string> authenticatedOptions = { "Record Incomes", "Record Expenses", "View Statement", "Groups", "Logout"}; // start meny for authenticated users

	// check if the user in session is avaialble and render the get their choice on the designated menu
	if (_activeUser == nullptr) {
		return Console::PromptChoice("Welcome to Verity ", guestOptions);
	}
	else {
		return Console::PromptChoice("Welcome to Verity ", guestOptions);
	}
}

// A method that gets User details for registration
void App::RegisterUser()
{
	Console::PrintHeader("Create Account");

	std::string fullName = Console::PromptText("Full Name");
	std::string userEmail = "";

	// check email validity using IsValidEmail Helper
	while (!Helper::IsValidEmail(userEmail)) {
		userEmail = Console::PromptText("Email");
		if (!Helper::IsValidEmail(userEmail)) {
			Console::PrintError("Invalid email, try another one");
		}
	}

	std::string rawPassword = Console::PromptPassword("Password");

	// add the user to the users list
	_users.push_back(new User(fullName, userEmail, Helper::HashPassword(rawPassword)));
}
