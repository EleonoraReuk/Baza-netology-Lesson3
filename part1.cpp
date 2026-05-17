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
	Address(const string& c, const string& s, int house, int apart)
		: city(c), street(s), houseNumber(house), apartmentNumber(apart) {}

	string getOutputAddress() const {
		return city + ", " + street + ", " + to_string(houseNumber) + ", " + to_string(apartmentNumber);
	}
};

int main() {
	ifstream inFile("in.txt");
	if (!inFile.is_open()) {
		cerr << "Ошибка открытия файла in.txt" << endl;
		return 1;
	}

	int N;
	inFile >> N;
	inFile.ignore();

	Address** addresses = new Address* [N];

	for (int i = 0; i < N; i++) {
		string city, street;
		int house, apartment;

		getline(inFile, city);
		getline(inFile, street);
		inFile >> house;
		inFile >> apartment;
		inFile.ignore();

		addresses[i] = new Address(city, street, house, apartment);
	}

	inFile.close();

	ofstream outFile("out.txt");
	if (!outFile.is_open()) {
		cerr << "Ошибка открытия файла out.txt" << endl;

		for (int i = 0; i < N; i++) {
			delete addresses[i];
		}
		delete[] addresses;

		return 1;
	}

	outFile << N << endl;

	for (int i = N - 1; i >= 0; i--) {
		outFile << addresses[i]->getOutputAddress() << endl;
	}

	outFile.close();

	for (int i = 0; i < N; i++) {
		delete addresses[i];
	}
	delete[] addresses;
	
	return 0;
}
