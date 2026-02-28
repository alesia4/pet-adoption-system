#pragma once

#include <vector>
#include "Dog.h"

class Repository
{
public:
	explicit Repository(const std::string& filename);
	void add(const Dog& dog);
	void remove(int index);
	void update(int index, const Dog& dog);
	const std::vector<Dog>& get_all() const;
	size_t size() const;
	Dog get_dog(int index) const;
	int find_by_name(const std::string& name) const;
	void save() const;
private:
	std::vector<Dog> dogs;
	std::string filename;
	void load();
	static void saveDogsToFile(const std::vector<Dog>& dogs, const std::string& filename);
	static void loadDogsFromFile(std::vector<Dog>& dogs, const std::string& filename);
};