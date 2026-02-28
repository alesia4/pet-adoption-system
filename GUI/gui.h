#pragma once

#include <QTableView>
#include "AdoptionListModel.h"
#include <QMainWindow>
#include <QDialog>
#include <QPushButton>
#include <QLineEdit>
#include <QListWidget>
#include <QTabWidget>
#include <QLabel>
#include <memory>

#include "ServiceAdmin.h"
#include "ServiceUser.h"
#include "Dog.h"
#include "FileExporter.h"

// Forward declarations of windows
class AdminWindow;
class UserWindow;

class GUI : public QWidget {
    Q_OBJECT

private:
    ServiceAdmin& service_admin;
    ServiceUser& service_user;

    // UI elements
    QPushButton* adminButton;
    QPushButton* userButton;

    // Windows
    AdminWindow* adminWindow;
    UserWindow* userWindow;

public:
    GUI(ServiceAdmin& service_admin, ServiceUser& service_user);

private slots:
    void openAdminWindow();
    void promptFileFormat();
    void openUserWindow();
};

class AdminWindow : public QWidget {
    Q_OBJECT

private:
    ServiceAdmin& service_admin;

    // UI elements
    QListWidget* dogsList;
    QLineEdit* breedEdit;
    QLineEdit* nameEdit;
    QLineEdit* ageEdit;
    QLineEdit* photoEdit;

    QPushButton* addButton;
    QPushButton* removeButton;
    QPushButton* updateButton;
    //QPushButton* displayButton;
    QPushButton* closeButton;

    QPushButton* undoButton;
    QPushButton* redoButton;

    void initGUI();
    void connectSignalsAndSlots();

public:
    AdminWindow(ServiceAdmin& service_admin);

public slots:
    void populateDogList();
    void undo();
    void redo();

private slots:
    void dogSelected();
    void addDog();
    void removeDog();
    void updateDog();
};

class UserWindow : public QWidget
{
    Q_OBJECT

private:
    ServiceUser& service_user;

    // Data
    std::vector<Dog> availableDogs;
    size_t currentDogIndex = 0;

    std::vector<Dog> filteredDogs;
    size_t filteredDogIndex = 0;

    // UI elements
    QTabWidget* tabWidget;

    // Browse tab
    QWidget* dogViewWidget;
    //QLabel* currentDogImage;
    QLabel* currentDogInfo;
    QPushButton* adoptButton;
    QPushButton* nextButton;
    QPushButton* seePhotoButton;

    // Filter tab
    QLineEdit* breedFilterEdit;
    QLineEdit* ageFilterEdit;
    QPushButton* filterButton;

    QWidget* filteredDogViewWidget;
    //QLabel* filteredDogImage;
    QLabel* filteredDogInfo;
    QPushButton* adoptFilteredButton;
    QPushButton* nextFilteredButton;
    QPushButton* seeFilteredPhotoButton;

    // Adoption table tab
    QTableView* adoptionTableView;
    AdoptionListModel* adoptionModel;
    QPushButton* openFileButton;

    QPushButton* closeButton;

    void initGUI();
    void connectSignalsAndSlots();
    void updateDogDisplay();
    void updateFilteredDogDisplay();
    void updateAdoptionList();

public:
    UserWindow(ServiceUser& service_user);

    private slots:
        void adoptCurrentDog();
    void showNextDog();
    void seeCurrentPhoto();

    void applyFilter();
    void adoptFilteredDog();
    void showNextFilteredDog();
    void seeFilteredPhoto();

    void openAdoptionFile();
    void tabChanged(int index);

    void populateAvailableDogs();
};
