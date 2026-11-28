#include <iostream>
#include "Console.h"
#include "Helper.h"
#include "User.h"

int main()
{
	Console::PrintHeader("Create Account");

	std::string fullName = Console::PromptText("Full Name");
	std::string userEmail = "";
	while (!Helper::IsValidEmail(userEmail)) {
		userEmail = Console::PromptText("Email");
		if (!Helper::IsValidEmail(userEmail)) {
			Console::PrintError("Invalid email, try another one");
		}
	}

	std::string rawPassword = Console::PromptPassword("Password");

	User user(fullName, userEmail, Helper::HashPassword(rawPassword));

	std::cout << Console::Colorize(user.FullName() + user.UserEmail() + user.Password(), Console::ColorRole::Info);
}
