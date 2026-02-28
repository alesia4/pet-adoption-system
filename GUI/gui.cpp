
#include "GUI.h"
#include "AdoptionListModel.h"
#include <QHeaderView>
#include <QTableView>
#include <QHBoxLayout>
#include <QLabel>
#include <QFormLayout>
#include <QGridLayout>
#include <QMessageBox>
#include <QRadioButton>
#include <QButtonGroup>
#include <QApplication>
#include <QDesktopServices>
#include <QUrl>
#include <QShortcut>
#include <QTimer>

using namespace std;

// Main Window constructor
GUI::GUI(ServiceAdmin& service_admin, ServiceUser& service_user)
    : service_admin(service_admin), service_user(service_user)
{
    // Initialize main window
    setWindowTitle("Pet Adoption System");

    // Create main layout
    QVBoxLayout* mainLayout = new QVBoxLayout{this};

    QLabel* titleLabel = new QLabel{"<h1>Pet Adoption System</h1>"};
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    // Create buttons for mode selection
    QHBoxLayout* buttonsLayout = new QHBoxLayout{};
    adminButton = new QPushButton{"Administrator Mode"};
    userButton = new QPushButton{"User Mode"};

    // Add buttons to layout with proper spacing
    buttonsLayout->addStretch();
    buttonsLayout->addWidget(adminButton);
    buttonsLayout->addSpacing(20);
    buttonsLayout->addWidget(userButton);
    buttonsLayout->addStretch();

    mainLayout->addLayout(buttonsLayout);
    mainLayout->addStretch();

    // Connect signals and slots
    connect(adminButton, &QPushButton::clicked, this, &GUI::openAdminWindow);
    connect(userButton, &QPushButton::clicked, this, &GUI::promptFileFormat);

    // Set fixed size for main window
    resize(400, 200);
}

// Open admin window
void GUI::openAdminWindow()
{
    adminWindow = new AdminWindow(service_admin);
    adminWindow->show();
}

// Prompt for file format selection before opening user window
void GUI::promptFileFormat()
{
    QDialog* formatDialog = new QDialog(this);
    formatDialog->setWindowTitle("File Format Selection");

    QVBoxLayout* layout = new QVBoxLayout(formatDialog);

    QLabel* label = new QLabel("Choose adoption list file format:");
    layout->addWidget(label);

    // Create radio buttons for format options
    QRadioButton* csvButton = new QRadioButton("CSV");
    QRadioButton* htmlButton = new QRadioButton("HTML");
    csvButton->setChecked(true); // Default selection

    layout->addWidget(csvButton);
    layout->addWidget(htmlButton);

    // Group radio buttons
    QButtonGroup* formatGroup = new QButtonGroup(formatDialog);
    formatGroup->addButton(csvButton, 1);
    formatGroup->addButton(htmlButton, 2);

    // Add buttons for confirmation
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    QPushButton* confirmButton = new QPushButton("Confirm");
    QPushButton* cancelButton = new QPushButton("Cancel");

    buttonLayout->addStretch();
    buttonLayout->addWidget(confirmButton);
    buttonLayout->addWidget(cancelButton);

    layout->addLayout(buttonLayout);

    // Connect signals and slots
    connect(confirmButton, &QPushButton::clicked, [=]() {
        int option = formatGroup->checkedId();
        string filename;
        unique_ptr<FileExporter> exporter;

        if (option == 1) {
            filename = "adoption_list.csv";
            exporter = make_unique<CSVExporter>();
        } else {
            filename = "adoption_list.html";
            exporter = make_unique<HTMLExporter>();
        }

        service_user.setFileExporter(exporter.release(), filename);

        formatDialog->accept();
        openUserWindow();
    });

    connect(cancelButton, &QPushButton::clicked, formatDialog, &QDialog::reject);

    formatDialog->setFixedSize(300, 200);
    formatDialog->exec();
}

// Open user window
void GUI::openUserWindow()
{
    userWindow = new UserWindow(service_user);
    userWindow->show();
}

// Admin Window Implementation
AdminWindow::AdminWindow(ServiceAdmin& service_admin)
    : service_admin(service_admin)
{
    setWindowTitle("Administrator Mode");

    initGUI();
    populateDogList();
    connectSignalsAndSlots();

    resize(800, 600);
}

void AdminWindow::initGUI()
{
    // Main layout for admin window
    QVBoxLayout* mainLayout = new QVBoxLayout{this};

    QLabel* titleLabel = new QLabel{"<h2>Dog Shelter Administration</h2>"};
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    // Create layout for dog list and details
    QHBoxLayout* contentLayout = new QHBoxLayout{};

    // Dog list section
    QVBoxLayout* listLayout = new QVBoxLayout{};
    QLabel* listLabel = new QLabel{"<b>All Dogs:</b>"};
    listLayout->addWidget(listLabel);

    dogsList = new QListWidget{};
    listLayout->addWidget(dogsList);

    contentLayout->addLayout(listLayout);

    // Dog details section
    QVBoxLayout* detailsLayout = new QVBoxLayout{};
    QLabel* detailsLabel = new QLabel{"<b>Dog Details:</b>"};
    detailsLayout->addWidget(detailsLabel);

    QFormLayout* formLayout = new QFormLayout{};

    breedEdit = new QLineEdit{};
    nameEdit = new QLineEdit{};
    ageEdit = new QLineEdit{};
    photoEdit = new QLineEdit{};

    formLayout->addRow("Breed:", breedEdit);
    formLayout->addRow("Name:", nameEdit);
    formLayout->addRow("Age:", ageEdit);
    formLayout->addRow("Photo URL:", photoEdit);

    detailsLayout->addLayout(formLayout);

    // Buttons for admin actions
    QGridLayout* buttonsLayout = new QGridLayout{};

    addButton = new QPushButton{"Add Dog"};
    removeButton = new QPushButton{"Remove Dog"};
    updateButton = new QPushButton{"Update Dog"};

    buttonsLayout->addWidget(addButton, 0, 0);
    buttonsLayout->addWidget(removeButton, 1, 0);
    buttonsLayout->addWidget(updateButton, 2, 0);

    undoButton = new QPushButton{"Undo"};
    redoButton = new QPushButton{"Redo"};

    buttonsLayout->addWidget(undoButton, 3, 0);
    buttonsLayout->addWidget(redoButton, 4, 0);

    detailsLayout->addLayout(buttonsLayout);
    detailsLayout->addStretch();

    contentLayout->addLayout(detailsLayout);

    mainLayout->addLayout(contentLayout);

    // Add close button at the bottom
    QHBoxLayout* closeLayout = new QHBoxLayout{};
    closeLayout->addStretch();

    closeButton = new QPushButton{"Close"};
    closeLayout->addWidget(closeButton);

    mainLayout->addLayout(closeLayout);

    new QShortcut(QKeySequence("Ctrl+Z"), this, SLOT(undo()));
    new QShortcut(QKeySequence("Ctrl+Y"), this, SLOT(redo()));
}

void AdminWindow::populateDogList()
{
    // Clear the list before populating
    dogsList->clear();

    std::vector<Dog> dogs = service_admin.get_all_service();

    for (const auto& dog : dogs) {
        QString displayText = QString("%1 - %2 (%3 years)").arg(
            QString::fromStdString(dog.getBreed()),
            QString::fromStdString(dog.getName()),
            QString::number(dog.getAge())
        );

        QListWidgetItem* item = new QListWidgetItem(displayText);
        item->setData(Qt::UserRole, QString::fromStdString(dog.getName()));
        dogsList->addItem(item);
    }
}

void AdminWindow::connectSignalsAndSlots()
{
    // Connect signal for when a dog is selected in the list
    connect(dogsList, &QListWidget::itemSelectionChanged, this, &AdminWindow::dogSelected);

    // Connect signals for admin actions
    connect(addButton, &QPushButton::clicked, this, &AdminWindow::addDog);
    connect(removeButton, &QPushButton::clicked, this, &AdminWindow::removeDog);
    connect(updateButton, &QPushButton::clicked, this, &AdminWindow::updateDog);
    //connect(displayButton, &QPushButton::clicked, this, &AdminWindow::populateDogList);

    // Connect signal for closing window
    connect(closeButton, &QPushButton::clicked, this, &AdminWindow::close);

    connect(undoButton, &QPushButton::clicked, this, &AdminWindow::undo);
    connect(redoButton, &QPushButton::clicked, this, &AdminWindow::redo);
}

void AdminWindow::undo()
{
    try {
        service_admin.undo();
        populateDogList();  // Refresh UI
        QMessageBox::information(this, "Undo", "Undo operation completed.");
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Undo Failed", e.what());
    }
}

void AdminWindow::redo()
{
    try {
        service_admin.redo();
        populateDogList();  // Refresh UI
        QMessageBox::information(this, "Redo", "Redo operation completed.");
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Redo Failed", e.what());
    }
}

void AdminWindow::dogSelected()
{
    // Get selected items
    QList<QListWidgetItem*> selectedItems = dogsList->selectedItems();

    // If an item is selected, populate the form fields
    if (!selectedItems.isEmpty()) {
        QString dogName = selectedItems[0]->data(Qt::UserRole).toString();

        // Find dog in the service
        std::vector<Dog> dogs = service_admin.get_all_service();
        for (const auto& dog : dogs) {
            if (dog.getName() == dogName.toStdString()) {
                breedEdit->setText(QString::fromStdString(dog.getBreed()));
                nameEdit->setText(QString::fromStdString(dog.getName()));
                ageEdit->setText(QString::number(dog.getAge()));
                photoEdit->setText(QString::fromStdString(dog.getPhoto()));
                return;
            }
        }
    }
}

void AdminWindow::addDog()
{
    try {
        string breed = breedEdit->text().toStdString();
        string name = nameEdit->text().toStdString();
        string photo = photoEdit->text().toStdString();

        // Validate and convert age
        bool ageValid;
        int age = ageEdit->text().toInt(&ageValid);

        if (!ageValid) {
            throw ValidationException("Age must be a valid number");
        }

        service_admin.add_dog_service(breed, name, age, photo);

        QMessageBox::information(this, "Success", "Dog added successfully!");

        // Clear form fields
        breedEdit->clear();
        nameEdit->clear();
        ageEdit->clear();
        photoEdit->clear();

        // Refresh the dog list
        populateDogList();

    } catch (const DogException& e) {
        QMessageBox::critical(this, "Error", e.what());
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Unexpected Error", e.what());
    }
}

void AdminWindow::removeDog()
{
    try {
        // Get selected dog name
        QList<QListWidgetItem*> selectedItems = dogsList->selectedItems();

        if (selectedItems.isEmpty()) {
            QMessageBox::warning(this, "Warning", "Please select a dog to remove!");
            return;
        }

        QString dogName = selectedItems[0]->data(Qt::UserRole).toString();

        // Confirm removal
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Confirm Removal",
                                     "Are you sure you want to remove " + dogName + "?",
                                     QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::Yes) {
            service_admin.remove_dog_service(dogName.toStdString());
            QMessageBox::information(this, "Success", "Dog removed successfully!");

            // Clear form fields
            breedEdit->clear();
            nameEdit->clear();
            ageEdit->clear();
            photoEdit->clear();

            // Refresh the dog list
            populateDogList();
        }

    } catch (const DogException& e) {
        QMessageBox::critical(this, "Error", e.what());
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Unexpected Error", e.what());
    }
}

void AdminWindow::updateDog()
{
    try {
        // Get selected dog name for update
        QList<QListWidgetItem*> selectedItems = dogsList->selectedItems();

        if (selectedItems.isEmpty()) {
            QMessageBox::warning(this, "Warning", "Please select a dog to update!");
            return;
        }

        string breed = breedEdit->text().toStdString();
        string name = nameEdit->text().toStdString();
        string photo = photoEdit->text().toStdString();

        // Validate and convert age
        bool ageValid;
        int age = ageEdit->text().toInt(&ageValid);

        if (!ageValid) {
            throw ValidationException("Age must be a valid number");
        }

        service_admin.update_dog_service(breed, name, age, photo);

        QMessageBox::information(this, "Success", "Dog updated successfully!");

        // Refresh the dog list
        populateDogList();

    } catch (const DogException& e) {
        QMessageBox::critical(this, "Error", e.what());
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Unexpected Error", e.what());
    }
}

// User Window Implementation
UserWindow::UserWindow(ServiceUser& service_user)
    : service_user(service_user)
{
    setWindowTitle("User Mode");

    initGUI();
    populateAvailableDogs();
    connectSignalsAndSlots();

    resize(800, 600);
}

void UserWindow::initGUI()
{
    // Main layout for user window
    QVBoxLayout* mainLayout = new QVBoxLayout{this};

    QLabel* titleLabel = new QLabel{"<h2>Dog Adoption System</h2>"};
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    // Create tab widget for different user views
    tabWidget = new QTabWidget{};

    // Browse tab
    QWidget* browseTab = new QWidget{};
    QVBoxLayout* browseLayout = new QVBoxLayout{browseTab};

    // Create dog view area
    dogViewWidget = new QWidget{};
    QVBoxLayout* dogViewLayout = new QVBoxLayout{dogViewWidget};

    //currentDogImage = new QLabel{};
    //currentDogImage->setAlignment(Qt::AlignCenter);
    //currentDogImage->setMinimumHeight(200);

    currentDogInfo = new QLabel{};
    currentDogInfo->setAlignment(Qt::AlignCenter);
    currentDogInfo->setStyleSheet("font-size: 14px;");

    //dogViewLayout->addWidget(currentDogImage);
    dogViewLayout->addWidget(currentDogInfo);

    browseLayout->addWidget(dogViewWidget);

    // Create browse navigation buttons
    QHBoxLayout* browseButtonsLayout = new QHBoxLayout{};

    adoptButton = new QPushButton{"Adopt This Dog"};
    nextButton = new QPushButton{"Next Dog"};
    seePhotoButton = new QPushButton{"See Photo"};

    browseButtonsLayout->addWidget(adoptButton);
    browseButtonsLayout->addWidget(nextButton);
    browseButtonsLayout->addWidget(seePhotoButton);

    browseLayout->addLayout(browseButtonsLayout);

    // Filter tab
    QWidget* filterTab = new QWidget{};
    QVBoxLayout* filterLayout = new QVBoxLayout{filterTab};

    // Filter controls
    QFormLayout* filterFormLayout = new QFormLayout{};

    breedFilterEdit = new QLineEdit{};
    ageFilterEdit = new QLineEdit{};

    filterFormLayout->addRow("Breed (leave blank for all):", breedFilterEdit);
    filterFormLayout->addRow("Maximum Age (leave blank for no limit):", ageFilterEdit);

    filterButton = new QPushButton{"Apply Filter"};

    filterLayout->addLayout(filterFormLayout);
    filterLayout->addWidget(filterButton);

    // Filtered dogs view
    filteredDogViewWidget = new QWidget{};
    QVBoxLayout* filteredDogViewLayout = new QVBoxLayout{filteredDogViewWidget};

    //filteredDogImage = new QLabel{};
    //filteredDogImage->setAlignment(Qt::AlignCenter);
    //filteredDogImage->setMinimumHeight(200);

    filteredDogInfo = new QLabel{};
    filteredDogInfo->setAlignment(Qt::AlignCenter);
    filteredDogInfo->setStyleSheet("font-size: 14px;");

    //filteredDogViewLayout->addWidget(filteredDogImage);
    filteredDogViewLayout->addWidget(filteredDogInfo);

    filterLayout->addWidget(filteredDogViewWidget);

    // Create filtered navigation buttons
    QHBoxLayout* filteredButtonsLayout = new QHBoxLayout{};

    adoptFilteredButton = new QPushButton{"Adopt This Dog"};
    nextFilteredButton = new QPushButton{"Next Dog"};
    seeFilteredPhotoButton = new QPushButton{"See Photo"};

    filteredButtonsLayout->addWidget(adoptFilteredButton);
    filteredButtonsLayout->addWidget(nextFilteredButton);
    filteredButtonsLayout->addWidget(seeFilteredPhotoButton);

    filterLayout->addLayout(filteredButtonsLayout);

    // Adoption List tab
    QWidget* adoptionTab = new QWidget{};
    QVBoxLayout* adoptionLayout = new QVBoxLayout{adoptionTab};

    adoptionModel = new AdoptionListModel(this);
    adoptionTableView = new QTableView{};
    adoptionTableView->setModel(adoptionModel);
    adoptionTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    adoptionTableView->setSelectionMode(QAbstractItemView::SingleSelection);
    adoptionTableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    adoptionTableView->horizontalHeader()->setStretchLastSection(true);

    adoptionLayout->addWidget(adoptionTableView);

    QTimer::singleShot(0, this, [=]() {
        adoptionTableView->resizeColumnsToContents();
        adoptionTableView->setColumnWidth(1, 100);
        adoptionTableView->setColumnWidth(0, 100);
});

    // Add buttons for adoption list actions
    QHBoxLayout* adoptionButtonsLayout = new QHBoxLayout{};

    openFileButton = new QPushButton{"Open Adoption List File"};

    adoptionButtonsLayout->addWidget(openFileButton);
    adoptionLayout->addLayout(adoptionButtonsLayout);

    // Add tabs to tab widget
    tabWidget->addTab(browseTab, "Browse Dogs");
    tabWidget->addTab(filterTab, "Filter Dogs");
    tabWidget->addTab(adoptionTab, "Adoption List");

    mainLayout->addWidget(tabWidget);

    // Add close button at the bottom
    QHBoxLayout* closeLayout = new QHBoxLayout{};
    closeLayout->addStretch();

    closeButton = new QPushButton{"Close"};
    closeLayout->addWidget(closeButton);

    mainLayout->addLayout(closeLayout);

    // Initially hide the filtered dog view
    filteredDogViewWidget->hide();
}

void UserWindow::populateAvailableDogs()
{
    availableDogs = service_user.get_all_user();
    currentDogIndex = 0;

    updateDogDisplay();
}

void UserWindow::updateDogDisplay()
{
    if (availableDogs.empty()) {
        currentDogInfo->setText("No dogs available for adoption.");
        //currentDogImage->clear();
        adoptButton->setEnabled(false);
        nextButton->setEnabled(false);
        seePhotoButton->setEnabled(false);
        return;
    }

    if (currentDogIndex >= availableDogs.size()) {
        currentDogIndex = 0;
    }

    const Dog& dog = availableDogs[currentDogIndex];

    // Update dog information
    QString info = QString("<b>Name:</b> %1<br><b>Breed:</b> %2<br><b>Age:</b> %3<br><b>Photo URL:</b> %4")
                  .arg(QString::fromStdString(dog.getName()))
                  .arg(QString::fromStdString(dog.getBreed()))
                  .arg(std::to_string(dog.getAge()))
                  .arg(QString::fromStdString(dog.getPhoto()));

    currentDogInfo->setText(info);

    // Enable buttons
    adoptButton->setEnabled(true);
    nextButton->setEnabled(true);
    seePhotoButton->setEnabled(true);
}

void UserWindow::updateFilteredDogDisplay()
{
    if (filteredDogs.empty()) {
        filteredDogInfo->setText("No dogs match your criteria.");
        adoptFilteredButton->setEnabled(false);
        nextFilteredButton->setEnabled(false);
        seeFilteredPhotoButton->setEnabled(false);
        return;
    }

    if (filteredDogIndex >= filteredDogs.size()) {
        filteredDogIndex = 0;
    }

    const Dog& dog = filteredDogs[filteredDogIndex];

    // Update dog information
    QString info = QString("<b>Name:</b> %1<br><b>Breed:</b> %2<br><b>Age:</b> %3<br><b>Photo URL:</b> %4")
                  .arg(QString::fromStdString(dog.getName()))
                  .arg(QString::fromStdString(dog.getBreed()))
                  .arg(std::to_string(dog.getAge()))
                  .arg(QString::fromStdString(dog.getPhoto()));

    filteredDogInfo->setText(info);

    // Enable buttons
    adoptFilteredButton->setEnabled(true);
    nextFilteredButton->setEnabled(true);
    seeFilteredPhotoButton->setEnabled(true);

    // Show the filtered dog view
    filteredDogViewWidget->show();
}

void UserWindow::connectSignalsAndSlots()
{
    // Browse tab connections
    connect(adoptButton, &QPushButton::clicked, this, &UserWindow::adoptCurrentDog);
    connect(nextButton, &QPushButton::clicked, this, &UserWindow::showNextDog);
    connect(seePhotoButton, &QPushButton::clicked, this, &UserWindow::seeCurrentPhoto);

    // Filter tab connections
    connect(filterButton, &QPushButton::clicked, this, &UserWindow::applyFilter);
    connect(adoptFilteredButton, &QPushButton::clicked, this, &UserWindow::adoptFilteredDog);
    connect(nextFilteredButton, &QPushButton::clicked, this, &UserWindow::showNextFilteredDog);
    connect(seeFilteredPhotoButton, &QPushButton::clicked, this, &UserWindow::seeFilteredPhoto);

    // Adoption list tab connections
    connect(openFileButton, &QPushButton::clicked, this, &UserWindow::openAdoptionFile);

    // Tab changed connection
    connect(tabWidget, &QTabWidget::currentChanged, this, &UserWindow::tabChanged);

    // Close button connection
    connect(closeButton, &QPushButton::clicked, this, &UserWindow::close);
}

void UserWindow::tabChanged(int index)
{
    if (index == 2) { // Adoption List tab
        updateAdoptionList();
    }
}

void UserWindow::updateAdoptionList()
{
    std::vector<Dog> adoption = service_user.get_adoption_list();
    adoptionModel->setDogs(adoption);
}

void UserWindow::adoptCurrentDog()
{
    if (availableDogs.empty() || currentDogIndex >= availableDogs.size()) {
        return;
    }

    const Dog& dog = availableDogs[currentDogIndex];

    if (service_user.adopt_dog(dog.getName())) {
        QMessageBox::information(this, "Success",
                               QString("You've added %1 to your adoption list!")
                               .arg(QString::fromStdString(dog.getName())));
    } else {
        QMessageBox::warning(this, "Note",
                           "This dog is already in your adoption list.");
    }

    showNextDog();
}

void UserWindow::showNextDog()
{
    if (!availableDogs.empty()) {
        currentDogIndex++;
        if (currentDogIndex >= availableDogs.size()) {
            currentDogIndex = 0;
        }
        updateDogDisplay();
    }
}

void UserWindow::seeCurrentPhoto()
{
    if (availableDogs.empty() || currentDogIndex >= availableDogs.size()) {
        return;
    }

    const Dog& dog = availableDogs[currentDogIndex];
    QDesktopServices::openUrl(QUrl(QString::fromStdString(dog.getPhoto())));
}

void UserWindow::applyFilter()
{
    string breed = breedFilterEdit->text().toStdString();

    int maxAge = -1;
    QString ageText = ageFilterEdit->text();

    if (!ageText.isEmpty()) {
        bool ok;
        maxAge = ageText.toInt(&ok);

        if (!ok || maxAge < 0) {
            QMessageBox::warning(this, "Invalid Input",
                               "Please enter a valid positive number for age or leave it blank.");
            return;
        }
    }

    filteredDogs = service_user.filter_dogs(breed, maxAge);
    filteredDogIndex = 0;

    if (filteredDogs.empty()) {
        QMessageBox::information(this, "No Results",
                               "No dogs match your criteria.");
    }

    updateFilteredDogDisplay();
}

void UserWindow::adoptFilteredDog()
{
    if (filteredDogs.empty() || filteredDogIndex >= filteredDogs.size()) {
        return;
    }

    const Dog& dog = filteredDogs[filteredDogIndex];

    if (service_user.adopt_dog(dog.getName())) {
        QMessageBox::information(this, "Success",
                               QString("You've added %1 to your adoption list!")
                               .arg(QString::fromStdString(dog.getName())));
    } else {
        QMessageBox::warning(this, "Note",
                           "This dog is already in your adoption list.");
    }

    showNextFilteredDog();
}

void UserWindow::showNextFilteredDog()
{
    if (!filteredDogs.empty()) {
        filteredDogIndex++;
        if (filteredDogIndex >= filteredDogs.size()) {
            filteredDogIndex = 0;
        }
        updateFilteredDogDisplay();
    }
}

void UserWindow::seeFilteredPhoto()
{
    if (filteredDogs.empty() || filteredDogIndex >= filteredDogs.size()) {
        return;
    }

    const Dog& dog = filteredDogs[filteredDogIndex];
    QDesktopServices::openUrl(QUrl(QString::fromStdString(dog.getPhoto())));
}

void UserWindow::openAdoptionFile()
{
    try {
        service_user.view_adoption_list();
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", e.what());
    }
}
