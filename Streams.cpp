#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;
typedef unsigned short int ushort;

class Applier {
private:
    string _name;
    ushort _age;
    string _speciality;
    string _text;

public:
    Applier(const string& name, ushort age, const string& speciality, const string& text) {
        this->_name = name;
        this->_age = age;
        this->_speciality = speciality;
        this->_text = text;
    }

    string getName() const { return this->_name; }
    ushort getAge() const { return this->_age; }
    string getSpeciality() const { return this->_speciality; }
    string getText() const { return this->_text; }

    void showApplier() const {
        cout << "| " << left << setw(15) << _name
            << "| " << setw(7) << _age
            << "| " << setw(15) << _speciality
            << "| " << setw(15) << _text << " |" << endl;
    }
};

class Company {
private:
    vector<Applier*> appliers;

public:
    void hireUp(Applier* cv) {
        appliers.push_back(cv);
    }

    void writeToFile(const string& filename) {
        ofstream file(filename);
        for (const auto& cv : appliers) {
            file << cv->getName() << " " << cv->getAge() << " "
                << cv->getSpeciality() << " " << cv->getText() << "\n";
        }
        file.close();
    }

    void readFromFile(const string& filename) {
        ifstream file(filename);
        string name, spec, text;
        ushort age;

        cout << setfill('=') << setw(60) << "" << endl << setfill(' ');
        cout << "| " << left << setw(15) << "AD" << "| " << setw(7) << "YAS"
            << "| " << setw(15) << "IXTISAS" << "| " << setw(15) << "METN" << " |" << endl;
        cout << setfill('-') << setw(60) << "" << endl << setfill(' ');

        while (file >> name >> age >> spec >> text) {
            Applier* temp = new Applier(name, age, spec, text);
            temp->showApplier();
            delete temp;
        }
        cout << setfill('=') << setw(60) << "" << endl;
        file.close();
    }

    ~Company() {
        for (auto& cv : appliers) delete cv;
    }
};

int main() {
    Company company;

    company.hireUp(new Applier("Ceyhun", 18, "IT", "Empty1"));
    company.hireUp(new Applier("Sebine", 17, "Designer", "Empty2"));

    company.writeToFile("company.txt");

    company.readFromFile("company.txt");

    return 0;
}