#include <iostream>
#include <stack>
#include <string>
#include <limits>
using namespace std;

void displayStack(stack<string> s) {
    // Copy the stack so displaying it does not change the original.
    if (s.empty()) {
        cout << "(empty)";
        return;
    }
    while (!s.empty()) {
        cout << s.top();
        s.pop();
        if (!s.empty()) cout << " <- ";
    }
}

int main() {
    stack<string> backStack;
    stack<string> forwardStack;
    string currentPage = "";
    int choice;
    
    do {
        cout << "\n\n===== Browser Navigation Menu =====\n";
        cout << "1. Visit New Page\n";
        cout << "2. Back Navigation\n";
        cout << "3. Forward Navigation\n";
        cout << "4. Display Current Page\n";
        cout << "5. Display Navigation History\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        
        if (!(cin >> choice)) {
            cout << "Invalid input. Exiting.\n";
            break;
        }
        
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (choice) {
            case 1: {
                string page;
                cout << "Enter webpage name or URL: ";
                getline(cin, page);
                if (page.empty()) {
                    cout << "Page name cannot be empty.\n";
                    break;
                }
                if (!currentPage.empty())
                    backStack.push(currentPage);
                currentPage = page;
                // A new visit creates a new path, so forward history is discarded.
                while (!forwardStack.empty())
                    forwardStack.pop();
                cout << "Opened: " << currentPage << '\n';
                break;
            }
            case 2:
                if (backStack.empty()) {
                    cout << "Cannot go back: no previous page.\n";
                } else {
                    if (!currentPage.empty())
                        forwardStack.push(currentPage);
                    currentPage = backStack.top();
                    backStack.pop();
                    cout << "Moved back to: " << currentPage << '\n';
                }
                break;
            case 3:
                if (forwardStack.empty()) {
                    cout << "Cannot go forward: no forward page.\n";
                } else {
                    if (!currentPage.empty())
                        backStack.push(currentPage);
                    currentPage = forwardStack.top();
                    forwardStack.pop();
                    cout << "Moved forward to: " << currentPage << '\n';
                }
                break;
            case 4:
                if (currentPage.empty())
                    cout << "No webpage is currently open.\n";
                else
                    cout << "Current page: " << currentPage << '\n';
                break;
            case 5:
                cout << "Back stack (top first): ";
                displayStack(backStack);
                cout << "\nCurrent page: "
                     << (currentPage.empty() ? "(none)" : currentPage);
                cout << "\nForward stack (top first): ";
                displayStack(forwardStack);
                cout << '\n';
                break;
            case 0:
                cout << "Exiting browser navigation simulator.\n";
                break;
            default:
                cout << "Invalid choice. Please select 0 to 5.\n";
        }
    } while (choice != 0);
    
    return 0;
}