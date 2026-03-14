#include <iostream>

using namespace std;

class Stack {
private:
	static const int MAX_SIZE = 50;
	int data[MAX_SIZE];
	int topIndex;

public:
	Stack() {
		topIndex = -1;
	}

	bool isEmpty() const {
		return topIndex == -1;
	}

	bool push(int value) {
		if (topIndex == MAX_SIZE - 1) {
			cout << "Error: stack is full. Cannot add element " << value << "." << endl;
			return false;
		}

		topIndex++;
		data[topIndex] = value;
		return true;
	}

	bool pop(int &value) {
		if (isEmpty()) {
			cout << "Error: attempt to remove an element from an empty stack." << endl;
			return false;
		}

		value = data[topIndex];
		topIndex--;
		return true;
	}
};

class Queue {
private:
	static const int MAX_SIZE = 50;
	int data[MAX_SIZE];
	int front;
	int rear;
	int elementCount;

public:
	Queue() {
		front = 0;
		rear = 0;
		elementCount = 0;
	}

	bool isEmpty() const {
		return elementCount == 0;
	}

	bool enqueue(int value) {
		if (elementCount == MAX_SIZE) {
			cout << "Error: queue is full. Cannot add element " << value << "." << endl;
			return false;
		}

		data[rear] = value;
		rear = (rear + 1) % MAX_SIZE;
		elementCount++;
		return true;
	}

	bool dequeue(int &value) {
		if (isEmpty()) {
			cout << "Error: attempt to remove an element from an empty queue." << endl;
			return false;
		}

		value = data[front];
		front = (front + 1) % MAX_SIZE;
		elementCount--;
		return true;
	}
};

int main() {
	Stack stack;
	Queue queue;
	int value;

	cout << "ADDING TO STACK:" << endl;
	for (int i = 1; i <= 50; i++) {
		if (stack.push(i)) {
			cout << "Added to stack: " << i << endl;
		}
	}

	cout << endl;
	cout << "REMOVING FROM STACK:" << endl;
	while (stack.pop(value)) {
		cout << "Removed from stack: " << value << endl;
	}

	cout << endl;
	cout << "ADDING TO QUEUE:" << endl;
	for (int i = 1; i <= 50; i++) {
		if (queue.enqueue(i)) {
			cout << "Added to queue: " << i << endl;
		}
	}

	cout << endl;
	cout << "REMOVING FROM QUEUE:" << endl;
	while (queue.dequeue(value)) {
		cout << "Removed from queue: " << value << endl;
	}

	return 0;
}
