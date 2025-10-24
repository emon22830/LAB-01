#include "Student.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

Student::Student(const string& name, double mark) {
    this->name = name;
    this->mark = mark;
}


const string& Student::getName() const {
    return name;
}

double Student::getMark() const {
    return mark;
}


bool StudentManager::loadFromFile(const string& filename) {
    ifstream infile(filename);
    if (!infile.is_open()) {
        return false;
    }

    students.clear();
    string name;
    double mark;

  
    while (infile >> name >> mark) {
        students.push_back(Student(name, mark));
    }

    infile.close();
    return true;
}

void StudentManager::displayAll() const {
    cout << "Student Name      Mark" << endl;
    cout << "------------------------" << endl;

    for (const auto& s : students) {
        cout << left << setw(18) << s.getName();
        double m = s.getMark();
        if (floor(m) == m) {
            cout << (long long)m; 
        } else {
            cout << m;
        }
        cout << endl;
    }
}

double StudentManager::calculateAverage() const {
    if (students.empty()) return 0.0;

    double sum = 0.0;
    for (const auto& s : students) {
        sum += s.getMark();
    }

    return sum / students.size();
}

bool StudentManager::saveToFile(const string& filename) const {
    ofstream outfile(filename);
    if (!outfile.is_open()) {
        return false;
    }

    outfile << "Student Name      Mark" << endl;
    outfile << "------------------------" << endl;

    for (const auto& s : students) {
        outfile << left << setw(18) << s.getName();
        double m = s.getMark();
        if (floor(m) == m) {
            outfile << (long long)m;
        } else {
            outfile << m;
        }
        outfile << endl;
    }

    outfile << endl;
    double avg = calculateAverage();

    outfile << "Average mark: ";
    if (floor(avg) == avg) {
        outfile << (long long)avg;
    } else {
        outfile << avg;
    }
    outfile << endl;

    outfile.close();
    return true;
}
