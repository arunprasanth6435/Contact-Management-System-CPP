
# Contact Management System (C++)

## Project Description

A file-based Contact Management System developed using C++.
It allows users to add, view, search, and delete contacts.
Contact information is stored in a file so that data remains
available after closing and reopening the program.

## Features

- Add new contacts
- Validate that names are not empty
- Validate exactly 10-digit phone numbers
- Prevent duplicate phone numbers
- View all contacts in alphabetical order
- Search contacts by partial name or phone number
- Delete contacts after confirmation
- Save contacts automatically after every change
- Load saved contacts when the program starts

## Concepts Used

- Structures
- Vectors
- Functions
- File handling (fstream)
- Sorting
- String operations
- Input validation

## Project Files

- contact_manager.cpp - Main C++ source code
- contacts.txt - Sample contact data
- README.md - Project documentation
- .gitignore - Excludes compiled files

## Compilation

Using GCC:

g++ -std=c++17 -Wall contact_manager.cpp -o contact_manager.exe

## Run

Windows:

contact_manager.exe

## Sample Run

========== CONTACT MANAGEMENT SYSTEM ==========
1. Add Contact
2. View All Contacts
3. Search Contact
4. Delete Contact
5. Exit

Enter your choice: 1

===== ADD CONTACT =====
Enter name: Alice Johnson
Enter 10-digit phone number: 9876543210
Enter email: alice@example.com

Contact added successfully!

## Sample Search

Enter name or phone to search: Alice

Matching contacts:
Alice Johnson     9876543210     alice@example.com

## Sample Delete

Selected contact: Alice Johnson
Are you sure you want to delete this contact? (Y/N): Y

Contact deleted successfully!

## Data Persistence

Contacts are loaded from contacts.txt when the program starts.
Changes are saved to contacts.txt after adding or deleting contacts.

## Author

Arunprasanth
