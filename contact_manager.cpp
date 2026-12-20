
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <limits>

using namespace std;

struct Contact {
    string name;
    string phone;
    string email;
};

vector<Contact> contacts;

string toLowerCase(string text) {
    transform(text.begin(), text.end(), text.begin(),
        [](unsigned char ch) {
            return static_cast<char>(tolower(ch));
        });
    return text;
}

bool isValidPhone(const string& phone) {
    if (phone.length() != 10) {
        return false;
    }

    for (char ch : phone) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }

    return true;
}

bool phoneExists(const string& phone) {
    for (const Contact& contact : contacts) {
        if (contact.phone == phone) {
            return true;
        }
    }
    return false;
}

void loadContacts() {
    contacts.clear();

    ifstream file("contacts.txt");
    Contact contact;

    while (file >> quoted(contact.name)
                >> quoted(contact.phone)
                >> quoted(contact.email)) {
        contacts.push_back(contact);
    }

    file.close();
}

void saveContacts() {
    ofstream file("contacts.txt");

    if (!file) {
        cout << "Error: Could not save contacts file.\n";
        return;
    }

    for (const Contact& contact : contacts) {
        file << quoted(contact.name) << " "
             << quoted(contact.phone) << " "
             << quoted(contact.email) << "\n";
    }

    file.close();
}

void addContact() {
    Contact contact;

    cout << "\n===== ADD CONTACT =====\n";

    cout << "Enter name: ";
    getline(cin, contact.name);

    if (contact.name.empty()) {
        cout << "Name cannot be empty!\n";
        return;
    }

    cout << "Enter 10-digit phone number: ";
    getline(cin, contact.phone);

    if (!isValidPhone(contact.phone)) {
        cout << "Invalid phone number! Enter exactly 10 digits.\n";
        return;
    }

    if (phoneExists(contact.phone)) {
        cout << "This phone number is already saved!\n";
        return;
    }

    cout << "Enter email: ";
    getline(cin, contact.email);

    if (contact.email.empty()) {
        cout << "Email cannot be empty!\n";
        return;
    }

    contacts.push_back(contact);
    saveContacts();

    cout << "\nContact added successfully!\n";
}

void displayContacts() {
    cout << "\n================ CONTACT LIST ================\n";

    if (contacts.empty()) {
        cout << "No contacts available.\n";
        return;
    }

    vector<Contact> sortedContacts = contacts;

    sort(sortedContacts.begin(), sortedContacts.end(),
        [](const Contact& a, const Contact& b) {
            return toLowerCase(a.name) < toLowerCase(b.name);
        });

    cout << left
         << setw(22) << "Name"
         << setw(15) << "Phone"
         << "Email\n";

    cout << "----------------------------------------------------------\n";

    for (const Contact& contact : sortedContacts) {
        cout << left
             << setw(22) << contact.name
             << setw(15) << contact.phone
             << contact.email << "\n";
    }

    cout << "==========================================================\n";
}

vector<size_t> searchContacts(const string& query) {
    vector<size_t> results;
    string searchText = toLowerCase(query);

    for (size_t i = 0; i < contacts.size(); i++) {
        string name = toLowerCase(contacts[i].name);
        string phone = contacts[i].phone;

        if (name.find(searchText) != string::npos ||
            phone.find(searchText) != string::npos) {
            results.push_back(i);
        }
    }

    return results;
}

void searchContact() {
    cout << "\n===== SEARCH CONTACT =====\n";

    if (contacts.empty()) {
        cout << "No contacts available.\n";
        return;
    }

    string query;

    cout << "Enter name or phone to search: ";
    getline(cin, query);

    if (query.empty()) {
        cout << "Search text cannot be empty.\n";
        return;
    }

    vector<size_t> results = searchContacts(query);

    if (results.empty()) {
        cout << "No matching contacts found.\n";
        return;
    }

    cout << "\nMatching contacts:\n";

    cout << left
         << setw(22) << "Name"
         << setw(15) << "Phone"
         << "Email\n";

    cout << "----------------------------------------------------------\n";

    for (size_t index : results) {
        cout << left
             << setw(22) << contacts[index].name
             << setw(15) << contacts[index].phone
             << contacts[index].email << "\n";
    }
}

void deleteContact() {
    cout << "\n===== DELETE CONTACT =====\n";

    if (contacts.empty()) {
        cout << "No contacts available to delete.\n";
        return;
    }

    string query;

    cout << "Enter name or phone to find the contact: ";
    getline(cin, query);

    if (query.empty()) {
        cout << "Search text cannot be empty.\n";
        return;
    }

    vector<size_t> results = searchContacts(query);

    if (results.empty()) {
        cout << "No matching contacts found.\n";
        return;
    }

    cout << "\nMatching contacts:\n";

    for (size_t i = 0; i < results.size(); i++) {
        const Contact& contact = contacts[results[i]];

        cout << i + 1 << ". "
             << contact.name << " | "
             << contact.phone << " | "
             << contact.email << "\n";
    }

    cout << "\nEnter the number of the contact to delete: ";

    string input;
    getline(cin, input);

    stringstream ss(input);
    int choice;
    char extra;

    if (!(ss >> choice) || (ss >> extra) ||
        choice < 1 || choice > static_cast<int>(results.size())) {
        cout << "Invalid selection.\n";
        return;
    }

    size_t index = results[choice - 1];

    cout << "\nSelected contact: " << contacts[index].name << "\n";
    cout << "Are you sure you want to delete this contact? (Y/N): ";

    string confirmation;
    getline(cin, confirmation);

    if (confirmation == "Y" || confirmation == "y") {
        contacts.erase(contacts.begin() + index);
        saveContacts();

        cout << "Contact deleted successfully!\n";
    } else {
        cout << "Deletion cancelled.\n";
    }
}

int readMenuChoice() {
    string input;
    stringstream ss;
    int choice;
    char extra;

    getline(cin, input);
    ss.str(input);

    if (!(ss >> choice) || (ss >> extra)) {
        return -1;
    }

    return choice;
}

int main() {
    loadContacts();

    int choice;

    cout << "Welcome to Contact Management System!\n";

    do {
        cout << "\n========== CONTACT MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add Contact\n";
        cout << "2. View All Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Delete Contact\n";
        cout << "5. Exit\n";
        cout << "===============================================\n";
        cout << "Enter your choice: ";

        choice = readMenuChoice();

        switch (choice) {
            case 1:
                addContact();
                break;

            case 2:
                displayContacts();
                break;

            case 3:
                searchContact();
                break;

            case 4:
                deleteContact();
                break;

            case 5:
                cout << "\nExiting Contact Management System.\n";
                cout << "Goodbye!\n";
                break;

            default:
                cout << "Invalid choice! Please enter 1 to 5.\n";
        }

    } while (choice != 5);

    return 0;
}
