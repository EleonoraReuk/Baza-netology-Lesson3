#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Address {
private:
	string city;
	string street;
	int houseNumber;
	int apartmentNumber;

public:
	Address(const string& city, const string& street, int houseNumber, int apartmentNumber)
		: city(city), street(street), houseNumber(houseNumber), apartmentNumber(apartmentNumber) {}


	string getOutputAddress() const {
		return city + ", " + street + ", " + to_string(houseNumber) + ", " + to_string(apartmentNumber);
	}

	string getCity() const {
		return city;
	}
};


void sort(Address** addresses, int size) {
	for (int i = 0; i < size - 1; i++) {
		for (int j = 0; j < size - i - 1; j++) {
			if (addresses[i]->getCity() > addresses[j + 1]->getCity()) {
				Address* temp = addresses[j];
				addresses[j] = addresses[j + 1];
				addresses[j + 1] = temp;
			}
		}
	}
}


int main() {
	ifstream inputFile("in.txt");
	ofstream outputFile("out.txt");

	if (!inputFile.is_open()) {
		cerr << "Ошибка открытия файла in.txt" << endl;
		return 1;
	}

	if (!outputFile.is_open()) {
		cerr << "Ошибка открытия файла out.txt" << endl;
		return 1;
	}

	int N;
	inputFile >> N;
	inputFile.ignore();

	Address** addresses = new Address*[N];

	for (int i = 0; i < N; i++) {
		string city, street;
		int houseNumber, apartmentNumber;

		getline(inputFile, city);
		getline(inputFile, street);
		inputFile >> houseNumber;
		inputFile >> apartmentNumber;
		inputFile.ignore();

		addresses[i] = new Address(city, street, houseNumber, apartmentNumber);
	}

	sort(addresses, N);

	outputFile << N << endl;
	for (int i = 0; i < N; i++) {
		outputFile << addresses[i]->getOutputAddress() << endl;
	}

	for (int i = 0; i < N; i++) {
		delete addresses[i];
	}
	delete[] addresses;

	inputFile.close();
	outputFile.close();

	return 0;
}
