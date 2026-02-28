#include "FileExporter.h"
#include <fstream>
#include <Windows.h>
#include <shellapi.h>
#include <algorithm>

void CSVExporter::exportToFile(const std::vector<Dog>& dogs, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw FileException("Could not open file for writing: " + filename);
    }

    // Write CSV header
    file << "Breed,Name,Age,Photo\n";

    // Write each dog as a CSV row
    std::for_each(dogs.begin(), dogs.end(), [&file](const Dog& dog) {
        file << dog.getBreed() << "," << dog.getName() << ","
             << dog.getAge() << "," << dog.getPhoto() << "\n";
    });

    file.close();
}

void CSVExporter::openFile(const std::string& filename) {
    // Open CSV file with default application (usually Excel or Notepad)
    ShellExecuteA(NULL, "open", filename.c_str(), NULL, NULL, SW_SHOWNORMAL);
}

void HTMLExporter::exportToFile(const std::vector<Dog>& dogs, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw FileException("Could not open file for writing: " + filename);
    }

    // Write HTML header and table start
    file << "<!DOCTYPE html>\n<html>\n<head>\n"
         << "<title>Dog Adoption List</title>\n"
         << "<style>\n"
         << "  table { border-collapse: collapse; width: 100%; }\n"
         << "  th, td { text-align: left; padding: 8px; border: 1px solid #ddd; }\n"
         << "  tr:nth-child(even) { background-color: #f2f2f2; }\n"
         << "  th { background-color: #4CAF50; color: white; }\n"
         << "</style>\n"
         << "</head>\n<body>\n"
         << "<h1>Your Dog Adoption List</h1>\n"
         << "<table>\n"
         << "  <tr>\n"
         << "    <th>Breed</th>\n"
         << "    <th>Name</th>\n"
         << "    <th>Age</th>\n"
         << "    <th>Photo</th>\n"
         << "  </tr>\n";

    // Write each dog as a table row
    std::for_each(dogs.begin(), dogs.end(), [&file](const Dog& dog) {
        file << "  <tr>\n"
             << "    <td>" << dog.getBreed() << "</td>\n"
             << "    <td>" << dog.getName() << "</td>\n"
             << "    <td>" << dog.getAge() << "</td>\n"
             << "    <td><a href=\"" << dog.getPhoto() << "\" target=\"_blank\">"
             << dog.getPhoto() << "</a></td>\n"
             << "  </tr>\n";
    });

    // Write HTML table end and close tags
    file << "</table>\n</body>\n</html>";

    file.close();
}

void HTMLExporter::openFile(const std::string& filename) {
    // Open HTML file with default browser
    ShellExecuteA(NULL, "open", filename.c_str(), NULL, NULL, SW_SHOWNORMAL);
}