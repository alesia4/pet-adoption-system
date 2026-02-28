#pragma once

#include<iostream>


class Dog
{
private:
	std::string breed;
	std::string name;
	int age = 0;
	std::string photo;
public:
	Dog();
	Dog(const std::string& breed, const std::string& name, const int& age, const std::string& photo);
	std::string getBreed() const { return breed; };
	std::string getName() const { return name; };
	int getAge() const { return age; };
	std::string getPhoto() const { return photo; };
	void show_photo() const;

	// Custom insertion operator (for writing to output streams like files and console)
	friend std::ostream& operator<<(std::ostream& os, const Dog& dog) {
		os << dog.breed << " " << dog.name << " " << dog.age << " " << dog.photo;
		return os;
	}

	// Custom extraction operator (for reading from input streams like files and console)
	friend std::istream& operator>>(std::istream& is, Dog& dog) {
		is >> dog.breed >> dog.name >> dog.age;
		std::getline(is, dog.photo);  // Read the remaining part (photo URL)
		if (dog.photo[0] == ' ') {    // Remove any leading space from photo URL
			dog.photo = dog.photo.substr(1);
		}
		return is;
	}
};
