#include <iostream>
#include <string>
#include <utility> // For std::swap

using namespace std;

// 2. Book Node Architecture
struct Book {
    int bookID;
    string title;
    string author;
    string availabilityStatus;
    Book* next;
};

// 3. Head Pointer Initialization
Book* head = nullptr;

// 4. Adding a Book (addBook)
void addBook() {
    Book* newBook = new Book;

    cout << "\nEnter Book ID: ";
    cin >> newBook->bookID;
    cin.ignore(); // Flush leftover newline from input buffer

    cout << "Enter Title: ";
    getline(cin, newBook->title);

    cout << "Enter Author: ";
    getline(cin, newBook->author);

    cout << "Enter Availability Status (Available/Issued): ";
    getline(cin, newBook->availabilityStatus);

    newBook->next = nullptr;

    if (head == nullptr) {
        head = newBook;
    } else {
        Book* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newBook;
    }

    cout << "\nBook added successfully.\n";
}

// 5. Displaying Catalog (displayBooks)
void displayBooks() {
    if (head == nullptr) {
        cout << "\nLibrary catalog is empty.\n";
        return;
    }

    Book* temp = head;
    cout << "\nID\tTitle\t\tAuthor\t\tStatus\n";
    cout << "-----------------------------------------------------\n";

    while (temp != nullptr) {
        cout << temp->bookID << "\t"
             << temp->title << "\t\t"
             << temp->author << "\t\t"
             << temp->availabilityStatus << endl;
        temp = temp->next; // Advance pointer
    }
}

// 6 & 7. Removing a Book (removeBook)
void removeBook(int bookID) {
    if (head == nullptr) {
        cout << "\nCatalog empty. Cannot delete.\n";
        return;
    }

    // Case 1: Node to delete is the Head Node
    if (head->bookID == bookID) {
        Book* temp = head;
        head = head->next;
        delete temp; // Free memory
        cout << "\nBook removed successfully.\n";
        return;
    }

    // Case 2: Node to delete is in Middle or End
    Book* current = head;
    while (current->next != nullptr && current->next->bookID != bookID) {
        current = current->next;
    }

    if (current->next == nullptr) {
        cout << "\nBook ID not found.\n";
    } else {
        Book* temp = current->next;
        current->next = temp->next; // Bypass target node
        delete temp;                // Free target node memory
        cout << "\nBook removed successfully.\n";
    }
}

// 8. Search Book Keyword (searchBook)
void searchBook(string keyword) {
    Book* temp = head;
    bool found = false;

    while (temp != nullptr) {
        if (temp->title.find(keyword) != string::npos ||
            temp->author.find(keyword) != string::npos) {
            cout << "\nFound ID: " << temp->bookID
                 << " | Title: " << temp->title
                 << " | Author: " << temp->author
                 << " | Status: " << temp->availabilityStatus << "\n";
            found = true;
        }
        temp = temp->next;
    }

    if (!found) {
        cout << "\nNo matching records found.\n";
    }
}

// 9. Update Availability Status (updateBook)
void updateBook(int bookID) {
    Book* temp = head;
    while (temp != nullptr && temp->bookID != bookID) {
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "\nBook ID not found.\n";
        return;
    }

    cin.ignore();
    cout << "Enter new Availability Status (Available/Issued): ";
    getline(cin, temp->availabilityStatus);
    cout << "\nStatus updated successfully.\n";
}

// 10. Sorting Functions by ID
void sortBooksByID() {
    if (head == nullptr || head->next == nullptr) return;

    for (Book* i = head; i != nullptr; i = i->next) {
        for (Book* j = head; j->next != nullptr; j = j->next) {
            if (j->bookID > j->next->bookID) {
                // Swap Data Fields
                swap(j->bookID, j->next->bookID);
                swap(j->title, j->next->title);
                swap(j->author, j->next->author);
                swap(j->availabilityStatus, j->next->availabilityStatus);
            }
        }
    }
    cout << "\nBooks sorted by ID successfully.\n";
}

// 11. Sorting Functions by Title
void sortBooksByTitle() {
    if (head == nullptr || head->next == nullptr) return;

    for (Book* i = head; i != nullptr; i = i->next) {
        for (Book* j = head; j->next != nullptr; j = j->next) {
            if (j->title > j->next->title) { // Lexicographical comparison
                swap(j->bookID, j->next->bookID);
                swap(j->title, j->next->title);
                swap(j->author, j->next->author);
                swap(j->availabilityStatus, j->next->availabilityStatus);
            }
        }
    }
    cout << "\nBooks sorted by Title successfully.\n";
}

int main() {
    int choice, id;
    string keyword;

    do {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Remove Book\n";
        cout << "4. Search Book\n";
        cout << "5. Update Book Status\n";
        cout << "6. Sort Books by ID\n";
        cout << "7. Sort Books by Title\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                displayBooks();
                break;
            case 3:
                cout << "Enter Book ID to remove: ";
                cin >> id;
                removeBook(id);
                break;
            case 4:
                cin.ignore();
                cout << "Enter title/author keyword to search: ";
                getline(cin, keyword);
                searchBook(keyword);
                break;
            case 5:
                cout << "Enter Book ID to update status: ";
                cin >> id;
                updateBook(id);
                break;
            case 6:
                sortBooksByID();
                break;
            case 7:
                sortBooksByTitle();
                break;
            case 8:
                cout << "Exiting system...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 8);

    return 0;
}