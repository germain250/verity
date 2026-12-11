#pragma once
#include <vector>
#include "Group.h"
#include "User.h"
class GroupController
{
private:
	std::vector<Group*>& _groups;
	User*& _activeUser;

public:
	GroupController(std::vector<Group*>& _groups, User*& activeUser);

	void CreateGroup();

	Group* SelectGroup(const std::string& title) const;

	void InviteToGroup();

	void JoinGroup();
};

