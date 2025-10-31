#include <iostream>
using namespace std;

// ================================================
//              NODE DEFINITION
// ================================================
class Node {
public:
    int data;
    Node* next;

    Node(int data) {
        this->data = data;
        this->next = NULL;
    }

    // Destructor
    ~Node() {
        int value = this->data;
        if (this->next != NULL) {
            delete next;
            this->next = NULL;
        }
        cout << "Memory freed for node with data " << value << endl;
    }
};

// ================================================
//              INSERTION FUNCTIONS
// ================================================

// Insert at the beginning (head)
void insertAtHead(Node* &head, int d) {
    Node* temp = new Node(d);
    temp->next = head;
    head = temp;
}

// Insert at the end (tail)
void insertAtTail(Node* &tail, int d) {
    Node* temp = new Node(d);
    tail->next = temp;
    tail = temp;
}

// Insert at a specific position (middle)
void insertAtPosition(Node* &head, Node* &tail, int position, int d) {
    // If inserting at start
    if (position == 1) {
        insertAtHead(head, d);
        return;
    }

    Node* temp = head;
    int cnt = 1;

    // Traverse to the node before insertion point
    while (cnt < position - 1 && temp->next != NULL) {
        temp = temp->next;
        cnt++;
    }

    // If inserting at the end
    if (temp->next == NULL) {
        insertAtTail(tail, d);
        return;
    }

    // Insert in the middle
    Node* nodeToInsert = new Node(d);
    nodeToInsert->next = temp->next;
    temp->next = nodeToInsert;
}

// ================================================
//              DELETION FUNCTIONS
// ================================================

// Delete from start (head)
void deleteAtHead(Node* &head) {
    if (head == NULL) {
        cout << "List is empty, nothing to delete!" << endl;
        return;
    }

    Node* temp = head;
    head = head->next;
    temp->next = NULL;
    delete temp;
}

// Delete from end (tail)
void deleteAtTail(Node* &head, Node* &tail) {
    if (head == NULL) {
        cout << "List is empty, nothing to delete!" << endl;
        return;
    }

    // If only one node
    if (head->next == NULL) {
        delete head;
        head = NULL;
        tail = NULL;
        return;
    }

    Node* temp = head;
    while (temp->next->next != NULL) {
        temp = temp->next;
    }

    Node* nodeToDelete = temp->next;
    temp->next = NULL;
    tail = temp;
    delete nodeToDelete;
}

// Delete from a specific position
void deleteAtPosition(Node* &head, Node* &tail, int position) {
    if (head == NULL) {
        cout << "List is empty, nothing to delete!" << endl;
        return;
    }

    // Delete first node
    if (position == 1) {
        deleteAtHead(head);
        return;
    }

    Node* temp = head;
    int cnt = 1;

    // Traverse to node before the one to delete
    while (cnt < position - 1 && temp->next != NULL) {
        temp = temp->next;
        cnt++;
    }

    // If position is invalid
    if (temp->next == NULL) {
        cout << "Invalid position!" << endl;
        return;
    }

    // If deleting last node
    if (temp->next->next == NULL) {
        deleteAtTail(head, tail);
        return;
    }

    // Deleting middle node
    Node* nodeToDelete = temp->next;
    temp->next = nodeToDelete->next;
    nodeToDelete->next = NULL;
    delete nodeToDelete;
}

// ================================================
//              TRAVERSAL / DISPLAY
// ================================================
void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

// ================================================
//              SEARCHING
// ================================================
bool searchNode(Node* head, int key) {
    Node* temp = head;
    while (temp != NULL) {
        if (temp->data == key)
            return true;
        temp = temp->next;
    }
    return false;
}

// ================================================
//                    MAIN
// ================================================
int main() {
    // Initial Node
    Node* node1 = new Node(10);
    Node* head = node1;
    Node* tail = node1;

    // INSERTIONS
    insertAtHead(head, 5);               // At start
    insertAtTail(tail, 20);              // At end
    insertAtPosition(head, tail, 2, 15); // In middle

    cout << "Linked List after insertions: " << endl;
    printList(head);

    // DELETIONS
    deleteAtHead(head);
    cout << "After deleting head:" << endl;
    printList(head);

    deleteAtTail(head, tail);
    cout << "After deleting tail:" << endl;
    printList(head);

    deleteAtPosition(head, tail, 2);
    cout << "After deleting position 2:" << endl;
    printList(head);

    // SEARCHING
    int key = 15;
    if (searchNode(head, key))
        cout << key << " found in the list!" << endl;
    else
        cout << key << " not found in the list!" << endl;

    return 0;
}
