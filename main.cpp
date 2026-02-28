
#include <QApplication>
#include "GUI.h"
#include "Repository.h"
#include "ServiceAdmin.h"
#include "ServiceUser.h"
#include <filesystem>

int main(int argc, char* argv[])
{
	QApplication a(argc, argv);

	std::filesystem::path dogsPath = std::filesystem::current_path() / "dogs.txt";

	Repository repo(dogsPath.string());

	ServiceAdmin serviceAdmin(repo);
	ServiceUser serviceUser(repo);

	GUI gui(serviceAdmin, serviceUser);
	gui.show();

	return a.exec();
}

