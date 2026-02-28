#pragma once

#include "Repository.h"

class Action {
public:
	virtual void undo() = 0;
	virtual void redo() = 0;
	virtual ~Action() = default;
};

class AddAction : public Action {
private:
	Repository& repo;
	Dog dog;
public:
	AddAction(Repository& repo, const Dog& dog) : repo(repo), dog(dog) {}
	void undo() override {
		repo.remove(repo.find_by_name(dog.getName()));
	}
	void redo() override {
		repo.add(dog);
	}
};

class RemoveAction : public Action {
private:
	Repository& repo;
	Dog dog;
public:
	RemoveAction(Repository& repo, const Dog& dog) : repo(repo), dog(dog) {}
	void undo() override {
		repo.add(dog);
	}
	void redo() override {
		repo.remove(repo.find_by_name(dog.getName()));
	}
};

class UpdateAction : public Action {
private:
	Repository& repo;
	Dog old_dog;
	Dog new_dog;
public:
	UpdateAction(Repository& repo, const Dog& old_dog, const Dog& new_dog)
		: repo(repo), old_dog(old_dog), new_dog(new_dog) {}
	void undo() override {
		repo.update(repo.find_by_name(old_dog.getName()), old_dog);
	}
	void redo() override {
		repo.update(repo.find_by_name(new_dog.getName()), new_dog);
	}
};
