#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;
    Node(int val) {
        data = val;
        next = nullptr;
        prev = nullptr;
    }
};

struct DoublyCircularList {
    int size;
    Node* current;
    DoublyCircularList() {
        size = 0;
        current = nullptr;
    }
};

void insert(DoublyCircularList& l, int i) {
    Node* newNode = new Node(i);
    if (l.size == 0) {
        newNode->next = newNode;
        newNode->prev = newNode;
        l.current = newNode;
    } else {
        Node* nextNode = l.current->next;
        newNode->next = nextNode;
        newNode->prev = l.current;
        l.current->next = newNode;
        nextNode->prev = newNode;
    }
    l.size++;
}

void merge(DoublyCircularList& l1, DoublyCircularList& l2) {
    if (l2.size == 0) return;
    if (&l1 == &l2) return;
    if (l1.current != nullptr && l1.current == l2.current) return;
    if (l1.size == 0) {
        l1.current = l2.current;
        l1.size = l2.size;
        l2.current = nullptr;
        l2.size = 0;
        return;
    }
    Node* A = l1.current->next;
    Node* B = l2.current->next;
    l1.current->next = B;
    B->prev = l1.current;
    l2.current->next = A;
    A->prev = l2.current;
    l1.size += l2.size;
    l2.current = nullptr;
    l2.size = 0;
}

void clear(DoublyCircularList& l) {
    if (l.size == 0 || l.current == nullptr) {
        l.current = nullptr;
        l.size = 0;
        return;
    }
    Node* it = l.current->next;
    while (it != l.current) {
        Node* nxt = it->next;
        delete it;
        it = nxt;
    }
    delete l.current;
    l.current = nullptr;
    l.size = 0;
}

void printList(const DoublyCircularList& l) {
    if (l.size == 0) {
        cout << "Empty list" << endl;
        return;
    }
    Node* temp = l.current;
    for (int i = 0; i < l.size && temp != nullptr; ++i) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << " (size: " << l.size << ")" << endl;
}

int searchCost(const DoublyCircularList& l, int target) {
    if (l.size == 0) return 0;
    int cost = 0;
    Node* temp = l.current;
    bool searchForward = (rand() % 2 == 0);
    for (int i = 0; i < l.size && temp != nullptr; ++i) {
        cost++;
        if (temp->data == target) return cost;
        temp = searchForward ? temp->next : temp->prev;
    }
    return cost;
}

int main() {
    srand(time(NULL));
    cout << "Merge Demonstration" << endl;
    DoublyCircularList l1, l2;
    for (int i = 0; i < 10; i++) {
        insert(l1, 10 + rand() % 90);
        insert(l2, 10 + rand() % 90);
    }
    cout << "List 1: "; printList(l1);
    cout << "List 2: "; printList(l2);
    merge(l1, l2);
    cout << "Merged: "; printList(l1);
    cout << "\nPerformance Experiment" << endl;
    int N = 10000;
    vector<int> T(N);
    DoublyCircularList L;
    for (int i = 0; i < N; i++) {
        T[i] = rand() % 100001;
        insert(L, T[i]);
    }
    long long totalCostCase1 = 0;
    for (int i = 0; i < 1000; i++) {
        int target = T[rand() % N];
        totalCostCase1 += searchCost(L, target);
    }
    double avgCostCase1 = (double)totalCostCase1 / 1000.0;
    long long totalCostCase2 = 0;
    for (int i = 0; i < 1000; i++) {
        int randomTarget = rand() % 100001;
        totalCostCase2 += searchCost(L, randomTarget);
    }
    double avgCostCase2 = (double)totalCostCase2 / 1000.0;
    cout << "Average search cost for 1000 searches:" << endl;
    cout << "1. Numbers from the list: " << avgCostCase1 << " comparisons." << endl;
    cout << "2. Random numbers from interval I:    " << avgCostCase2 << " comparisons." << endl;
    clear(l1);
    clear(l2);
    clear(L);
    return 0;
}
