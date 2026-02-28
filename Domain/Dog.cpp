#include "Dog.h"

#include <Windows.h>
#include <shellapi.h>



Dog::Dog(): breed(""), name(""), age(0), photo("") {}


Dog::Dog(const std::string& breed, const std::string& name, const int& age, const std::string& photo):
	breed{breed}, name{name}, age{age}, photo{photo} {}


void Dog::show_photo() const
{
	ShellExecuteA(NULL, NULL, "chrome.exe", this->getPhoto().c_str(), NULL, SW_SHOWMAXIMIZED);
}
