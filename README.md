# 🐶 Pet Adoption System (C++ / Qt)

A desktop application built with **C++ and Qt** that simulates a pet adoption center management system.

The project follows a layered architecture and uses file persistence.

---

## 📌 Features

### 👨‍💼 Admin Mode
- Add a new dog
- Remove a dog
- Update dog information
- Data automatically saved to file

### 👤 User Mode
- Browse available dogs
- Adopt a dog
- View adoption list

---

## 🏗 Architecture

The application follows a clean layered design:



The repository is responsible for loading data from file when the application starts and saving it automatically after modifications.

---

## 📂 Project Structure

```
pet_adoption_system/
│
├── Domain/ # Dog entity
├── Repository/ # Data storage & file handling
├── Service/ # Business logic (Admin & User services)
├── GUI/ # Qt graphical interface
├── Validator/ # Input validation & exceptions
├── FileExporter/ # CSV/HTML export functionality
├── dogs.txt # Initial data source
├── main.cpp
└── CMakeLists.txt
```

---

## ⚙️ Build Requirements

- C++17
- Qt
- CMake

---

## ▶️ Build & Run (Terminal)

```bash
mkdir build
cd build
cmake ..
make
./pet_adoption_system
```

Or simply open the project in **CLion** or **Qt Creator** and build normally.

---

## 🚀 Design Principles Used

- Object-Oriented Programming
- Layered Architecture
- Separation of Concerns
- Encapsulation
- File Persistence
- Cross-platform Path Handling

---

## 🎓 Educational Purpose

This project was developed as part of an Object-Oriented Programming course to practice:

- OOP design
- GUI development with Qt
- File I/O in C++
- Clean architecture structure

---

## 📌 Author

Developed for academic purposes as an OOP project.