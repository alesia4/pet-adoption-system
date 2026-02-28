#pragma once
#include "Dog.h"
#include "Exceptions.h"

class DogValidator {
public:
	static void validate(const Dog& dog) {
		validateBreed(dog.getBreed());
		validateName(dog.getName());
		validateAge(dog.getAge());
		validatePhoto(dog.getPhoto());
	}

private:
	static void validateBreed(const std::string& breed) {
		if (breed.empty()) {
			throw ValidationException("Dog breed cannot be empty");
		}
	}

	static void validateName(const std::string& name) {
		if (name.empty()) {
			throw ValidationException("Dog name cannot be empty");
		}
	}

	static void validateAge(int age) {
		if (age < 0) {
			throw ValidationException("Dog age must be positive");
		}
	}

	static void validatePhoto(const std::string& photo) {
		if (photo.empty()) {
			throw ValidationException("Photo URL cannot be empty");
		}
	}
};
