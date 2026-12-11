#include "GroupController.h"
#include "Console.h"

GroupController::GroupController(std::vector<Group*>& groups, User*& activeUser) :
	_groups(groups), _activeUser(activeUser)
{
}

void GroupController::CreateGroup()
{
	if (_activeUser == nullptr) return;
	Console::PrintHeader("Verity - Create Group");

	const std::string name = Console::PromptText("Group name");

	Group* group = new Group(name, _activeUser->UserID());

	_groups.push_back(group);

	Console::PrintSuccess("Successfully Created Group");
}

Group* GroupController::SelectGroup(const std::string& title) const
{
	return nullptr;
}

void GroupController::InviteToGroup()
{
}

void GroupController::JoinGroup()
{
}
