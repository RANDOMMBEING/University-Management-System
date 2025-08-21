#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <limits>
#include <thread>
#include <chrono>
#include <cstdlib>

using namespace std;

class Student {
private:
    string rollNo, name, subject, address;
public:
    Student() : rollNo(""), name(""), subject(""), address("") {}

    Student(const string& r, const string& n, const string& s, const string& a)
        : rollNo(r), name(n), subject(s), address(a) {}

    string getRollNo() const { return rollNo; }
    string getName() const { return name; }
    string getSubject() const { return subject; }
    string getAddress() const { return address; }

    void setAddress(const string& a) { address = a; }
};

vector<Student> students;
const string DATA_FILE = "university.txt";

void saveToFile() {
    ofstream out(DATA_FILE);
    if (!out) {
        cout << "\tError: File cannot be opened for writing!" << endl;
        return;
    }
    for (const auto& student : students) {
        out << student.getRollNo() << " : "
            << student.getName() << " : "
            << student.getSubject() << " : "
            << student.getAddress() << endl;
    }
    out.close();
}

void loadFromFile() {
    students.clear();
    ifstream in(DATA_FILE);
    if (!in) {
        return;
    }

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;

        string rollNo, name, subject, address;
        size_t pos1 = line.find(" : ");
        size_t pos2 = line.find(" : ", pos1 + 1);
        size_t pos3 = line.find(" : ", pos2 + 1);

        if (pos1 != string::npos && pos2 != string::npos && pos3 != string::npos) {
            rollNo = line.substr(0, pos1);
            name = line.substr(pos1 + 3, pos2 - (pos1 + 3));
            subject = line.substr(pos2 + 3, pos3 - (pos2 + 3));
            address = line.substr(pos3 + 3);
            students.emplace_back(rollNo, name, subject, address);
        }
    }
    in.close();
}

void addStudent() {
    string rollNo, name, subject, address;

    cout << "\tEnter RollNo Of Student: ";
    cin >> rollNo;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\tEnter Name Of Student: ";
    getline(cin, name);
    cout << "\tEnter Subject Of Student: ";
    getline(cin, subject);
    cout << "\tEnter Address Of Student: ";
    getline(cin, address);

    students.emplace_back(rollNo, name, subject, address);
    saveToFile();
    cout << "\tStudent Added Successfully!" << endl;
}

void searchStudent() {
    string rollNo;
    cout << "\tEnter RollNo Of Student to search: ";
    cin >> rollNo;

    bool found = false;
    for (const auto& student : students) {
        if (student.getRollNo() == rollNo) {
            cout << "\n\tStudent Found!\n";
            cout << "\tRollNo: " << student.getRollNo() << endl;
            cout << "\tName: " << student.getName() << endl;
            cout << "\tSubject: " << student.getSubject() << endl;
            cout << "\tAddress: " << student.getAddress() << endl;
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "\n\tStudent Not Found!" << endl;
    }
}

void updateStudent() {
    string rollNo;
    cout << "\tEnter RollNo of Student to update: ";
    cin >> rollNo;

    bool found = false;
    for (auto& student : students) {
        if (student.getRollNo() == rollNo) {
            string newAddress;
            cout << "\n\tStudent Found. Enter new Address: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, newAddress);
            student.setAddress(newAddress);
            found = true;
            break;
        }
    }

    if (found) {
        saveToFile();
        cout << "\n\tData Updated Successfully!" << endl;
    } else {
        cout << "\n\tStudent was Not Found!" << endl;
    }
}

bool login() {
    string username, password;
    cout << "\tEnter username: ";
    cin >> username;
    cout << "\tEnter password: ";
    cin >> password;

    if (username == "admin" && password == "admin123") {
        cout << "\n\tLogin successful. Welcome, Admin.\n";
        return true;
    } else {
        cout << "\n\tInvalid credentials. Please try again.\n";
        return false;
    }
}

int main() {
    loadFromFile();

    bool loggedIn = false;
    while (!loggedIn) {
        system("clear");
        cout << "\t--- Login to University Management System ---\n";
        loggedIn = login();
        if (!loggedIn) {
            this_thread::sleep_for(chrono::seconds(3));
        }
    }

    bool exit = false;
    while (!exit) {
        system("clear");
        cout << "\tWelcome To University Management System" << endl;
        cout << "\t***************************************" << endl;
        cout << "\t1. Add Student." << endl;
        cout << "\t2. Search Student." << endl;
        cout << "\t3. Update Data of Student." << endl;
        cout << "\t4. Exit." << endl;
        cout << "\tEnter Your Choice: ";

        int val;
        cin >> val;

        switch (val) {
            case 1:
                system("clear");
                addStudent();
                this_thread::sleep_for(chrono::seconds(3));
                break;
            case 2:
                system("clear");
                searchStudent();
                this_thread::sleep_for(chrono::seconds(3));
                break;
            case 3:
                system("clear");
                updateStudent();
                this_thread::sleep_for(chrono::seconds(3));
                break;
            case 4:
                system("clear");
                exit = true;
                cout << "\tGood Luck!" << endl;
                this_thread::sleep_for(chrono::seconds(3));
                break;
            default:
                cout << "\tInvalid choice. Please enter a number between 1 and 4." << endl;
                this_thread::sleep_for(chrono::seconds(3));
                break;
        }
    }

    return 0;
}