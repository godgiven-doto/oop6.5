#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

// СЕРВЕРНИЙ КЛАС: List (Двонаправлений список)

template <typename T>
class List {
    struct Node {
        T data;
        Node* next, * prev;
        Node(T val) : data(val), next(nullptr), prev(nullptr) {}
    };

    Node* head, * tail;
    size_t count;

public:
    List() : head(nullptr), tail(nullptr), count(0) {}
    ~List() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void push_back(T val) {
        Node* newNode = new Node(val);
        if (!head) head = tail = newNode;
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        count++;
    }

    void pop_front() {
        if (!head) throw runtime_error("List is empty");
        Node* temp = head;
        head = head->next;
        if (head) head->prev = nullptr;
        else tail = nullptr;
        delete temp;
        count--;
    }

    T front() const {
        if (!head) throw runtime_error("List is empty");
        return head->data;
    }

    size_t size() const { return count; }
    bool empty() const { return count == 0; }
};

// ЦІЛЬОВИЙ КЛАС: Queue (Черга на основі List)
template <typename T>
class Queue {
private:
    List<T> storage; 

public:
  
    void enqueue(T value) {
        storage.push_back(value);
    }

   
    void dequeue() {
        if (storage.empty()) {
            throw out_of_range("Queue Underflow: Cannot dequeue from an empty queue.");
        }
        storage.pop_front();
    }

  
    T peek() const {
        if (storage.empty()) {
            throw out_of_range("Queue is empty: No front element.");
        }
        return storage.front();
    }

    bool isEmpty() const { return storage.empty(); }
    size_t getSize() const { return storage.size(); }
};

// ДЕМОНСТРАЦІЯ (Main)
int main() {
    try {
        cout << "--- Testing Queue<int> ---" << endl;
        Queue<int> qInt;
        qInt.enqueue(10);
        qInt.enqueue(20);
        cout << "Front: " << qInt.peek() << " (Size: " << qInt.getSize() << ")" << endl;
        qInt.dequeue();
        cout << "After dequeue, front: " << qInt.peek() << endl;
        qInt.dequeue();

        qInt.dequeue();
    }
    catch (const exception& e) {
        cerr << "Caught exception: " << e.what() << endl;
    }

    cout << endl;

    try {
        cout << "--- Testing Queue<double> ---" << endl;
        Queue<double> qDouble;
        qDouble.enqueue(3.14);
        qDouble.enqueue(2.71);
        cout << "Front: " << qDouble.peek() << endl;
    }
    catch (const exception& e) {
        cerr << e.what() << endl;
    }

    cout << endl;

    try {
        cout << "--- Testing Queue<string> ---" << endl;
        Queue<string> qStr;
        qStr.enqueue("Hello");
        qStr.enqueue("World");
        cout << "Front: " << qStr.peek() << endl;

        Queue<string> emptyQ;
        emptyQ.peek();
    }
    catch (const exception& e) {
        cerr << "Caught expected error: " << e.what() << endl;
    }

    cout << endl;
    system("pause");
    return 0;
}