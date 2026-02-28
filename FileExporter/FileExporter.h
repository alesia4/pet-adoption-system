#pragma once
#include <vector>
#include <string>
#include "Dog.h"
#include "Exceptions.h"

// Abstract base class for file exporting
class FileExporter {
public:
	virtual ~FileExporter() = default;
	virtual void exportToFile(const std::vector<Dog>& dogs, const std::string& filename) = 0;
	virtual void openFile(const std::string& filename) = 0;
};

// CSV file exporter
class CSVExporter : public FileExporter {
public:
	void exportToFile(const std::vector<Dog>& dogs, const std::string& filename) override;
	void openFile(const std::string& filename) override;
};

// HTML file exporter
class HTMLExporter : public FileExporter {
public:
	void exportToFile(const std::vector<Dog>& dogs, const std::string& filename) override;
	void openFile(const std::string& filename) override;
};