#include <iostream>
#define _CRT_SECURE_NO_WARNINGS
#include <cstring>
using namespace std;

class Person {
    char* surname;
    char* name;
    char* paternal;
    int age;
public:
    Person(const char* surname = " ", const char* name = " ", const char* paternal = " ", int age = 0) {
        this->surname = new char[strlen(surname) + 1];
        strcpy_s(this->surname, strlen(surname) + 1, surname);
        this->name = new char[strlen(name) + 1];
        strcpy_s(this->name, strlen(name) + 1, name);
        this->paternal = new char[strlen(paternal) + 1];
        strcpy_s(this->paternal, strlen(paternal) + 1, paternal);
        this->age = age;
    }

    Person(const Person& other) {
        surname = new char[strlen(other.surname) + 1];
        strcpy_s(surname, strlen(other.surname) + 1, other.surname);
        name = new char[strlen(other.name) + 1];
        strcpy_s(name, strlen(other.name) + 1, other.name);
        paternal = new char[strlen(other.paternal) + 1];
        strcpy_s(paternal, strlen(other.paternal) + 1, other.paternal);
        age = other.age;
    }

    ~Person() {
        delete[] surname;
        delete[] name;
        delete[] paternal;
    }

    void print() {
        cout << "Surname: " << surname << ", Name: " << name << ", Paternal: " << paternal << ", Age: " << age << endl;
    }
};

class Flat {
    Person* people = 0;
    int number;
    int area;
public:
    Flat(int number = 0, int area = 0) {
        this->number = number;
        this->area = area;
        people = nullptr;
    }
    Flat(const Flat& other) {
        number = other.number;
        area = other.area;
        if (other.people) {
            people = new Person(*other.people);
        }
        else {
            people = nullptr;
        }
    }

    ~Flat() {
        delete people;
    }

    void addPerson(const Person& person) {
        if (people) {
            delete people;         
        }
        people = new Person(person); 
    }

    void print() {
        cout << "Flat Number: " << number << ", Area: " << area << endl;
        if (people) {
            people->print();
        }
        else {
            cout << "No residents." << endl;
        }
    }
};

class House {
    Flat* flats;
    int numberOfFlats;
public:
    House(int numberOfFlats = 0) {
        this->numberOfFlats = numberOfFlats;
        flats = new Flat[numberOfFlats];
    }

    House(const House& other) {
        numberOfFlats = other.numberOfFlats;
        flats = new Flat[numberOfFlats];
        for (int i = 0; i < numberOfFlats; i++) {
            flats[i] = other.flats[i];
        }
    }

    ~House() {
        delete[] flats;
    }

    void addFlat(const Flat& flat, int index) {
        if (index >= 0 && index < numberOfFlats) {
            flats[index] = flat;
        }
    }

    void print() {
        cout << "House with " << numberOfFlats << " flats:" << endl;
        for (int i = 0; i < numberOfFlats; i++) {
            flats[i].print();
        }
    }
};

int main()
{
    Person p1("Porezhnik", "Roksolana", "Valerivna", 33);
    Person p2("Rozdoba", "Alina", "Valerivna", 30);
    Flat f1(1, 50);
    f1.addPerson(p1);
    Flat f2(2, 70);
    f2.addPerson(p2);
    House h(2);
    h.addFlat(f1, 0);
    h.addFlat(f2, 1);
    h.print();
    return 0;
}
