#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// ==================== Student Record ====================
struct Student {
    string id;
    string name;
    string department;
    int year;
    double gpa;
};

// ==================== Doubly Linked List Node ====================
struct Node {
    Student data;
    Node* next;
    Node* prev;
    Node(const Student& s) : data(s), next(nullptr), prev(nullptr) {}
};

// ==================== Doubly Linked List Class ====================
class StudentList {
private:
    Node* head;
    Node* tail;
    int count;

    // Check if an ID already exists in the list
    bool idExists(const string& id) const {
        Node* cur = head;
        while (cur) {
            if (cur->data.id == id) return true;
            cur = cur->next;
        }
        return false;
    }

    // Helper to read a full student record from user input
    Student readStudent() {
        Student s;
        cout << "Enter Student ID   : ";
        cin >> s.id;
        cin.ignore();
        cout << "Enter Full Name    : ";
        getline(cin, s.name);
        cout << "Enter Department   : ";
        getline(cin, s.department);
        cout << "Enter Year of Study: ";
        cin >> s.year;
        cout << "Enter GPA          : ";
        cin >> s.gpa;
        return s;
    }

    // Helper to display a single student row
    void displayOne(const Student& s) const {
        cout << left << setw(10) << s.id
            << setw(25) << s.name
            << setw(20) << s.department
            << setw(8) << s.year
            << fixed << setprecision(2) << s.gpa << "\n";
    }

public:
    StudentList() : head(nullptr), tail(nullptr), count(0) {}

    // Release all dynamically allocated nodes
    ~StudentList() {
        Node* cur = head;
        while (cur) {
            Node* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
    }

    // ---------- 1. Add at beginning ----------
    void addAtBeginning() {
        Student s = readStudent();
        if (idExists(s.id)) {
            cout << "ERROR: Student ID '" << s.id << "' already exists.\n";
            return;
        }
        Node* newNode = new Node(s);
        if (!head) {                 // empty list
            head = tail = newNode;
        }
        else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        count++;
        cout << "Student added at beginning.\n";
    }

    // ---------- 2. Add at end ----------
    void addAtEnd() {
        Student s = readStudent();
        if (idExists(s.id)) {
            cout << "ERROR: Student ID '" << s.id << "' already exists.\n";
            return;
        }
        Node* newNode = new Node(s);
        if (!tail) {                 // empty list
            head = tail = newNode;
        }
        else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        count++;
        cout << "Student added at end.\n";
    }

    // ---------- 3. Insert at a specified position (1-based) ----------
    void insertAtPosition() {
        if (count == 0) {
            cout << "List is empty. Adding as first element.\n";
            addAtEnd();
            return;
        }
        int pos;
        cout << "Enter position (1 to " << count + 1 << "): ";
        cin >> pos;
        if (pos < 1 || pos > count + 1) {
            cout << "ERROR: Invalid position.\n";
            return;
        }
        Student s = readStudent();
        if (idExists(s.id)) {
            cout << "ERROR: Student ID '" << s.id << "' already exists.\n";
            return;
        }
        Node* newNode = new Node(s);

        if (pos == 1) {              // insert at head
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        else if (pos == count + 1) { // insert at tail
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        else {                     // insert in the middle
            Node* cur = head;
            for (int i = 1; i < pos - 1; i++) cur = cur->next;
            newNode->next = cur->next;
            newNode->prev = cur;
            cur->next->prev = newNode;
            cur->next = newNode;
        }
        count++;
        cout << "Student inserted at position " << pos << ".\n";
    }

    // ---------- 4. Display head -> tail ----------
    void displayForward() const {
        if (!head) { cout << "List is empty.\n"; return; }
        cout << "\n--- Students (Head -> Tail) ---\n";
        cout << left << setw(10) << "ID" << setw(25) << "Name"
            << setw(20) << "Department" << setw(8) << "Year" << "GPA\n";
        cout << string(65, '-') << "\n";
        Node* cur = head;
        while (cur) { displayOne(cur->data); cur = cur->next; }
        cout << "Total: " << count << " student(s).\n";
    }

    // ---------- 5. Display tail -> head ----------
    void displayBackward() const {
        if (!tail) { cout << "List is empty.\n"; return; }
        cout << "\n--- Students (Tail -> Head) ---\n";
        cout << left << setw(10) << "ID" << setw(25) << "Name"
            << setw(20) << "Department" << setw(8) << "Year" << "GPA\n";
        cout << string(65, '-') << "\n";
        Node* cur = tail;
        while (cur) { displayOne(cur->data); cur = cur->prev; }
        cout << "Total: " << count << " student(s).\n";
    }

    // ---------- 6. Search by ID ----------
    Node* searchByID(const string& id) const {
        Node* cur = head;
        while (cur) {
            if (cur->data.id == id) return cur;
            cur = cur->next;
        }
        return nullptr;
    }

    void searchStudent() const {
        if (!head) { cout << "List is empty.\n"; return; }
        string id;
        cout << "Enter Student ID to search: ";
        cin >> id;
        Node* found = searchByID(id);
        if (!found) {
            cout << "Student with ID '" << id << "' not found.\n";
            return;
        }
        cout << "\n--- Student Found ---\n";
        cout << left << setw(10) << "ID" << setw(25) << "Name"
            << setw(20) << "Department" << setw(8) << "Year" << "GPA\n";
        cout << string(65, '-') << "\n";
        displayOne(found->data);
    }

    // ---------- 7. Update a student's information ----------
    void updateStudent() {
        if (!head) { cout << "List is empty.\n"; return; }
        string id;
        cout << "Enter Student ID to update: ";
        cin >> id;
        Node* target = searchByID(id);
        if (!target) {
            cout << "ERROR: Student ID '" << id << "' not found.\n";
            return;
        }
        cout << "Current record:\n";
        displayOne(target->data);

        cout << "\nWhat would you like to update?\n"
            << "1. Full Name\n2. Department\n3. Year\n4. GPA\n5. All fields\n"
            << "Choice: ";
        int choice; cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            cout << "New name: "; getline(cin, target->data.name); break;
        case 2:
            cout << "New department: "; getline(cin, target->data.department); break;
        case 3:
            cout << "New year: "; cin >> target->data.year; break;
        case 4:
            cout << "New GPA: "; cin >> target->data.gpa; break;
        case 5:
            cout << "New name: "; getline(cin, target->data.name);
            cout << "New department: "; getline(cin, target->data.department);
            cout << "New year: "; cin >> target->data.year;
            cout << "New GPA: "; cin >> target->data.gpa;
            break;
        default:
            cout << "Invalid choice. No update performed.\n";
            return;
        }
        cout << "Student record updated successfully.\n";
    }

    // ---------- 8. Delete by ID ----------
    bool deleteStudent(const string& id) {
        Node* target = searchByID(id);
        if (!target) {
            cout << "ERROR: Student ID '" << id << "' not found.\n";
            return false;
        }
        // Only node
        if (target == head && target == tail) {
            head = tail = nullptr;
        }
        // First node
        else if (target == head) {
            head = head->next;
            head->prev = nullptr;
        }
        // Last node
        else if (target == tail) {
            tail = tail->prev;
            tail->next = nullptr;
        }
        // Middle node
        else {
            target->prev->next = target->next;
            target->next->prev = target->prev;
        }
        delete target;
        count--;
        cout << "Student with ID '" << id << "' deleted.\n";
        return true;
    }

    void deleteStudentMenu() {
        if (!head) { cout << "List is empty.\n"; return; }
        string id;
        cout << "Enter Student ID to delete: ";
        cin >> id;
        deleteStudent(id);
    }

    // ---------- 9. Count ----------
    int getCount() const { return count; }

    // ---------- 10. Duplicate check is enforced in every add/insert ----------

    // Utility used later by Stage 2/3 integration
    bool exists(const string& id) const { return idExists(id); }
    const Student* getStudent(const string& id) const {
        Node* n = searchByID(id);
        return n ? &n->data : nullptr;
    }
};

// ==================== Stage 1 Menu ====================
void studentRecordMenu(StudentList& list) {
    int choice;
    do {
        cout << "\n===== STUDENT RECORD MANAGEMENT =====\n"
            << " 1. Add student at beginning\n"
            << " 2. Add student at end\n"
            << " 3. Insert student at position\n"
            << " 4. Display head -> tail\n"
            << " 5. Display tail -> head\n"
            << " 6. Search by ID\n"
            << " 7. Update student\n"
            << " 8. Delete by ID\n"
            << " 9. Count students\n"
            << " 0. Back to main menu\n"
            << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: list.addAtBeginning(); break;
        case 2: list.addAtEnd();       break;
        case 3: list.insertAtPosition(); break;
        case 4: list.displayForward();  break;
        case 5: list.displayBackward(); break;
        case 6: list.searchStudent();   break;
        case 7: list.updateStudent();   break;
        case 8: list.deleteStudentMenu(); break;
        case 9: cout << "Total students: " << list.getCount() << "\n"; break;
        case 0: break;
        default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

// ==================== Main Menu (Stage 1 only) ====================
int main() {
    StudentList list;
    int choice;
    do {
        cout << "\nSTUDENT MANAGEMENT SYSTEM\n"
            << "=====================================\n"
            << "1. Student Record Management\n"
            << "5. Display All Student Records\n"
            << "6. System Statistics\n"
            << "0. Exit\n"
            << "=====================================\n"
            << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1: studentRecordMenu(list); break;
        case 5: list.displayForward();   break;
        case 6:
            cout << "\n--- System Statistics ---\n"
                << "Number of students: " << list.getCount() << "\n";
            break;
        case 0: cout << "Exiting...\n"; break;
        default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    return 0;
}