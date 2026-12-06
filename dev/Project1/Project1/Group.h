#pragma once
#include <string>
#include <vector>
class Group
{
public:
	Group(const std::string& name, const std::string& userId);
	const std::vector<std::string>& Members() const;
	void AddMember(const std::string& userId);
private:
	std::string _groupId;
	std::string _userId;
	std::string _name;
	std::vector<std::string> _members;
	std::string _createdAt;
	std::string _updatedAt;
};

