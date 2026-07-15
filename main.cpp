/*
    Custom Data Structures Library
    --------------------------------
    A console-based C++ application implementing core data structures
    from scratch (no STL containers used for the core logic):
        1. Singly Linked List
        2. Stack (array-based)
        3. Queue (array-based, circular)
        4. Binary Search Tree (BST)

    Each structure supports Insert, Delete/Remove, Search/Traverse
    operations, accessible via an interactive menu.

    Author: Poshiya Pinank
*/

#include <iostream>
using namespace std;

// ==================================================================
// 1. SINGLY LINKED LIST
// ==================================================================
class LinkedList {
private:
    struct Node {
        int data;
        Node* next;
        Node(int val) : data(val), next(nullptr) {}
    };
    Node* head;

public:
    LinkedList() : head(nullptr) {}

    ~LinkedList() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void insertAtEnd(int val) {
        Node* newNode = new Node(val);
        if (!head) {
            head = newNode;
            return;
        }
        Node* temp = head;
        while (temp->next) temp = temp->next;
        temp->next = newNode;
        cout << "Inserted " << val << " into Linked List.\n";
    }

    void deleteValue(int val) {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        if (head->data == val) {
            Node* temp = head;
            head = head->next;
            delete temp;
            cout << "Deleted " << val << " from Linked List.\n";
            return;
        }
        Node* curr = head;
        while (curr->next && curr->next->data != val) curr = curr->next;
        if (curr->next) {
            Node* temp = curr->next;
            curr->next = temp->next;
            delete temp;
            cout << "Deleted " << val << " from Linked List.\n";
        } else {
            cout << "Value " << val << " not found.\n";
        }
    }

    bool search(int val) {
        Node* temp = head;
        while (temp) {
            if (temp->data == val) return true;
            temp = temp->next;
        }
        return false;
    }

    void display() {
        if (!head) {
            cout << "Linked List is empty.\n";
            return;
        }
        cout << "Linked List: ";
        Node* temp = head;
        while (temp) {
            cout << temp->data;
            if (temp->next) cout << " -> ";
            temp = temp->next;
        }
        cout << "\n";
    }
};

// ==================================================================
// 2. STACK (Array-based, dynamic resizing)
// ==================================================================
class Stack {
private:
    int* arr;
    int capacity;
    int top;

    void resize() {
        capacity *= 2;
        int* newArr = new int[capacity];
        for (int i = 0; i <= top; i++) newArr[i] = arr[i];
        delete[] arr;
        arr = newArr;
    }

public:
    Stack(int cap = 10) : capacity(cap), top(-1) {
        arr = new int[capacity];
    }

    ~Stack() { delete[] arr; }

    void push(int val) {
        if (top == capacity - 1) resize();
        arr[++top] = val;
        cout << "Pushed " << val << " onto Stack.\n";
    }

    void pop() {
        if (isEmpty()) {
            cout << "Stack Underflow.\n";
            return;
        }
        cout << "Popped " << arr[top--] << " from Stack.\n";
    }

    int peek() {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return -1;
        }
        return arr[top];
    }

    bool isEmpty() { return top == -1; }

    void display() {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return;
        }
        cout << "Stack (top -> bottom): ";
        for (int i = top; i >= 0; i--) cout << arr[i] << " ";
        cout << "\n";
    }
};

// ==================================================================
// 3. QUEUE (Circular, array-based)
// ==================================================================
class Queue {
private:
    int* arr;
    int capacity;
    int frontIdx, rearIdx, count;

public:
    Queue(int cap = 10) : capacity(cap), frontIdx(0), rearIdx(-1), count(0) {
        arr = new int[capacity];
    }

    ~Queue() { delete[] arr; }

    void enqueue(int val) {
        if (count == capacity) {
            cout << "Queue is full.\n";
            return;
        }
        rearIdx = (rearIdx + 1) % capacity;
        arr[rearIdx] = val;
        count++;
        cout << "Enqueued " << val << " into Queue.\n";
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "Dequeued " << arr[frontIdx] << " from Queue.\n";
        frontIdx = (frontIdx + 1) % capacity;
        count--;
    }

    bool isEmpty() { return count == 0; }

    void display() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "Queue (front -> rear): ";
        for (int i = 0; i < count; i++) {
            cout << arr[(frontIdx + i) % capacity] << " ";
        }
        cout << "\n";
    }
};

// ==================================================================
// 4. BINARY SEARCH TREE (BST)
// ==================================================================
class BST {
private:
    struct Node {
        int data;
        Node* left;
        Node* right;
        Node(int val) : data(val), left(nullptr), right(nullptr) {}
    };
    Node* root;

    Node* insert(Node* node, int val) {
        if (!node) return new Node(val);
        if (val < node->data) node->left = insert(node->left, val);
        else if (val > node->data) node->right = insert(node->right, val);
        return node;
    }

    Node* findMin(Node* node) {
        while (node->left) node = node->left;
        return node;
    }

    Node* deleteNode(Node* node, int val) {
        if (!node) return nullptr;
        if (val < node->data) node->left = deleteNode(node->left, val);
        else if (val > node->data) node->right = deleteNode(node->right, val);
        else {
            if (!node->left) {
                Node* temp = node->right;
                delete node;
                return temp;
            } else if (!node->right) {
                Node* temp = node->left;
                delete node;
                return temp;
            }
            Node* successor = findMin(node->right);
            node->data = successor->data;
            node->right = deleteNode(node->right, successor->data);
        }
        return node;
    }

    bool search(Node* node, int val) {
        if (!node) return false;
        if (node->data == val) return true;
        return val < node->data ? search(node->left, val) : search(node->right, val);
    }

    void inorder(Node* node) {
        if (!node) return;
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroy(root); }

    void insert(int val) {
        root = insert(root, val);
        cout << "Inserted " << val << " into BST.\n";
    }

    void remove(int val) {
        if (!search(root, val)) {
            cout << "Value " << val << " not found in BST.\n";
            return;
        }
        root = deleteNode(root, val);
        cout << "Deleted " << val << " from BST.\n";
    }

    bool search(int val) { return search(root, val); }

    void displayInorder() {
        if (!root) {
            cout << "BST is empty.\n";
            return;
        }
        cout << "BST (in-order): ";
        inorder(root);
        cout << "\n";
    }
};

// ==================================================================
// MENU-DRIVEN DRIVER PROGRAM
// ==================================================================
void linkedListMenu(LinkedList& list) {
    int choice, val;
    do {
        cout << "\n--- Linked List Menu ---\n";
        cout << "1. Insert  2. Delete  3. Search  4. Display  0. Back\n";
        cout << "Choice: ";
        cin >> choice;
        switch (choice) {
            case 1: cout << "Enter value: "; cin >> val; list.insertAtEnd(val); break;
            case 2: cout << "Enter value to delete: "; cin >> val; list.deleteValue(val); break;
            case 3: cout << "Enter value to search: "; cin >> val;
                    cout << (list.search(val) ? "Found!\n" : "Not found.\n"); break;
            case 4: list.display(); break;
        }
    } while (choice != 0);
}

void stackMenu(Stack& st) {
    int choice, val;
    do {
        cout << "\n--- Stack Menu ---\n";
        cout << "1. Push  2. Pop  3. Peek  4. Display  0. Back\n";
        cout << "Choice: ";
        cin >> choice;
        switch (choice) {
            case 1: cout << "Enter value: "; cin >> val; st.push(val); break;
            case 2: st.pop(); break;
            case 3: cout << "Top element: " << st.peek() << "\n"; break;
            case 4: st.display(); break;
        }
    } while (choice != 0);
}

void queueMenu(Queue& q) {
    int choice, val;
    do {
        cout << "\n--- Queue Menu ---\n";
        cout << "1. Enqueue  2. Dequeue  3. Display  0. Back\n";
        cout << "Choice: ";
        cin >> choice;
        switch (choice) {
            case 1: cout << "Enter value: "; cin >> val; q.enqueue(val); break;
            case 2: q.dequeue(); break;
            case 3: q.display(); break;
        }
    } while (choice != 0);
}

void bstMenu(BST& tree) {
    int choice, val;
    do {
        cout << "\n--- BST Menu ---\n";
        cout << "1. Insert  2. Delete  3. Search  4. Display (in-order)  0. Back\n";
        cout << "Choice: ";
        cin >> choice;
        switch (choice) {
            case 1: cout << "Enter value: "; cin >> val; tree.insert(val); break;
            case 2: cout << "Enter value to delete: "; cin >> val; tree.remove(val); break;
            case 3: cout << "Enter value to search: "; cin >> val;
                    cout << (tree.search(val) ? "Found!\n" : "Not found.\n"); break;
            case 4: tree.displayInorder(); break;
        }
    } while (choice != 0);
}

int main() {
    LinkedList list;
    Stack st;
    Queue q;
    BST tree;

    int choice;
    do {
        cout << "\n===== CUSTOM DATA STRUCTURES LIBRARY =====\n";
        cout << "1. Linked List\n";
        cout << "2. Stack\n";
        cout << "3. Queue\n";
        cout << "4. Binary Search Tree\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: linkedListMenu(list); break;
            case 2: stackMenu(st); break;
            case 3: queueMenu(q); break;
            case 4: bstMenu(tree); break;
            case 0: cout << "Exiting... Thank you!\n"; break;
            default: cout << "Invalid choice, try again.\n";
        }
    } while (choice != 0);

    return 0;
}
