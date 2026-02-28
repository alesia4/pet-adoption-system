#include "ServiceAdmin.h"
#include "DogValidator.h"
#include "Exceptions.h"
#include <algorithm>
#include <stack>
#include <memory>
#include "UndoRedoAction.h"

//service constructor
ServiceAdmin::ServiceAdmin(Repository& repo) : repo(repo) {}

//adds a dog in the repository
void ServiceAdmin::add_dog_service(const std::string& breed, const std::string& name, const int& age, const std::string& photo)
{
    Dog dog(breed, name, age, photo);
    DogValidator::validate(dog);

    repo.add(dog);

    undo_stack.push(std::make_unique<AddAction>(repo, dog));
    while (!redo_stack.empty()) redo_stack.pop();
}

//removes a dog with a certain name form the repository
void ServiceAdmin::remove_dog_service(const std::string& name)
{
    int index = repo.find_by_name(name);
    Dog dog = repo.get_dog(index);

    repo.remove(index);

    undo_stack.push(std::make_unique<RemoveAction>(repo, dog));
    while (!redo_stack.empty()) redo_stack.pop();

}

//updates the breed, age and photo of a dog with a certain name
void ServiceAdmin::update_dog_service(const std::string& new_breed, const std::string& name, const int& new_age, const std::string& new_photo)
{
    int index = repo.find_by_name(name);
    Dog old_dog = repo.get_dog(index);
    Dog new_dog(new_breed, name, new_age, new_photo);

    DogValidator::validate(new_dog);
    repo.update(index, new_dog);

    undo_stack.push(std::make_unique<UpdateAction>(repo, old_dog, new_dog));
    while (!redo_stack.empty()) redo_stack.pop();

}

//returns a dog with a certain name from the repository
Dog ServiceAdmin::get_dog_service(const std::string& name)
{
    const auto& dogs = repo.get_all();
    auto it = std::find_if(dogs.begin(), dogs.end(), [&name](const Dog& dog) {
        return dog.getName() == name;
    });

    if (it == dogs.end()) {
        throw RepositoryException("No dog with name '" + name + "' found");
    }

    return *it;
}

//returns all the dogs from the repository
const std::vector<Dog>& ServiceAdmin::get_all_service() const
{
    return repo.get_all();
}


void ServiceAdmin::undo()
{
    if (undo_stack.empty())
        throw std::runtime_error("Nothing to undo.");

    auto action = std::move(undo_stack.top());
    undo_stack.pop();

    action->undo();
    redo_stack.push(std::move(action));
}

void ServiceAdmin::redo()
{
    if (redo_stack.empty())
        throw std::runtime_error("Nothing to redo.");

    auto action = std::move(redo_stack.top());
    redo_stack.pop();

    action->redo();
    undo_stack.push(std::move(action));
}