#include "Menu.h"
#include "Console.h"

MenuAction Menu::NavigateMenu(const std::string& title, const std::vector<MenuItem>& menu, bool isRoot) 
{
	// a vector to hold the menu labels
	std::vector<std::string> options;
	options.reserve(menu.size());

	// iterating through each item  of the menu and saving it's label in the options vector
	for (const auto& item : menu)
	{
		options.push_back(item.label);
	}

	while (true)
	{
		// get the choice of the user using PromptChoice console helper
		const int choice = Console::PromptChoice(title, options, !isRoot);

		// everytime the choice is 0, the action is either exit or none
		if (choice == 0)
		{
			return isRoot
				? MenuAction::Exit
				: MenuAction::None;
		}
		// get the selected  item
		const MenuItem& selected = menu[choice - 1];

		// calling the function recursively to re_render the menu 
		// using the selected's children if not emppty
		if (!selected.children.empty())
		{
			const MenuAction action = NavigateMenu(
				selected.label,
				selected.children,
				false
			);

			if (action != MenuAction::None)
				return action;

			continue;
		}

		// returning the action of the selected option
		return selected.action;
	}
}

// Rendering the actual state based menu and returning
// MenuAction associated with the selected menu
MenuAction Menu::StartMenu(User* _activeUser)
{
	static const std::vector<MenuItem> guestMenu = {
		{"Login", MenuAction::Login},
		{"Join Verity", MenuAction::Register},
		{"About Verity", MenuAction::About},
		{"Exit", MenuAction::Exit}
	}; // start menu for unauthenticated users

	static const std::vector<MenuItem> authenticatedMenu = {
		{
			"Overview", MenuAction::None, {
				{"Financial Summary", MenuAction::FinancialSummary},
				{"Recent Transactions", MenuAction::RecentTransactions}
			}
		},
		{
			"Incomes", MenuAction::None , {
				{"My Incomes", MenuAction::ViewIncomes},
				{"Add Income", MenuAction::AddIncome},
				{"Update Income", MenuAction::UpdateIncome},
				{"Remove Income", MenuAction::RemoveIncome}
			}
		},
		{
			"Expenses", MenuAction::None, {
				{"My Expenses", MenuAction::MyExpenses},
				{"Add Expense", MenuAction::AddExpense},
				{"Update Expense", MenuAction::UpdateExpense},
				{"Remove Expense", MenuAction::RemoveExpense}
			}
		},
		{
			"Budget", MenuAction::None, {
				{"My Budgets", MenuAction::MyBudgets},
				{"Create Budget", MenuAction::CreateBudget},
				{"View Budget Details",  MenuAction::ViewBudgetDetails},
				{"Update Budget", MenuAction::UpdateBudget},
				{"Remove Budget", MenuAction::RemoveBudget}
			}
		},
		{
			"Groups", MenuAction::None ,{
				{"My Groups", MenuAction::ListMyGroups},
				{"Create Group", MenuAction::CreateGroup},
				{"Pending Invitations", MenuAction::PendingInvitations}
			}
		},
		{
			"My Account", MenuAction::None, {
				{"View Profile", MenuAction::ViewProfile},
				{"Change Password", MenuAction::ChangePassword},
				{
					"Preferences", MenuAction::None, {
						{"Color Settings", MenuAction::ColorSetting},
						{"Sound Settings", MenuAction::SoundSetting}
					}
				}
			}
		},
		{"Logout", MenuAction::Logout},
	}; // start meny for authenticated users

	// check if the user in session is avaialble and render the get their choice on the designated menu

	if (_activeUser == nullptr) {
		return Menu::NavigateMenu(
			"Welcome to Verity",
			guestMenu
		);
	}

	return Menu::NavigateMenu(
		"Welcome to Verity, " + _activeUser->FullName(),
		authenticatedMenu
	);
}