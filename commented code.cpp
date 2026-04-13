#include <iostream>
#include <unordered_map>
#include <stack>
#include <queue>
#include <vector>
#include <fstream>
#include <sstream>

using namespace std;

// Structure representing a contact node
struct Node {
    string name; 
    vector<long long int> phone_numbers;  
    Node* next;  
    Node* prev;  
};

// Class representing the contact book
class ContactBook {
private:
    Node* head;  
    string x;  
    long long int y;  
    stack<Node*> contactStack;  
    queue<Node*> contactQueue;  
    unordered_map<long long, string> contactMap;  

    const string fileName = "contacts.txt"; 

public:
    // Constructor
    ContactBook() {
        head = NULL;
        x = "";
        y = 0;
        loadContactsFromFile();  
    }

    // Function to load contacts from the file
    void loadContactsFromFile() {
        ifstream file(fileName); 
        if (!file) {
            cout << "  No previous data found." << endl;
            return;
        }

        string line;
        while (getline(file, line)) {  // Read each line of the file
            stringstream ss(line);  // Create a stringstream to parse the line
            string name;
            ss >> name;  // Extract the name from the line
            Node* newNode = new Node;  // Create a new contact node
            newNode->name = name;  // Set the name for the new node

            long long int phoneNumber;
            while (ss >> phoneNumber) {  // Extract phone numbers from the line
                newNode->phone_numbers.push_back(phoneNumber);  // Add phone number to the contact
                contactMap[phoneNumber] = name;  
            }

            newNode->next = NULL;
            newNode->prev = NULL;

            // Add the new node to the linked list
            if (head == NULL) {
                head = newNode; 
            } else {
                Node* temp = head;
                while (temp->next != NULL) {  
                    temp = temp->next;
                }
                temp->next = newNode;  
                newNode->prev = temp;
            }

            // Add the node to stack and queue
            contactStack.push(newNode);
            contactQueue.push(newNode);
        }

        file.close();  // Close the file after reading
    }

    // Function to save contacts to the file
    void saveContactsToFile() {
        ofstream file(fileName);  // Open the file in write mode
        Node* temp = head;
        while (temp != NULL) {  // Traverse the linked list
            file << temp->name << " ";  // Write the name to the file
            for (long long int num : temp->phone_numbers) {  // Write all phone numbers
                file << num << " ";  // Save phone numbers
            }
            file << endl;  // New line after each contact
            temp = temp->next;
        }
        file.close();  // Close the file after writing
    }

    // Function to create a new contact and add it to the contact book
    void CreateNode() {
        Node* newer = new Node;  // Create a new contact node
        cout << "  Name of Contact: ";
        cin >> x;  // Get the contact's name

        // Check if a contact with the same name already exists
        Node* temp = head;
        bool nameExists = false;
        while (temp != NULL) {
            if (temp->name == x) {
                nameExists = true;
                break;
            }
            temp = temp->next;
        }

        if (nameExists) {
            // Ask the user if they want to replace the phone numbers
            cout << "  Contact with name '" << x << "' already exists." << endl;
            cout << "  Do you want to replace the phone numbers of this contact? (y/n): ";
            char replaceChoice;
            cin >> replaceChoice;

            if (replaceChoice == 'y' || replaceChoice == 'Y') {
                // Clear existing phone numbers
                temp->phone_numbers.clear();
                cout << "  Replaced phone numbers for contact '" << x << "'." << endl;

                // Add new phone numbers to the existing contact
                int numNumbers;
                cout << "  How many phone numbers do you want to add? ";
                cin >> numNumbers;

                for (int i = 0; i < numNumbers; i++) {
                    cout << "  Enter phone number " << i + 1 << ": ";
                    cin >> y;  // Get the phone number
                    temp->phone_numbers.push_back(y);  // Add phone number

                    // Add to Hash Map for fast lookup
                    contactMap[y] = x;
                }

                saveContactsToFile();  // Save updated contacts to file
                return;  // Return after replacing numbers
            } else {
                cout << "  No changes made to existing contact." << endl;
                return;  // Return without making changes
            }
        }

        // If name doesn't exist, create a new contact
        newer->name = x;  // Set the name for the new contact

        int numNumbers;
        cout << "  How many phone numbers do you want to add? ";
        cin >> numNumbers;  // Get the number of phone numbers

        for (int i = 0; i < numNumbers; i++) {
            cout << "  Enter phone number " << i + 1 << ": ";
            cin >> y;  // Get the phone number
            newer->phone_numbers.push_back(y);  // Add phone number

            // Add to Hash Map for fast lookup
            contactMap[y] = x;
        }

        newer->next = NULL;
        newer->prev = NULL;

        // Add to the linked list
        if (head == NULL) {
            head = newer;  // Set as head if list is empty
        } else {
            Node* temp = head;
            while (temp->next != NULL) {  // Traverse the list to find the last node
                temp = temp->next;
            }
            temp->next = newer;  // Add new node at the end
            newer->prev = temp;
        }

        // Add to Stack and Queue
        contactStack.push(newer);
        contactQueue.push(newer);

        cout << "  Contact Added" << endl;

        saveContactsToFile();  // Save updated contacts to file
    }

    // Function to display all contacts
    void Display() {
        Node* temp = head;
        int count = 0;

        if (temp == NULL) {
            cout << "  No Contacts... Please Add Some Contacts" << endl;
        } else {
            cout << "  Name: " << "      Phone Numbers: \n" << endl;
            while (temp != NULL) {  // Traverse the linked list
                count++;
                cout << "  " << temp->name << "          ";

                // Display all phone numbers
                for (long long int num : temp->phone_numbers) {
                    cout << num << " ";
                }
                cout << endl;
                temp = temp->next;
            }
            cout << "  Total contacts: " << count << endl;
        }
    }

    // Function to search contacts by name or phone number
    void Search() {
        bool check = false;
        Node* temp = head;
        cout << "  Press 1 to Search By Name." << endl;
        cout << "  Press 2 to Search By Number." << endl;
        int command;
        cout << "  Enter the Command: ";
        cin >> command;

        if (command == 1) {
            cout << "  Enter the Name to Search: ";
            cin >> x;  // Get the name to search for
            while (temp != NULL) {  // Traverse the list
                if (temp->name == x) {  // Check if name matches
                    cout << "  Name: " << temp->name << endl;
                    cout << "  Phone Numbers: ";
                    for (long long int num : temp->phone_numbers) {  // Display phone numbers
                        cout << num << " ";
                    }
                    cout << endl;
                    check = true;
                    break;
                }
                temp = temp->next;
            }
            if (!check) {
                cout << "  Name Not Found" << endl;
            }
        } else if (command == 2) {
            cout << "  Enter the Number to Search: ";
            cin >> y;  // Get the phone number to search for
            auto it = contactMap.find(y);  // Search using the hash map
            if (it != contactMap.end()) {  // If found, display contact info
                cout << "  Name: " << it->second << endl;
                cout << "  Phone Number: " << y << endl;
            } else {
                cout << "  Number Not Found" << endl;
            }
        } else {
            cout << "  Invalid Command!" << endl;
        }
    }

    // Function to delete a contact by name or phone number
    void DeleteContactBySearch() {
        Node* temp = head;
        cout << "  Press 1 to Search By Name" << endl;
        cout << "  Press 2 to Search By Number" << endl;
        int command;
        cout << "  Enter the Command: ";
        cin >> command;

        if (command == 1) {
            bool Dcheck = false;
            cout << "  Enter the Name to Delete: ";
            cin >> x;  // Get the name of the contact to delete
            while (temp != NULL) {  // Traverse the list
                if (temp->name == x) {  // Check if name matches
                    Dcheck = true;
                    break;
                }
                temp = temp->next;
            }
            if (Dcheck) {
                cout << "  Contact Deleted Successfully" << endl;
                // Remove from Hash Map
                for (long long int num : temp->phone_numbers) {
                    contactMap.erase(num);  // Remove from hash map
                }

                // Remove from Linked List
                if (temp == head) {
                    head = temp->next;  // If head, move head pointer
                    if (head) head->prev = NULL;
                } else {
                    temp->prev->next = temp->next;  // Update previous node's next pointer
                    if (temp->next) temp->next->prev = temp->prev;  // Update next node's prev pointer
                }

                // Delete node
                delete temp;
            } else {
                cout << "  Contact Not Found" << endl;
            }
        } else if (command == 2) {
            cout << "  Enter the Number to Delete: ";
            cin >> y;  // Get the phone number to delete
            auto it = contactMap.find(y);  // Search using hash map
            if (it != contactMap.end()) {  // If found, delete it
                Node* temp = head;
                while (temp != NULL) {
                    if (temp->phone_numbers.size() > 0) {
                        for (size_t i = 0; i < temp->phone_numbers.size(); i++) {
                            if (temp->phone_numbers[i] == y) {
                                // Remove from Hash Map
                                contactMap.erase(y);
                                temp->phone_numbers.erase(temp->phone_numbers.begin() + i);  // Remove phone number
                                cout << "  Contact Deleted Successfully" << endl;
                                break;
                            }
                        }
                    }
                    temp = temp->next;
                }
            } else {
                cout << "  Number Not Found" << endl;
            }
        }

        saveContactsToFile();  // Save updated contacts to file
    }

    // Function to call a contact
    void CallContact() {
        cout << "  Enter the Name of the Contact you want to call: ";
        cin >> x;  // Get the contact's name
        Node* temp = head;
        bool found = false;

        while (temp != NULL) {  // Traverse the list
            if (temp->name == x) {  // If name matches
                found = true;
                cout << "  Choose the Phone Number to Call: \n";
                for (size_t i = 0; i < temp->phone_numbers.size(); i++) {
                    cout << "  " << i + 1 << ". " << temp->phone_numbers[i] << endl;  // Display phone numbers
                }
                int choice;
                cout << "  Enter your choice: ";
                cin >> choice;

                if (choice > 0 && choice <= temp->phone_numbers.size()) {
                    cout << "  Calling " << temp->phone_numbers[choice - 1] << "..." << endl;  // Simulate calling
                } else {
                    cout << "  Invalid choice!" << endl;
                }
                break;
            }
            temp = temp->next;
        }

        if (!found) {
            cout << "  Contact Not Found!" << endl;
        }
    }

    // Function to undo the last action
    void UndoLastAction() {
        if (!contactStack.empty()) {
            Node* lastContact = contactStack.top();  // Get the last added contact
            contactStack.pop();
            cout << "  Undo Last Action: Deleted Contact " << lastContact->name << endl;

            // Remove from Hash Map and Linked List
            for (long long int num : lastContact->phone_numbers) {
                contactMap.erase(num);
            }

            // Delete node
            if (lastContact == head) {
                head = lastContact->next;  // If head, move head pointer
                if (head) head->prev = NULL;
            } else {
                lastContact->prev->next = lastContact->next;  // Update previous node's next pointer
                if (lastContact->next) lastContact->next->prev = lastContact->prev;  // Update next node's prev pointer
            }
            delete lastContact;

            saveContactsToFile();  // Save updated contacts to file
        } else {
            cout << "  No actions to undo" << endl;
        }
    }

    // Function for queue operations (FIFO)
    void QueueOperations() {
        if (!contactQueue.empty()) {
            Node* frontContact = contactQueue.front();  // Get the first added contact
            contactQueue.pop();
            cout << "  First added contact: " << frontContact->name << endl;
        } else {
            cout << "  Queue is empty" << endl;
        }
    }

    // Function to display the menu and handle commands
    void Structure() {
        cout << "                          *****  PhoneBook Directory  *****"             << endl;
        cout << "  1. Add Contact" << endl;
        cout << "  2. Call a Contact" << endl;
        cout << "  3. Delete Contact" << endl;
        cout << "  4. Search Contact" << endl;
        cout << "  5. Display All Contacts" << endl;
        cout << "  6. Undo Last Action" << endl;
        cout << "  7. Queue Operation (FIFO)" << endl;
        cout << "                    ***********"             << endl;

        int Scommand;
        cout << "  Enter the Command: ";
        cin >> Scommand;

        // Handle invalid inputs and prompt for retry
        if (cin.fail()) {
            cin.clear();  // Clear input error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Ignore invalid input
            cout << "  Invalid input! Please try again." << endl;
        }

        // Switch case to handle different commands
        switch (Scommand) {
            case 1: CreateNode(); break;
            case 2: CallContact(); break;
            case 3: DeleteContactBySearch(); break;
            case 4: Search(); break;
            case 5: Display(); break;
            case 6: UndoLastAction(); break;
            case 7: QueueOperations(); break;
            default: cout << "  Invalid Command!" << endl;
        }
    }
};

int main() {
    ContactBook myContactBook;  // Create an object of the ContactBook class

    // Main loop for the contact book system
    while (true) {
        myContactBook.Structure();  // Display the menu and execute commands
    }

    return 0;
}
