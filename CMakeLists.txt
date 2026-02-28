
cmake_minimum_required(VERSION 3.16)
project(pet_adoption_system)

set(CMAKE_CXX_STANDARD 17)

# Use Qt 6.9.0
set(CMAKE_PREFIX_PATH "C:/Qt/6.9.0/mingw_64/lib/cmake")

# Find the Qt6 Widgets package
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Enable automatic handling of Qt features
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

include_directories(
        Domain
        Repository
        Service
        GUI
        FileExporter
        Validator
)

add_executable(pet_adoption_system
        Domain/Dog.cpp
        Domain/Dog.h
        Repository/Repository.cpp
        Repository/Repository.h
        Service/ServiceAdmin.cpp
        Service/ServiceAdmin.h
        Service/ServiceUser.cpp
        Service/ServiceUser.h
        Service/UndoRedoAction.cpp
        Service/UndoRedoAction.h
        FileExporter/FileExporter.cpp
        FileExporter/FileExporter.h
        Validator/DogValidator.h
        Validator/Exceptions.h
        main.cpp
        GUI/gui.cpp
        GUI/gui.h
        GUI/AdoptionListModel.cpp
        GUI/AdoptionListModel.h
)

target_link_libraries(pet_adoption_system PRIVATE Qt6::Widgets)

file(COPY dogs.txt DESTINATION ${CMAKE_BINARY_DIR})
