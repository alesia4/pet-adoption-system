#include "ServiceUser.h"
#include "Exceptions.h"
#include <algorithm>

ServiceUser::ServiceUser(Repository& repo) : repo(repo), exporter(nullptr) {}

const std::vector<Dog>& ServiceUser::get_all_user() const {
    return repo.get_all();
}

// gets dog by name
Dog ServiceUser::get_dog_user(const std::string& name) const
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

// filter dogs by breed and/or maximum age
std::vector<Dog> ServiceUser::filter_dogs(const std::string& breed, int maxAge) const {
    std::vector<Dog> filtered;
    const auto& all_dogs = repo.get_all();

    std::copy_if(all_dogs.begin(), all_dogs.end(), std::back_inserter(filtered),
        [&breed, maxAge](const Dog& dog) {
            bool matches = true;

            if (!breed.empty()) {
                matches = matches && (dog.getBreed() == breed);
            }

            if (maxAge != -1) {
                matches = matches && (dog.getAge() < maxAge);
            }

            return matches;
        }
    );

    return filtered;
}

// add a dog to the adoption list
// returns true if the dog is not already adopted (will add to adoption list) and false otherwise
bool ServiceUser::adopt_dog(const std::string& name) {
    Dog dog = get_dog_user(name);

    auto it = std::find_if(adoption_list.begin(), adoption_list.end(), [&name](const Dog& dog) {
        return dog.getName() == name;
    });

    if (it == adoption_list.end()) {
        adoption_list.push_back(dog);

        if (exporter && !adoptionListFilename.empty()) {
            exporter->exportToFile(adoption_list, adoptionListFilename);
        }

        return true;
    }

    return false;
}

// get the user's adoption list
const std::vector<Dog>& ServiceUser::get_adoption_list() const {
    return adoption_list;
}

// clears the adoption list
void ServiceUser::clear_adoption_list() {
    adoption_list.clear();

    if (exporter && !adoptionListFilename.empty()) {
        exporter->exportToFile(adoption_list, adoptionListFilename);
    }
}

// set file exporter type (CSV or HTML)
void ServiceUser::setFileExporter(FileExporter* newExporter, const std::string& filename) {
    exporter = newExporter;
    adoptionListFilename = filename;

    if (exporter && !adoptionListFilename.empty()) {
        exporter->exportToFile(adoption_list, adoptionListFilename);
    }
}

// view adoption list by opening the file
void ServiceUser::view_adoption_list() const {
    if (!exporter || adoptionListFilename.empty()) {
        throw FileException("No adoption list file has been set");
    }

    exporter->openFile(adoptionListFilename);
}