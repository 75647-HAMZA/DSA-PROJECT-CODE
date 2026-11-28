#include <iostream>         // cin, cout, endl
#include <string>           // string class, getline
#include <cctype>           // toupper()
#include <iomanip>          // fixed and setprecision (print 1 decimal digit)
#include <cstdlib>          // system() is used to clear the screen
using namespace std;


// ==========================================================================
// MEMBER 1 CODE (StudentList)
// ==========================================================================

/*
 ##############################################################################
 #                                                                            #
 #   MEMBER 1  -  M HAMZA SABOOR  (SAP 75647)                                 #
 #   >>>>>>>>>>>>>>>>>>>>>>>>>>>  WORK STARTS HERE  <<<<<<<<<<<<<<<<<<<<<<<<< #
*/



const int DAYS = 30;        // total number of class days in the semester (fixed)

// ---------------------------------------------------------------------------
// Student: holds all the data of ONE student
// ---------------------------------------------------------------------------
struct Student {
    string name;            // full name of the student
    int sap;                // SAP id (unique for every student)
    string section;         // class section, e.g. BSCS-3-2
    char att[DAYS];         // ARRAY: att[0] = day 1, att[1] = day 2, ...
    // each cell stores 'P' (present), 'A' (absent),
    // 'L' (leave) or '-' (not marked yet)
    double percent;         // attendance percentage (calculated by Member 3)
};

// ---------------------------------------------------------------------------
// Node: one element of the LINKED LIST
// ---------------------------------------------------------------------------
struct Node {
    Student data;           // the student stored in this node
    Node* next;             // pointer to the next node (NULL at the end)
};

// ---------------------------------------------------------------------------
// SapNode: one element of the BST (Binary Search Tree) ordered by SAP id
// It does not copy the student, it only points to the linked list node.
// ---------------------------------------------------------------------------
struct SapNode {
    Node* stu;              // pointer to the student's linked list node
    SapNode* left;          // left child  (smaller SAP ids)
    SapNode* right;         // right child (bigger SAP ids)
};

// ---------------------------------------------------------------------------
// StudentList: the class that manages the linked list and the BST
// ---------------------------------------------------------------------------
class StudentList {
public:
    Node* head;             // first node of the linked list
    SapNode* root;          // root of the SAP BST
    int count;              // total number of students

    StudentList();                                  // constructor
    SapNode* insertBST(SapNode* r, Node* n);        // insert a student in the BST
    Node* searchBST(SapNode* r, int sap);           // search a student in the BST
    void addStudent();                              // function 1
    void searchStudent();                           // function 2
    void sortStudents();                            // function 7 (extra)
};

// Constructor: starts with an empty list and an empty tree
StudentList::StudentList() {
    head = NULL;
    root = NULL;
    count = 0;
}

// ---------------------------------------------------------------------------
// insertBST: inserts a student into the BST using recursion.
// Rule: smaller SAP goes to the left, bigger SAP goes to the right.
// ---------------------------------------------------------------------------
SapNode* StudentList::insertBST(SapNode* r, Node* n) {
    if (r == NULL) {                        // empty place found, create a new tree node
        SapNode* t = new SapNode;
        t->stu = n;                         // point to the student's list node
        t->left = NULL;
        t->right = NULL;
        return t;
    }
    if (n->data.sap < r->stu->data.sap)    // smaller SAP -> go to the left subtree
        r->left = insertBST(r->left, n);
    else                                    // bigger SAP  -> go to the right subtree
        r->right = insertBST(r->right, n);
    return r;                               // return the (unchanged) root of this subtree
}

// ---------------------------------------------------------------------------
// searchBST: searches a student by SAP id in the BST using recursion.
// Returns the student's list node, or NULL if the SAP id does not exist.
// Average time: O(log n)
// ---------------------------------------------------------------------------
Node* StudentList::searchBST(SapNode* r, int sap) {
    if (r == NULL)                          // reached the end, SAP id not found
        return NULL;
    if (sap == r->stu->data.sap)            // match found
        return r->stu;
    if (sap < r->stu->data.sap)             // search id is smaller -> go left
        return searchBST(r->left, sap);
    return searchBST(r->right, sap);        // search id is bigger  -> go right
}

// ---------------------------------------------------------------------------
// FUNCTION 1: Add Student
// Takes name, SAP id and section, then adds the student to the end of the
// linked list and also inserts the SAP id in the BST.
// ---------------------------------------------------------------------------
void StudentList::addStudent() {
    Node* n = new Node;                     // create a new list node dynamically

    cout << "Enter name: ";
    cin.ignore();                           // remove the leftover newline from the menu input
    getline(cin, n->data.name);             // getline allows spaces in the name
    cout << "Enter SAP id: ";
    cin >> n->data.sap;

    // Every SAP id must be unique, so check the BST first
    if (searchBST(root, n->data.sap) != NULL) {
        cout << "This SAP id already exists!" << endl;
        delete n;                           // free the memory of the unused node
        return;
    }
    cout << "Enter section: ";
    cin >> n->data.section;

    for (int i = 0; i < DAYS; i++)          // a new student has no attendance marked yet
        n->data.att[i] = '-';
    n->data.percent = 0;
    n->next = NULL;                         // this will be the last node

    // Add the node at the END of the linked list
    if (head == NULL)                       // list is empty, new node becomes the head
        head = n;
    else {
        Node* temp = head;
        while (temp->next != NULL)          // move to the last node
            temp = temp->next;
        temp->next = n;                     // attach the new node after it
    }
    root = insertBST(root, n);              // also add the student in the BST
    count++;                                // one more student
    cout << "Student added successfully." << endl;
}

// ---------------------------------------------------------------------------
// FUNCTION 2: Search Student
// Option 1 searches by SAP id using the BST (fast).
// Option 2 searches by name by walking through the linked list.
// ---------------------------------------------------------------------------
void StudentList::searchStudent() {
    int choice;
    cout << "1. Search by SAP id\n2. Search by name\nChoice: ";
    cin >> choice;

    if (choice == 1) {                      // ---- search by SAP id (BST) ----
        int sap;
        cout << "Enter SAP id: ";
        cin >> sap;
        Node* n = searchBST(root, sap);
        if (n == NULL)
            cout << "Student not found." << endl;
        else
            cout << n->data.name << " | " << n->data.sap << " | " << n->data.section << endl;
    }
    else {                                // ---- search by name (linked list) ----
        string name;
        cout << "Enter full name: ";
        cin.ignore();                       // remove leftover newline
        getline(cin, name);
        Node* temp = head;                  // start from the first student
        bool found = false;
        while (temp != NULL) {              // visit every node one by one
            if (temp->data.name == name) {
                cout << temp->data.name << " | " << temp->data.sap << " | " << temp->data.section << endl;
                found = true;
            }
            temp = temp->next;              // move to the next student
        }
        if (!found)
            cout << "Student not found." << endl;
    }
}

// ---------------------------------------------------------------------------
// FUNCTION 7: Sort Students (extra function)
// Copies the students into an array, sorts the array with bubble sort and
// prints it. The original linked list and BST are NOT changed, so the SAP
// search keeps working correctly.
// ---------------------------------------------------------------------------
void StudentList::sortStudents() {
    if (count == 0) {
        cout << "No students added yet." << endl;
        return;
    }
    int choice;
    cout << "1. Sort by name\n2. Sort by SAP id\nChoice: ";
    cin >> choice;

    Student* arr = new Student[count];      // temporary array of the same size as the list
    Node* temp = head;
    for (int i = 0; i < count; i++) {       // copy every student from the list to the array
        arr[i] = temp->data;
        temp = temp->next;
    }

    // Bubble sort: compare neighbours and swap them if they are in wrong order
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            bool swapNeeded;
            if (choice == 1)
                swapNeeded = arr[j].name > arr[j + 1].name;   // alphabetical order
            else
                swapNeeded = arr[j].sap > arr[j + 1].sap;     // ascending SAP order
            if (swapNeeded) {
                Student t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
        }
    }

    for (int i = 0; i < count; i++)         // print the sorted students
        cout << i + 1 << ". " << arr[i].name << " | " << arr[i].sap << " | " << arr[i].section << endl;
    delete[] arr;                           // free the temporary array
}

/*
 ##############################################################################
 #   MEMBER 1  -  WORK ENDS HERE                                              #
 ##############################################################################
*/

// ==========================================================================
// MEMBER 2 CODE (Attendance)
// ==========================================================================

/*
 ##############################################################################
 #                                                                            #
 #   MEMBER 2  -  AHMAD HASSAN  (SAP 75637)                                   #
 #   >>>>>>>>>>>>>>>>>>>>>>>>>>>  WORK STARTS HERE  <<<<<<<<<<<<<<<<<<<<<<<<< #
 #                                                                            #
 #   File      : Attendance.h                                                 #
 #   Functions : 3. Mark Attendance (present / absent / leave)                #
 #               4. View Attendance                                           #
 #               8. Submit Leave Request  } Leave Request                     #
 #               9. Process Leave Requests} (extra function)                  #
 #   Data structures used by this member:                                     #
 #               - Array : att[] of every student (direct access to any day)  #
 #               - Stack : keeps the most recent attendance on top            #
 #               - Queue : leave requests are served first come, first served #
 #                                                                            #
 ##############################################################################
*/



// ===========================================================================
//                                   STACK
// Every time attendance is marked, a Record is pushed on the stack.
// The top of the stack is therefore the MOST RECENT attendance (LIFO).
// ===========================================================================
struct Record {
    int sap;                // SAP id of the student
    int day;                // day number that was marked
    char status;            // 'P', 'A' or 'L'
};

class Stack {
    Record arr[500];        // array that stores the stack elements
    int top;                // index of the top element (-1 means empty)
public:
    Stack() { top = -1; }                       // constructor: stack starts empty
    bool isEmpty() { return top == -1; }        // true if there is no element
    void push(Record r) {                       // put a record on the top
        if (top < 499)                          // do nothing if the stack is full
            arr[++top] = r;
    }
    Record pop() { return arr[top--]; }         // remove and return the top record

    // Shows the last 5 entries of one student.
    // Records are popped (newest first) into a temporary stack and then
    // pushed back, so the original stack stays unchanged.
    void showRecent(int sap) {
        Stack temp;                             // temporary stack to keep popped records
        int shown = 0;
        while (!isEmpty() && shown < 5) {
            Record r = pop();                   // take the newest record
            temp.push(r);                       // save it so we can restore it later
            if (r.sap == sap) {                 // print only this student's records
                cout << "  Day " << r.day << " -> " << r.status << endl;
                shown++;
            }
        }
        if (shown == 0)
            cout << "  No record yet." << endl;
        while (!temp.isEmpty())                 // restore all popped records in original order
            push(temp.pop());
    }
};

// ===========================================================================
//                                   QUEUE
// Leave requests are added at the rear and processed from the front,
// so the request that came first is processed first (FIFO).
// ===========================================================================
struct LeaveRequest {
    int sap;                // student who wants the leave
    int day;                // day for which leave is requested
    string reason;          // reason written by the student
};

class Queue {
    LeaveRequest arr[50];   // circular array that stores the requests
    int front, rear, size;  // front index, rear index and number of requests
public:
    Queue() { front = 0; rear = -1; size = 0; }     // constructor: queue starts empty
    bool isEmpty() { return size == 0; }
    bool isFull() { return size == 50; }
    void enqueue(LeaveRequest r) {                  // add a request at the rear
        rear = (rear + 1) % 50;                     // % 50 makes the array circular
        arr[rear] = r;
        size++;
    }
    LeaveRequest dequeue() {                        // remove a request from the front
        LeaveRequest r = arr[front];
        front = (front + 1) % 50;
        size--;
        return r;
    }
    int getSize() { return size; }                  // number of pending requests
};

// ---------------------------------------------------------------------------
// FUNCTION 3: Mark Attendance
// Marks one day of one student as present, absent or leave.
// The status is stored in the student's array and also pushed on the stack.
// ---------------------------------------------------------------------------
void markAttendance(StudentList& list, Stack& st) {
    int sap, day;
    char status;

    cout << "Enter SAP id: ";
    cin >> sap;
    Node* n = list.searchBST(list.root, sap);       // find the student using Member 1's BST
    if (n == NULL) {
        cout << "Student not found." << endl;
        return;
    }
    cout << "Enter day (1-" << DAYS << "): ";
    cin >> day;
    if (day < 1 || day > DAYS) {                    // day must be inside the semester
        cout << "Invalid day." << endl;
        return;
    }
    cout << "Status (P = present, A = absent, L = leave): ";
    cin >> status;
    status = toupper(status);                       // accept both small and capital letters
    if (status != 'P' && status != 'A' && status != 'L') {
        cout << "Invalid status." << endl;
        return;
    }

    n->data.att[day - 1] = status;                  // ARRAY: day 1 is stored at index 0 (O(1) access)

    Record r;                                       // create a record for the stack
    r.sap = sap;
    r.day = day;
    r.status = status;
    st.push(r);                                     // STACK: push the new record
    cout << "Attendance marked." << endl;
}

// ---------------------------------------------------------------------------
// FUNCTION 4: View Attendance
// Prints the whole attendance of a student from the array, then prints the
// most recent entries using the stack.
// ---------------------------------------------------------------------------
void viewAttendance(StudentList& list, Stack& st) {
    int sap;
    cout << "Enter SAP id: ";
    cin >> sap;
    Node* n = list.searchBST(list.root, sap);
    if (n == NULL) {
        cout << "Student not found." << endl;
        return;
    }
    cout << "Name: " << n->data.name << endl;
    for (int i = 0; i < DAYS; i++) {                // print all 30 days from the array
        cout << "D" << i + 1 << ":" << n->data.att[i] << "  ";
        if ((i + 1) % 10 == 0)                      // 10 days per line
            cout << endl;
    }
    cout << "Most recent entries (from stack):" << endl;
    st.showRecent(sap);                             // latest 5 entries using the stack
}

// ---------------------------------------------------------------------------
// FUNCTION 8: Submit Leave Request (Leave Request - part 1)
// Takes the request from the student and ENQUEUES it.
// ---------------------------------------------------------------------------
void submitLeave(StudentList& list, Queue& q) {
    LeaveRequest r;
    cout << "Enter SAP id: ";
    cin >> r.sap;
    if (list.searchBST(list.root, r.sap) == NULL) { // only registered students can apply
        cout << "Student not found." << endl;
        return;
    }
    cout << "Enter leave day (1-" << DAYS << "): ";
    cin >> r.day;
    if (r.day < 1 || r.day > DAYS) {
        cout << "Invalid day." << endl;
        return;
    }
    cout << "Enter reason: ";
    cin.ignore();                                   // remove leftover newline
    getline(cin, r.reason);                         // reason can contain spaces
    if (q.isFull()) {
        cout << "Queue is full." << endl;
        return;
    }
    q.enqueue(r);                                   // QUEUE: add the request at the rear
    cout << "Leave request submitted. Pending: " << q.getSize() << endl;
}

// ---------------------------------------------------------------------------
// FUNCTION 9: Process Leave Requests (Leave Request - part 2)
// DEQUEUES every request (oldest first) and marks that day as leave 'L'.
// ---------------------------------------------------------------------------
void processLeave(StudentList& list, Queue& q, Stack& st) {
    if (q.isEmpty()) {
        cout << "No pending leave requests." << endl;
        return;
    }
    while (!q.isEmpty()) {                          // repeat until all requests are done
        LeaveRequest r = q.dequeue();               // QUEUE: take the oldest request
        Node* n = list.searchBST(list.root, r.sap);
        n->data.att[r.day - 1] = 'L';               // mark the day as leave in the array
        Record rec;                                 // also push it on the stack
        rec.sap = r.sap;
        rec.day = r.day;
        rec.status = 'L';
        st.push(rec);
        cout << "Leave approved: " << n->data.name << ", day " << r.day << " (" << r.reason << ")" << endl;
    }
}

/*
 ##############################################################################
 #   MEMBER 2  -  WORK ENDS HERE                                              #
 ##############################################################################
*/

// ==========================================================================
// MEMBER 3 CODE (Analytics)
// ==========================================================================

/*
 ##############################################################################
 #                                                                            #
 #   MEMBER 3  -  ZIA UR REHMAN  (SAP 74841)                                  #
 #   >>>>>>>>>>>>>>>>>>>>>>>>>>>  WORK STARTS HERE  <<<<<<<<<<<<<<<<<<<<<<<<< #
 #                                                                            #
 #   File      : Analytics.h                                                  #
 #   Functions : 5.  Attendance Percentage                                    #
 #               6.  Show Low Attendance Students (below 75%)                 #
 #               10. Attendance Ranking (extra function)                      #
 #   Data structure used by this member:                                      #
 #               - BST (Tree) ordered by attendance percentage                #
 #                 in-order traversal  -> lowest percentage first             #
 #                 reverse in-order    -> highest percentage first            #
 #                                                                            #
 ##############################################################################
*/



// ---------------------------------------------------------------------------
// countStatus: counts how many days of a student have the given status
// ('P', 'A', 'L' or '-').  Uses the attendance array of the student.
// ---------------------------------------------------------------------------
int countStatus(Student& s, char status) {
    int c = 0;
    for (int i = 0; i < DAYS; i++)
        if (s.att[i] == status)
            c++;
    return c;
}

// ---------------------------------------------------------------------------
// calcPercent: calculates the attendance percentage of one student.
// Formula: (present days + leave days) / marked days * 100
// Approved leave is not counted against the student.
// ---------------------------------------------------------------------------
double calcPercent(Student& s) {
    int marked = DAYS - countStatus(s, '-');        // days that have been marked so far
    if (marked == 0)                                // avoid division by zero
        return 0;
    int attended = countStatus(s, 'P') + countStatus(s, 'L');
    return attended * 100.0 / marked;               // 100.0 makes the result a decimal number
}

// ---------------------------------------------------------------------------
// PctNode: one node of the BST that is ordered by attendance percentage.
// It points to the student's list node, no data is copied.
// ---------------------------------------------------------------------------
struct PctNode {
    Node* stu;              // pointer to the student
    PctNode* left;          // students with lower percentage
    PctNode* right;         // students with equal or higher percentage
};

// ---------------------------------------------------------------------------
// insertPct: inserts a student in the percentage BST using recursion.
// Lower percentage goes left, equal or higher percentage goes right.
// ---------------------------------------------------------------------------
PctNode* insertPct(PctNode* r, Node* n) {
    if (r == NULL) {                                // empty place found, create a node
        PctNode* t = new PctNode;
        t->stu = n;
        t->left = NULL;
        t->right = NULL;
        return t;
    }
    if (n->data.percent < r->stu->data.percent)
        r->left = insertPct(r->left, n);
    else
        r->right = insertPct(r->right, n);
    return r;
}

// ---------------------------------------------------------------------------
// showLowTree: in-order traversal (left, node, right) visits the students from
// the lowest to the highest percentage. Only students below 75% are printed.
// Once a student is 75% or more, everything on his right is also 75% or more,
// so the traversal stops there.
// ---------------------------------------------------------------------------
void showLowTree(PctNode* r, int& no) {
    if (r == NULL)
        return;
    showLowTree(r->left, no);                       // first visit the lower percentages
    if (r->stu->data.percent < 75) {                // below the limit -> low attendance
        no++;
        cout << no << ". " << r->stu->data.name << " | " << r->stu->data.sap
            << " | " << fixed << setprecision(1) << r->stu->data.percent << "%" << endl;
        showLowTree(r->right, no);                  // continue with the higher percentages
    }
}

// ---------------------------------------------------------------------------
// showRankTree: reverse in-order traversal (right, node, left) visits the
// students from the HIGHEST to the lowest percentage = ranking list.
// ---------------------------------------------------------------------------
void showRankTree(PctNode* r, int& no) {
    if (r == NULL)
        return;
    showRankTree(r->right, no);                     // first visit the highest percentages
    no++;                                           // rank number
    cout << no << ". " << r->stu->data.name << " | " << r->stu->data.sap
        << " | " << fixed << setprecision(1) << r->stu->data.percent << "%" << endl;
    showRankTree(r->left, no);                      // then the lower percentages
}

// ---------------------------------------------------------------------------
// buildPctTree: creates a fresh percentage BST from the student list.
// It is rebuilt every time because percentages change when attendance changes.
// Students whose attendance is not marked at all are skipped.
// ---------------------------------------------------------------------------
PctNode* buildPctTree(StudentList& list) {
    PctNode* root = NULL;
    Node* temp = list.head;                         // start from the first student
    while (temp != NULL) {
        temp->data.percent = calcPercent(temp->data);           // update the percentage
        if (countStatus(temp->data, '-') != DAYS)               // skip if nothing is marked
            root = insertPct(root, temp);
        temp = temp->next;                          // next student
    }
    return root;
}

// ---------------------------------------------------------------------------
// FUNCTION 5: Attendance Percentage
// Shows present, absent and leave counts and the percentage of one student.
// ---------------------------------------------------------------------------
void attendancePercentage(StudentList& list) {
    int sap;
    cout << "Enter SAP id: ";
    cin >> sap;
    Node* n = list.searchBST(list.root, sap);       // find the student using Member 1's BST
    if (n == NULL) {
        cout << "Student not found." << endl;
        return;
    }
    n->data.percent = calcPercent(n->data);         // calculate and store the percentage
    cout << "Name    : " << n->data.name << endl;
    cout << "Present : " << countStatus(n->data, 'P') << endl;
    cout << "Absent  : " << countStatus(n->data, 'A') << endl;
    cout << "Leave   : " << countStatus(n->data, 'L') << endl;
    cout << "Percent : " << fixed << setprecision(1) << n->data.percent << "%" << endl;
}

// ---------------------------------------------------------------------------
// FUNCTION 6: Show Low Attendance Students (below 75%)
// Builds the percentage BST and prints all students below 75%.
// ---------------------------------------------------------------------------
void lowAttendance(StudentList& list) {
    PctNode* root = buildPctTree(list);
    int no = 0;                                     // counts the printed students
    showLowTree(root, no);
    if (no == 0)
        cout << "No student is below 75%." << endl;
}

// ---------------------------------------------------------------------------
// FUNCTION 10: Attendance Ranking (extra function)
// Builds the percentage BST and prints students from highest to lowest.
// ---------------------------------------------------------------------------
void attendanceRanking(StudentList& list) {
    PctNode* root = buildPctTree(list);
    int no = 0;                                     // rank counter
    showRankTree(root, no);
    if (no == 0)
        cout << "No attendance marked yet." << endl;
}

/*
 ##############################################################################
 #   MEMBER 3  -  WORK ENDS HERE                                              #
 ##############################################################################
*/

// ==========================================================================
// TEAMWORK CODE (menu, clear screen, exit)
// ==========================================================================

// ===========================================================================
// TEAMWORK - Default function 1: Show option menu
// ===========================================================================
void showMenu() {
    cout << "-------------------------------------------------------------" << endl;
    cout << "          STUDENT ATTENDANCE MANAGEMENT SYSTEM" << endl;
    cout << "=============================================================" << endl;
    cout << " 1. Add Student                 8.  Submit Leave Request" << endl;
    cout << " 2. Search Student              9.  Process Leave Requests" << endl;
    cout << " 3. Mark Attendance             10. Attendance Ranking" << endl;
    cout << " 4. View Attendance             11. Menu" << endl;
    cout << " 5. Attendance Percentage       12. Clear Screen" << endl;
    cout << " 6. Low Attendance (<75%)       13. Exit" << endl;
    cout << " 7. Sort Students" << endl;
    cout << "-------------------------------------------------------------" << endl;
}

// ===========================================================================
// TEAMWORK - Default function 2: Clear screen
// "cls" works on Windows, "clear" works on Linux and Mac
// ===========================================================================
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int main() {
    StudentList list;           // Member 1: linked list + BST of all students
    Stack st;                   // Member 2: stack of recent attendance
    Queue q;                    // Member 2: queue of leave requests
    int option;                 // option chosen by the user

    showMenu();                 // show the menu once at the start
    while (true) {              // keep running until the user chooses Exit
        cout << "\nEnter Your Option: ";
        cin >> option;
        if (cin.fail()) {       // the user typed letters instead of a number
            cin.clear();                // reset the error state of cin
            cin.ignore(1000, '\n');     // throw away the wrong input
            option = 0;                 // 0 leads to "Invalid option"
        }

        switch (option) {
            // ---------------- Member 1 functions ----------------
        case 1:  list.addStudent();               break;    // Add Student
        case 2:  list.searchStudent();            break;    // Search Student
            // ---------------- Member 2 functions ----------------
        case 3:  markAttendance(list, st);        break;    // Mark Attendance
        case 4:  viewAttendance(list, st);        break;    // View Attendance
            // ---------------- Member 3 functions ----------------
        case 5:  attendancePercentage(list);      break;    // Attendance Percentage
        case 6:  lowAttendance(list);             break;    // Low Attendance Students
            // ---------------- Extra functions -------------------
        case 7:  list.sortStudents();             break;    // Member 1: Sort Students
        case 8:  submitLeave(list, q);            break;    // Member 2: Leave Request (submit)
        case 9:  processLeave(list, q, st);       break;    // Member 2: Leave Request (process)
        case 10: attendanceRanking(list);         break;    // Member 3: Attendance Ranking
            // ---------------- Default functions (teamwork) ------
        case 11: showMenu();                      break;    // show menu
        case 12: clearScreen(); showMenu();       break;    // clear screen
        case 13: cout << "Goodbye!" << endl;      return 0; // exit program
        default: cout << "Invalid option." << endl;
        }
    }
}
