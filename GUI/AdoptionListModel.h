#pragma once
#include <QAbstractTableModel>
#include "Dog.h"
#include "ServiceUser.h"

class AdoptionListModel : public QAbstractTableModel {
	Q_OBJECT

private:
	std::vector<Dog> dogs;

public:
	AdoptionListModel(QObject* parent = nullptr) : QAbstractTableModel(parent) {}

	void setDogs(const std::vector<Dog>& newDogs) {
		dogs = newDogs;
		emit layoutChanged();
	}

	int rowCount(const QModelIndex& parent = QModelIndex()) const override {
		return dogs.size();
	}

	int columnCount(const QModelIndex& parent = QModelIndex()) const override {
		return 4;  // Breed, Name, Age, Photo
	}

	QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override {
		if (role != Qt::DisplayRole || !index.isValid())
			return QVariant();

		const Dog& dog = dogs[index.row()];
		switch (index.column()) {
		case 0: return QString::fromStdString(dog.getBreed());
		case 1: return QString::fromStdString(dog.getName());
		case 2: return dog.getAge();
		case 3: return QString::fromStdString(dog.getPhoto());
		default: return QVariant();
		}
	}

	QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override {
		if (role != Qt::DisplayRole || orientation != Qt::Horizontal)
			return QVariant();

		switch (section) {
		case 0: return "Breed";
		case 1: return "Name";
		case 2: return "Age";
		case 3: return "Photo";
		default: return QVariant();
		}
	}
};
