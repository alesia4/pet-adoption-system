#include "Repository.h"
#include "Exceptions.h"
#include <fstream>
#include <algorithm>



Repository::Repository(const std::string& filename)
    : filename(filename)
{
    load();
}

void Repository::load() {
    loadDogsFromFile(dogs, filename);
}

void Repository::save() const {
    saveDogsToFile(dogs, filename);
}

//adds a dog in the vector
void Repository::add(const Dog& dog)
{
    auto it = std::find_if(dogs.begin(), dogs.end(), [&dog](const Dog& d) {
        return d.getName() == dog.getName();
    });

    if (it != dogs.end()) {
        throw RepositoryException("Dog with name '" + dog.getName() + "' already exists");
    }

    dogs.push_back(dog);
    save();
}

//removes the dog, from an index, from the vector
void Repository::remove(int index)
{
    if (index < 0 || index >= dogs.size())
        throw RepositoryException("Invalid index for remove: " + std::to_string(index));

    dogs.erase(dogs.begin() + index);
    save();
}

//updates the breed, age and photo of a dog with a certain name
void Repository::update(int index, const Dog& updated_dog)
{
    if (index < 0 || index >= dogs.size())
        throw RepositoryException("Invalid index for update: " + std::to_string(index));

    dogs[index] = updated_dog;
    save();
}

//returns all the dogs from the vector
const std::vector<Dog>& Repository::get_all() const
{
    return dogs;
}

//returns the number of dogs in the vector
size_t Repository::size() const
{
    return dogs.size();
}

//return the dog, from an index, from the vector
Dog Repository::get_dog(int index) const
{
    if (index < 0 || index >= dogs.size())
        throw RepositoryException("Invalid index for get_dog: " + std::to_string(index));

    return dogs[index];
}

//return the index of the dog whose name is given
int Repository::find_by_name(const std::string& name) const {
    for (int i = 0; i < dogs.size(); ++i) {
        if (dogs[i].getName() == name) {
            return i;
        }
    }
    throw RepositoryException("Dog with name '" + name + "' not found.");
}

void Repository::saveDogsToFile(const std::vector<Dog>& dogs, const std::string& filename) {
    std::ofstream outFile(filename);
    if (!outFile) {
        throw FileException("Could not open file for writing: " + filename);
    }

    for (const auto& dog : dogs) {
        outFile << dog << std::endl;
    }
    outFile.close();
}

void Repository::loadDogsFromFile(std::vector<Dog>& dogs, const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile) {
        throw FileException("Could not open file for reading: " + filename);
    }

    Dog dog;
    while (inFile >> dog) {
        dogs.push_back(dog);
    }
    inFile.close();
}