#pragma once
#include "Repository.h"
#include "FileExporter.h"
#include <vector>

class ServiceUser
{
private:
	Repository& repo;
	std::vector<Dog> adoption_list;
	FileExporter* exporter;
	std::string adoptionListFilename;

public:
	ServiceUser(Repository& repo);
	const std::vector<Dog>& get_all_user() const;
	Dog get_dog_user(const std::string& name) const;
	std::vector<Dog> filter_dogs(const std::string& breed = "", int maxAge = -1) const;
	bool adopt_dog(const std::string& name);
	const std::vector<Dog>& get_adoption_list() const;
	void clear_adoption_list();

	void setFileExporter(FileExporter* newExporter, const std::string& filename);
	void view_adoption_list() const;
};