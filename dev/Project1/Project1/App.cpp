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
			LoginUser();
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
		switch (choice)
		{
		default:
		case 5:
			LogoutUser();
			break;
		}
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
		return Console::PromptChoice("Welcome to Verity, " + _activeUser->FullName(), authenticatedOptions);
	}
}

// A method that gets User details for registration
void App::RegisterUser()
{
	Console::PrintHeader("Create Account");

	std::string fullName = Console::PromptText("Full Name");

	std::string userEmail = Console::PromptEmail("Email");

	std::string rawPassword = Console::PromptPassword("Password");

	// add the user to the users list
	_users.push_back(new User(fullName, userEmail, Helper::HashPassword(rawPassword)));

	Console::PrintSuccess("Registration Successful.");

	Run();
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
			_activeUser = user;
			break;
		}
	}

	// properly show the user updated menu if their session was saved
	// reprompt them to login if not
	if (_activeUser != nullptr) {
		Console::PrintSuccess("Logged In Successfully");
		Run();
	}

	else {
		Console::PrintError("Incorrect email/password.");
		LoginUser();
	}
}

// A method that destroy the session by setting the _activeUser to nullptr
void App::LogoutUser()
{
	_activeUser = nullptr;
	Console::PrintSuccess("Logged Out successfully");

	Run();
}

App::~App()
{
	delete _activeUser;

	for (const auto& user : _users) {
		delete user;
	}
	_users.clear();
}
