#include "Group.h"
#include "Helper.h"

Group::Group(const std::string& name, const std::string& userId) : _groupId(Helper::GenerateID("grp")), _userId(userId), _createdAt(Helper::NowIsoTimestamp())
{
	_members.push_back(userId);
}

const std::vector<std::string>& Group::Members() const
{
	return _members;
}

void Group::AddMember(const std::string& userId)
{
	_members.push_back(userId);
	_updatedAt = Helper::NowIsoTimestamp();
}
