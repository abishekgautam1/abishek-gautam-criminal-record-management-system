#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <limits>
#include <cctype>

using namespace std;

class Criminal {
private:
    string id;
    string name;
    int age;
    string gender;
    string crimeType;
    string crimeDate;
    string status;
    string description;

public:
    Criminal() {
        id = "";
        name = "";
        age = 0;
        gender = "";
        crimeType = "";
        crimeDate = "";
        status = "";
        description = "";
    }

    Criminal(string i, string n, int a, string g, string ct, string cd, string s, string d) {
        id = i;
        name = n;
        age = a;
        gender = g;
        crimeType = ct;
        crimeDate = cd;
        status = s;
        description = d;
    }

    void setId(string i) { id = i; }
    void setName(string n) { name = n; }
    void setAge(int a) { age = a; }
    void setGender(string g) { gender = g; }
    void setCrimeType(string ct) { crimeType = ct; }
    void setCrimeDate(string cd) { crimeDate = cd; }
    void setStatus(string s) { status = s; }
    void setDescription(string d) { description = d; }

    string getId() const { return id; }
    string getName() const { return name; }
    int getAge() const { return age; }
    string getGender() const { return gender; }
    string getCrimeType() const { return crimeType; }
    string getCrimeDate() const { return crimeDate; }
    string getStatus() const { return status; }
    string getDescription() const { return description; }

    void display() const {
        cout << "\n----------------------------------------\n";
        cout << " Criminal ID   : " << id << endl;
        cout << " Name          : " << name << endl;
        cout << " Age           : " << age << endl;
        cout << " Gender        : " << gender << endl;
        cout << " Crime Type    : " << crimeType << endl;
        cout << " Crime Date    : " << crimeDate << endl;
        cout << " Status        : " << status << endl;
        cout << " Description   : " << description << endl;
        cout << "----------------------------------------\n";
    }

    string toFileString() const {
        stringstream ss;
        ss << id << "|" << name << "|" << age << "|" << gender << "|"
           << crimeType << "|" << crimeDate << "|" << status << "|" << description;
        return ss.str();
    }

    bool fromFileString(const string& line) {
        stringstream ss(line);
        string token;
        string tokens[8];
        int i = 0;
        while (getline(ss, token, '|') && i < 8) {
            tokens[i++] = token;
        }
        if (i != 8) return false;
        id = tokens[0];
        name = tokens[1];
        age = stoi(tokens[2]);
        gender = tokens[3];
        crimeType = tokens[4];
        crimeDate = tokens[5];
        status = tokens[6];
        description = tokens[7];
        return true;
    }
};

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

int getValidatedInt(const string& prompt, int minVal = 0, int maxVal = 150) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minVal && value <= maxVal) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            cout << "Enter a value between " << minVal << " and " << maxVal << ".\n";
        } else {
            cout << "Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

string getValidatedString(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        size_t start = value.find_first_not_of(" \t");
        size_t end = value.find_last_not_of(" \t");
        if (start != string::npos) {
            value = value.substr(start, end - start + 1);
            if (!value.empty()) return value;
        }
        cout << "Input cannot be empty.\n";
    }
}

bool idExists(const string& id) {
    ifstream file("criminals.txt");
    if (!file) return false;
    string line;
    Criminal temp;
    while (getline(file, line)) {
        if (temp.fromFileString(line) && temp.getId() == id) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

void addRecord() {
    clearScreen();
    cout << "========== ADD NEW CRIMINAL RECORD ==========\n\n";

    string id = getValidatedString("Enter Criminal ID (e.g. CR001): ");
    if (idExists(id)) {
        cout << "\nID already exists!\n";
        pause();
        return;
    }

    string name = getValidatedString("Enter Full Name: ");
    int age = getValidatedInt("Enter Age: ", 10, 100);
    string gender = getValidatedString("Enter Gender (Male/Female/Other): ");
    string crimeType = getValidatedString("Enter Crime Type: ");
    string crimeDate = getValidatedString("Enter Crime Date (DD-MM-YYYY): ");
    string status = getValidatedString("Enter Status (Wanted/Arrested/Convicted/Released): ");
    string description = getValidatedString("Enter Description: ");

    Criminal c(id, name, age, gender, crimeType, crimeDate, status, description);

    ofstream file("criminals.txt", ios::app);
    if (!file) {
        cout << "\nUnable to open file!\n";
        pause();
        return;
    }
    file << c.toFileString() << endl;
    file.close();

    cout << "\nRecord added successfully!\n";
    pause();
}

void displayAll() {
    clearScreen();
    cout << "========== ALL CRIMINAL RECORDS ==========\n";

    ifstream file("criminals.txt");
    if (!file) {
        cout << "\nNo records found.\n";
        pause();
        return;
    }

    string line;
    Criminal temp;
    int count = 0;
    while (getline(file, line)) {
        if (temp.fromFileString(line)) {
            temp.display();
            count++;
        }
    }
    file.close();

    if (count == 0)
        cout << "\nNo records present.\n";
    else
        cout << "\nTotal records: " << count << endl;

    pause();
}

void searchRecord() {
    clearScreen();
    cout << "========== SEARCH CRIMINAL RECORD ==========\n\n";
    cout << "1. Search by ID\n";
    cout << "2. Search by Name\n";
    cout << "Enter choice: ";
    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    ifstream file("criminals.txt");
    if (!file) {
        cout << "\nNo records found.\n";
        pause();
        return;
    }

    string line;
    Criminal temp;
    bool found = false;

    if (choice == 1) {
        string id = getValidatedString("Enter Criminal ID: ");
        while (getline(file, line)) {
            if (temp.fromFileString(line) && temp.getId() == id) {
                temp.display();
                found = true;
                break;
            }
        }
    } else if (choice == 2) {
        string name = getValidatedString("Enter Name: ");
        for (char& c : name) c = tolower(c);
        while (getline(file, line)) {
            if (temp.fromFileString(line)) {
                string recName = temp.getName();
                for (char& c : recName) c = tolower(c);
                if (recName.find(name) != string::npos) {
                    temp.display();
                    found = true;
                }
            }
        }
    } else {
        cout << "Invalid choice!\n";
        file.close();
        pause();
        return;
    }

    file.close();
    if (!found)
        cout << "\nNo matching record found.\n";
    pause();
}

void updateRecord() {
    clearScreen();
    cout << "========== UPDATE CRIMINAL RECORD ==========\n\n";

    string id = getValidatedString("Enter Criminal ID to update: ");

    ifstream inFile("criminals.txt");
    if (!inFile) {
        cout << "\nNo records found.\n";
        pause();
        return;
    }

    const int MAX = 500;
    Criminal records[MAX];
    int count = 0;
    string line;
    bool found = false;
    int index = -1;

    while (getline(inFile, line) && count < MAX) {
        if (records[count].fromFileString(line)) {
            if (records[count].getId() == id) {
                found = true;
                index = count;
            }
            count++;
        }
    }
    inFile.close();

    if (!found) {
        cout << "\nRecord not found.\n";
        pause();
        return;
    }

    cout << "\nCurrent Record:\n";
    records[index].display();

    cout << "\nEnter new details (leave blank to keep old value):\n";

    string tempStr;
    cout << "New Name [" << records[index].getName() << "]: ";
    getline(cin, tempStr);
    if (!tempStr.empty()) records[index].setName(tempStr);

    cout << "New Age [" << records[index].getAge() << "]: ";
    string ageStr;
    getline(cin, ageStr);
    if (!ageStr.empty()) {
        try {
            int newAge = stoi(ageStr);
            if (newAge >= 10 && newAge <= 100)
                records[index].setAge(newAge);
        } catch (...) {}
    }

    cout << "New Gender [" << records[index].getGender() << "]: ";
    getline(cin, tempStr);
    if (!tempStr.empty()) records[index].setGender(tempStr);

    cout << "New Crime Type [" << records[index].getCrimeType() << "]: ";
    getline(cin, tempStr);
    if (!tempStr.empty()) records[index].setCrimeType(tempStr);

    cout << "New Crime Date [" << records[index].getCrimeDate() << "]: ";
    getline(cin, tempStr);
    if (!tempStr.empty()) records[index].setCrimeDate(tempStr);

    cout << "New Status [" << records[index].getStatus() << "]: ";
    getline(cin, tempStr);
    if (!tempStr.empty()) records[index].setStatus(tempStr);

    cout << "New Description [" << records[index].getDescription() << "]: ";
    getline(cin, tempStr);
    if (!tempStr.empty()) records[index].setDescription(tempStr);

    ofstream outFile("criminals.txt");
    if (!outFile) {
        cout << "\nError writing to file!\n";
        pause();
        return;
    }
    for (int i = 0; i < count; i++) {
        outFile << records[i].toFileString() << endl;
    }
    outFile.close();

    cout << "\nRecord updated successfully!\n";
    pause();
}

void deleteRecord() {
    clearScreen();
    cout << "========== DELETE CRIMINAL RECORD ==========\n\n";

    string id = getValidatedString("Enter Criminal ID to delete: ");

    ifstream inFile("criminals.txt");
    if (!inFile) {
        cout << "\nNo records found.\n";
        pause();
        return;
    }

    const int MAX = 500;
    Criminal records[MAX];
    int count = 0;
    string line;
    bool found = false;

    while (getline(inFile, line) && count < MAX) {
        if (records[count].fromFileString(line)) {
            if (records[count].getId() == id) {
                found = true;
            } else {
                count++;
            }
        }
    }
    inFile.close();

    if (!found) {
        cout << "\nRecord not found.\n";
        pause();
        return;
    }

    cout << "\nAre you sure you want to delete this record? (Y/N): ";
    char conf;
    cin >> conf;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (conf != 'Y' && conf != 'y') {
        cout << "Deletion cancelled.\n";
        pause();
        return;
    }

    ofstream outFile("criminals.txt");
    if (!outFile) {
        cout << "\nError writing to file!\n";
        pause();
        return;
    }
    for (int i = 0; i < count; i++) {
        outFile << records[i].toFileString() << endl;
    }
    outFile.close();

    cout << "\nRecord deleted successfully!\n";
    pause();
}

void showMenu() {
    clearScreen();
    cout << "================================================\n";
    cout << "     CRIMINAL RECORD MANAGEMENT SYSTEM\n";
    cout << "================================================\n";
    cout << "  1. Add New Criminal Record\n";
    cout << "  2. Display All Records\n";
    cout << "  3. Search Record\n";
    cout << "  4. Update Record\n";
    cout << "  5. Delete Record\n";
    cout << "  6. Exit\n";
    cout << "================================================\n";
    cout << "Enter your choice (1-6): ";
}

int main() {
    int choice;
    do {
        showMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid input!\n";
            pause();
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: addRecord();    break;
            case 2: displayAll();   break;
            case 3: searchRecord(); break;
            case 4: updateRecord(); break;
            case 5: deleteRecord(); break;
            case 6:
                cout << "\nThank you for using the system.\n";
                break;
            default:
                cout << "\nInvalid choice!\n";
                pause();
        }
    } while (choice != 6);

    return 0;
}