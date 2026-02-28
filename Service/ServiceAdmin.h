#pragma once
#include "Repository.h"
#include "UndoRedoAction.h"
#include <stack>
#include <memory>
#include<vector>

class ServiceAdmin
{
private:
	Repository& repo;
	std::stack<std::unique_ptr<Action>> undo_stack;
	std::stack<std::unique_ptr<Action>> redo_stack;
public:
	ServiceAdmin(Repository& repo);
	void add_dog_service(const std::string& breed, const std::string& name, const int& age, const std::string& photo);
	void remove_dog_service(const std::string& name);
	void update_dog_service(const std:: string& new_breed, const std::string& name, const int& new_age, const std::string& new_photo);
	Dog get_dog_service(const std::string& name);
	const std::vector<Dog>& get_all_service() const;
	void undo();
	void redo();
};