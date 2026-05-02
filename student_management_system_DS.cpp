#include <iostream>
#include <string>
using namespace std;

/* ---------- Linked List ---------- */
struct Student {
    int id;
    string name;
    float marks;
    Student* next;
};

Student* head = NULL;

/* ---------- Stack ---------- */
struct StackNode {
    int id;
    StackNode* next;
};
StackNode* top = NULL;

/* ---------- Queue ---------- */
struct QueueNode {
    int id;
    QueueNode* next;
};
QueueNode* front = NULL;
QueueNode* rear = NULL;

/* ---------- Function Prototypes ---------- */
void addStudent();
void deleteStudent();
void displayStudents();
void pushStack(int id);
void popStack();
void enqueue(int id);
void dequeue();
void displayStack();
void displayQueue();

int main() {
    int choice;

    do {
        cout << "\n===== Student Management System =====\n";
        cout << "1. Add Student (Linked List)\n";
        cout << "2. Delete Student (Linked List)\n";
        cout << "3. Display Students (Linked List)\n";
        cout << "4. Undo Last Add (Stack)\n";
        cout << "5. Serve Student (Queue)\n";
        cout << "6. Display Stack\n";
        cout << "7. Display Queue\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";

        while (!(cin >> choice)) {
            cout << "Invalid choice! Enter number: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        switch(choice) {
            case 1: addStudent(); break;
            case 2: deleteStudent(); break;
            case 3: displayStudents(); break;
            case 4: popStack(); break;
            case 5: dequeue(); break;
            case 6: displayStack(); break;
            case 7: displayQueue(); break;
            case 8: cout << "Exiting program...\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while(choice != 8);

    return 0;
}

/* ---------- Linked List Operations ---------- */
void addStudent() {
    Student* newNode = new Student;

    // ID validation
    cout << "Enter Student ID (numbers only): ";
    while (!(cin >> newNode->id)) {
        cout << "Invalid input! Enter numeric ID: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    cin.ignore(); // clear buffer

    cout << "Enter Student Name: ";
    getline(cin, newNode->name);

    // Marks validation
    cout << "Enter Student Marks: ";
    while (!(cin >> newNode->marks)) {
        cout << "Invalid input! Enter numeric marks: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    newNode->next = head;
    head = newNode;

    pushStack(newNode->id);   // Stack
    enqueue(newNode->id);     // Queue

    cout << "Student added successfully!\n";
}

void deleteStudent() {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    int id;
    cout << "Enter ID to delete: ";
    cin >> id;

    Student* temp = head;
    Student* prev = NULL;

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Student not found!\n";
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    delete temp;
    cout << "Student deleted successfully!\n";
}

void displayStudents() {
    if (head == NULL) {
        cout << "No records found!\n";
        return;
    }

    Student* temp = head;
    cout << "\nID\tName\tMarks\n";
    while (temp != NULL) {
        cout << temp->id << "\t" << temp->name << "\t" << temp->marks << endl;
        temp = temp->next;
    }
}

/* ---------- Stack Operations ---------- */
void pushStack(int id) {
    StackNode* node = new StackNode;
    node->id = id;
    node->next = top;
    top = node;
}

void popStack() {
    if (top == NULL) {
        cout << "Stack is empty! Nothing to undo.\n";
        return;
    }

    int id = top->id;
    StackNode* temp = top;
    top = top->next;
    delete temp;

    cout << "Undo: Student ID " << id << " removed from stack\n";
}

void displayStack() {
    if (top == NULL) {
        cout << "Stack is empty!\n";
        return;
    }

    StackNode* temp = top;
    cout << "Stack (LIFO): ";
    while (temp != NULL) {
        cout << temp->id << " ";
        temp = temp->next;
    }
    cout << endl;
}

/* ---------- Queue Operations ---------- */
void enqueue(int id) {
    QueueNode* node = new QueueNode;
    node->id = id;
    node->next = NULL;

    if (rear == NULL) {
        front = rear = node;
    } else {
        rear->next = node;
        rear = node;
    }
}

void dequeue() {
    if (front == NULL) {
        cout << "Queue is empty!\n";
        return;
    }

    int id = front->id;
    QueueNode* temp = front;
    front = front->next;
    delete temp;

    if (front == NULL)
        rear = NULL;

    cout << "Student ID " << id << " served (removed from queue)\n";
}

void displayQueue() {
    if (front == NULL) {
        cout << "Queue is empty!\n";
        return;
    }

    QueueNode* temp = front;
    cout << "Queue (FIFO): ";
    while (temp != NULL) {
        cout << temp->id << " ";
        temp = temp->next;
    }
    cout << endl;
}
