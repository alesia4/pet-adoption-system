#pragma once
#include <stdexcept>
#include <string>

// exception class
class DogException : public std::exception {
protected:
	std::string message;
public:
	explicit DogException(const std::string& msg) : message(msg) {}
	const char* what() const noexcept override {
		return message.c_str();
	}
};

// repository exceptions
class RepositoryException : public DogException {
public:
	explicit RepositoryException(const std::string& msg) : DogException("Repository error: " + msg) {}
};

// validation exceptions
class ValidationException : public DogException {
public:
	explicit ValidationException(const std::string& msg) : DogException("Validation error: " + msg) {}
};

// file operation exceptions
class FileException : public DogException {
public:
	explicit FileException(const std::string& msg) : DogException("File error: " + msg) {}
};